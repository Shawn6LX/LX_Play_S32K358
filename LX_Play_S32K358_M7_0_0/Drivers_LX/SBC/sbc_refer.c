/*==================================================================================================
*   Project              : LX_Play_S32K358
*   Platform             : Cortex-M7
*   Board                : FRDM-A-S32K358
*   Peripheral           : SBC (FS26), OpenSDA, J-Tag, Buttons, LED, SD Card, Type-C USB...
*
*   Toolchain            : S32 Design Studio 3.6.10
*   RTD Version          : S32K3_RTD_7_0_0_QLP03_D2512
*   SW  Version          : V2.0.0
==================================================================================================*/
/**
*   @file       sbc.c
*   @brief      FS26 monitor on top of the RTD CDD_Sbc_fs26 driver.
*   @details    Every bus access is an RTD call, no hand written frame, no hand
*               written CRC. See sbc.h for the requirement mapping.
*   @author     Shawn.Liu
*   @version    V2.0
*   @date       2026-12-14
*
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

#if 0

/*==================================================================================================
*                                          INCLUDE FILES
==================================================================================================*/
#include <string.h>
#include "sbc.h"
#include "sbc_test.h"
#include "CDD_Sbc_fs26_Regs.h"
#include "Mcu.h"
#include "OsIf.h"
#include "FreeRTOS.h"
#include "task.h"
#include "ostask.h"
/*==================================================================================================
*                      LOCAL TYPEDEFS(STRUCTURES, UNIONS, ENUMS) OR MACROS
==================================================================================================*/
#define SBC_RSTB_CHECK_PENDING    (0x1234U)  /* M_MEMORY0, retained across MCU reset */
#define SBC_RSTB_CHECK_FAILED     (0x4321U)
#define SBC_FS0B_DIAG_WAIT_US     (1000U)    /* FS26 tFS0B_SHORT max. 800 us */
#define SBC_RSTB_DIAG_WAIT_US     (1000U)    /* FS26 tRSTB_SHORT max. 800 us */
/*==================================================================================================
*                                 LOCAL CONSTANTS OR VARIABLES
==================================================================================================*/
/* Module state and last snapshot. */
static boolean      Sbc_bInitialized = FALSE;
static Sbc_InfoType Sbc_xInfo;
static const Sbc_fs26_ConfigType * const Sbc_pRtdConfig = &Sbc_fs26_xConfigPredefined;

#ifdef SBC_FS26_ASYNC_TRANSMIT
/* RTD can still complete a timed-out read through its SPI callback. */
static Sbc_fs26_RxFrameType Sbc_xAsyncReadFrame;
#endif

/* The RTOS tick spans SysTick reloads. OsIf is used for short SPI waits. */
static TickType_t Sbc_xLastTick;
static TickType_t Sbc_xLastWdgAttempt;
static uint32 Sbc_u32Fs0bRemain;
static uint32 Sbc_u32SafetyRemain;
static uint32 Sbc_u32TsdRemain;
static uint32 Sbc_u32WdgPeriodTicks;
static uint32 Sbc_u32Fs0bPeriodTicks;
static uint32 Sbc_u32SafetyPeriodTicks;
static uint32 Sbc_u32TsdPeriodTicks;
/*==================================================================================================
*                                         LOCAL FUNCTIONS
==================================================================================================*/
/*!
 * @brief       Map the RTD MCU reset reason to the SBC module enum.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      Mapped MCU reset cause.
 */
static Sbc_ResetCauseType Sbc_MapResetReason(void)
{
    Sbc_ResetCauseType eCause;
    Mcu_ResetType eReason;

    eReason = Mcu_GetResetReason();
    switch (eReason)
    {
        case MCU_F_EXR_RESET:           eCause = SBC_RESET_PIN_RSTB; break;
        case MCU_JTAG_RST_RESET:
        case MCU_DEBUG_FUNC_RESET:
        case MCU_DEBUG_DEST_RESET:      eCause = SBC_RESET_DEBUG;    break;
        case MCU_SW_FUNC_RESET:
        case MCU_SW_DEST_RESET:         eCause = SBC_RESET_SOFTWARE; break;
        case MCU_POWER_ON_RESET:        eCause = SBC_RESET_POWER_ON; break;
        case MCU_MULTIPLE_RESET_REASON: eCause = SBC_RESET_MULTIPLE; break;
        case MCU_NO_RESET_REASON:
        case MCU_RESET_UNDEFINED:       eCause = SBC_RESET_UNKNOWN;  break;
        default:                        eCause = SBC_RESET_OTHER;    break;
    }

    return eCause;
}

/*!
 * @brief       Combine MCU reset evidence and the FS26 flags to attribute RSTB.
 *
 * @param[in]   eCause: MCU reset cause.
 * @param[in]   eReadResult: SPI read result for the startup snapshot.
 * @param[in]   u16Ios: Startup FS_SAFE_IOS_1 value.
 * @param[out]  void
 *
 * @return      RSTB attribution based on the available evidence.
 */
static Sbc_RstbAttributionType Sbc_AttributeReset(Sbc_ResetCauseType eCause,
                                                Std_ReturnType eReadResult, uint16 u16Ios)
{
    if ((E_OK != eReadResult) || (SBC_RESET_UNKNOWN == eCause) ||
        (SBC_RESET_MULTIPLE == eCause))
    {
        return SBC_RSTB_UNDETERMINED;
    }

    if ((SBC_RESET_PIN_RSTB != eCause) ||
        (0U == (u16Ios & SBC_FS26_FS_RSTB_EVENT_MASK)) ||
        (0U != (u16Ios & SBC_FS26_FS_EXT_RSTB_MASK)))
    {
        return SBC_RSTB_NOT_ATTRIBUTED;
    }

    return (0U == (u16Ios & SBC_FS26_FS_RSTB_DIAG_MASK)) ?
           SBC_RSTB_ATTRIBUTED : SBC_RSTB_UNDETERMINED;
}

/*!
 * @brief       Decode the RTD watchdog window and determine whether the task can service it.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_LoadWatchdogTiming(void)
{
#if (STD_OFF == SBC_FS26_EXTERNAL_WDG_USED)
#if (STD_OFF == SBC_FS26_EXTERNAL_WDG_USED)
    /* FS_WDW_DURATION encodes period and closed-window fraction by table index. */
    static const uint16 au16PeriodMs[] =
    {
        0U, 1U, 2U, 3U, 4U, 6U, 8U, 12U, 16U, 24U, 32U, 64U, 128U, 256U, 512U, 1024U
    };
    static const uint8 au8ClosedSixteenths[] = {5U, 6U, 8U, 10U, 11U, 12U, 13U};
    const Sbc_fs26_WdwDurationRegType *pWindow = &Sbc_pRtdConfig->pInitConfig->xWdwDurationReg;
    uint16 u16PeriodIndex = (pWindow->u16WdwPeriod & SBC_FS26_FS_WDW_PERIOD_MASK) >>
                            SBC_FS26_FS_WDW_PERIOD_SHIFT;
    uint16 u16DutyIndex = (pWindow->u16WdwDc & SBC_FS26_FS_WDW_DC_MASK) >>
                          SBC_FS26_FS_WDW_DC_SHIFT;
    uint32 u32OpenStartUs;
    uint32 u32PeriodUs;

    Sbc_xInfo.u16WdgWindowMs = au16PeriodMs[u16PeriodIndex];
    if ((0U == Sbc_xInfo.u16WdgWindowMs) ||
        (u16DutyIndex >= (sizeof(au8ClosedSixteenths) / sizeof(au8ClosedSixteenths[0]))))
    {
        return;
    }

    u32PeriodUs = (uint32)Sbc_xInfo.u16WdgWindowMs * 1000U;
    u32OpenStartUs = (u32PeriodUs * au8ClosedSixteenths[u16DutyIndex]) / 16U;
    /* With a finite window the RTD calls this hook to synchronize INIT_FS closure. */
    Sbc_xInfo.bWatchdogServiceable = (STD_ON == SBC_FS26_CLOSE_INITFS_ENABLED) &&
                                    (STD_OFF == SBC_FS26_DISABLE_WDG_TIMER) &&
                                    (STD_OFF == SBC_FS26_EXTERNAL_WDG_USED) &&
                                    (NULL_PTR != Sbc_pRtdConfig->pfWdgNotification) &&
                                    ((u32PeriodUs - u32OpenStartUs) >
                                     (2U * (uint32)MTASK_DELAY_10_MS * 1000U));
    Sbc_u32WdgPeriodTicks = pdMS_TO_TICKS((u32OpenStartUs + u32PeriodUs) / 2000U);
#endif
#endif
}

/*!
 * @brief       Return the RTOS ticks elapsed since the last supervision cycle.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      Elapsed RTOS ticks.
 */
static uint32 Sbc_ElapsedTicks(void)
{
    TickType_t xNow = xTaskGetTickCount();
    TickType_t xDelta = (TickType_t)(xNow - Sbc_xLastTick);

    Sbc_xLastTick = xNow;

    return (uint32)xDelta;
}

/*!
 * @brief       Advance a periodic timer while preserving its original phase.
 *
 * @param[in]   pRemainTicks: Ticks remaining before the next scheduled run.
 * @param[in]   u32DeltaTicks: Elapsed ticks since the last call.
 * @param[in]   u32PeriodTicks: Timer period in ticks.
 * @param[out]  pRemainTicks: Updated ticks remaining.
 *
 * @return      TRUE when the timer is due, FALSE otherwise.
 */
static boolean Sbc_IsDue(uint32 *pRemainTicks, uint32 u32DeltaTicks, uint32 u32PeriodTicks)
{
    boolean bDue = FALSE;

    if (*pRemainTicks > u32DeltaTicks)
    {
        *pRemainTicks -= u32DeltaTicks;
    }
    else
    {
        *pRemainTicks = u32PeriodTicks - ((u32DeltaTicks - *pRemainTicks) % u32PeriodTicks);
        bDue = TRUE;
    }

    return bDue;
}

/*!
 * @brief       Read the safety flags and latch any rail fault for shutdown.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
static Std_ReturnType Sbc_ReadSafetyFlags(void)
{
    Std_ReturnType eResult = Sbc_ReadReg(TRUE, SBC_FS26_FS_GRL_FLAGS_ADDR, &Sbc_xInfo.u16GrlFlags);

    if ((E_OK == eResult) && (0U != (Sbc_xInfo.u16GrlFlags & SBC_FS26_FS_FS_REG_OVUV_G_MASK)))
    {
        Sbc_xInfo.bRailAlarm = TRUE;
        Sbc_xInfo.u8ShutdownRequests |= SBC_SHUTDOWN_RAIL;
        eResult = Sbc_ReadReg(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, &Sbc_xInfo.u16OvuvStatus);
    }

    return eResult;
}

/*!
 * @brief       Sample FS0B and capture the diagnostics when the pin is asserted.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_MonitorFs0b(void)
{
    Std_ReturnType eResult;

    if (E_OK != Sbc_ReadReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &Sbc_xInfo.u16SafeIos1))
    {
        return;
    }

    Sbc_xInfo.bFs0bAsserted = (0U == (Sbc_xInfo.u16SafeIos1 & SBC_FS26_FS_FS0B_SNS_MASK));
    if (TRUE == Sbc_xInfo.bFs0bAsserted)
    {
        Sbc_xInfo.u32Fs0bAssertCnt++;
        eResult = Sbc_ReadSafetyFlags();
        Sbc_xInfo.u16Fs0bGrlFlags = Sbc_xInfo.u16GrlFlags;
        Sbc_xInfo.u16Fs0bOvuvStatus =
            (0U != (Sbc_xInfo.u16Fs0bGrlFlags & SBC_FS26_FS_FS_REG_OVUV_G_MASK)) ?
            Sbc_xInfo.u16OvuvStatus : 0U;
        eResult |= Sbc_ReadReg(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, &Sbc_xInfo.u16Fs0bDiagSafety1);
        eResult |= Sbc_ReadReg(TRUE, SBC_FS26_FS_DIAG_SAFETY2_ADDR, &Sbc_xInfo.u16Fs0bDiagSafety2);
        Sbc_xInfo.bFs0bReasonValid = (E_OK == eResult);
    }
}

/*!
 * @brief       Read the fault counter and latch a shutdown request at its limit.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_MonitorFaultCounter(void)
{
    uint8 u8Counter = 0U;

    if (E_OK != Sbc_GetFaultCounter(&u8Counter))
    {
        return;
    }

    if (u8Counter >= Sbc_xInfo.u8FaultCounterLimit)
    {
        Sbc_xInfo.bFaultLimitReached = TRUE;
        Sbc_xInfo.u8ShutdownRequests |= SBC_SHUTDOWN_FAULT_LIMIT;
    }
}

/*!
 * @brief       Count consecutive live die temperature warnings.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_MonitorTemperature(void)
{
    if ((E_OK == Sbc_ReadReg(FALSE, SBC_FS26_M_STATUS_ADDR, &Sbc_xInfo.u16ThermalStatus)) &&
        (0U != (Sbc_xInfo.u16ThermalStatus & SBC_FS26_M_TWARN_S_MASK)))
    {
        if (Sbc_xInfo.u32TsdStreak < SBC_TSD_LIMIT)
        {
            Sbc_xInfo.u32TsdStreak++;
        }
        if (Sbc_xInfo.u32TsdStreak >= SBC_TSD_LIMIT)
        {
            Sbc_xInfo.bTsdAlarm = TRUE;
            Sbc_xInfo.u8ShutdownRequests |= SBC_SHUTDOWN_TEMPERATURE;
        }
    }
    else
    {
        Sbc_xInfo.u32TsdStreak = 0U;
    }
}

/*!
 * @brief       Read the FS26 state and detect whether debug mode is enabled.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_ReadDeviceStatus(void)
{
    uint16 u16States;

    Sbc_xInfo.eDevState = FS_STATES_INVALID;
    Sbc_xInfo.bDeviceStateValid = (E_OK == Sbc_ReadReg(TRUE, SBC_FS26_FS_STATES_ADDR, &u16States));
    if (TRUE == Sbc_xInfo.bDeviceStateValid)
    {
        Sbc_xInfo.bDebugMode = (SBC_FS26_FS_DBG_MODE_DEBUG == (u16States & SBC_FS26_FS_DBG_MODE_MASK));
        Sbc_xInfo.eDevState = Sbc_fs26_GetDeviceState();
        if (TRUE == Sbc_xInfo.bDebugMode)
        {
            Sbc_xInfo.u8ShutdownRequests |= SBC_SHUTDOWN_DEBUG_MODE;
        }
    }
}

/*!
 * @brief       Verify FCCU configuration against RTD and read the pair and pin status.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_ReadFccuDiagnostics(void)
{
    const Sbc_fs26_SafeInputsRegType *pInputs = &Sbc_pRtdConfig->pInitConfig->xSafeInputsReg;
    const uint16 u16Mask = SBC_FS26_FS_FCCU_CFG_MASK | SBC_FS26_FS_FCCU12_FLT_POL_MASK |
                          SBC_FS26_FS_FCCU12_FS_REACTION_MASK;
    uint16 u16Expected = pInputs->u16FccuCfg | pInputs->u16Fccu12FltPol | pInputs->u16Fccu12Fs;

    Sbc_xInfo.bSafeInputsMatchRtd =
        (E_OK == Sbc_ReadReg(TRUE, SBC_FS26_FS_I_SAFE_INPUTS_ADDR, &Sbc_xInfo.u16SafeInputs)) &&
        (u16Expected == (Sbc_xInfo.u16SafeInputs & u16Mask));
    Sbc_xInfo.bFccuDiagValid =
        (E_OK == Sbc_ReadReg(TRUE, SBC_FS26_FS_DIAG_SAFETY2_ADDR, &Sbc_xInfo.u16DiagSafety2));
    Sbc_xInfo.bFccuPairFault = Sbc_xInfo.bFccuDiagValid &&
                              (0U != (Sbc_xInfo.u16DiagSafety2 & SBC_FS26_FS_FCCU12_MASK));
    Sbc_xInfo.bFccu1High = Sbc_xInfo.bFccuDiagValid &&
                           (0U != (Sbc_xInfo.u16DiagSafety2 & SBC_FS26_FS_FCCU1_RT_MASK));
    Sbc_xInfo.bFccu2High = Sbc_xInfo.bFccuDiagValid &&
                           (0U != (Sbc_xInfo.u16DiagSafety2 & SBC_FS26_FS_FCCU2_RT_MASK));
}

/*!
 * @brief       Save the startup diagnostic registers and check the ABIST result.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_CaptureBootDiagnostics(void)
{
    Std_ReturnType eResult = Sbc_ReadSafetyFlags();

    Sbc_xInfo.u16BootGrlFlags = Sbc_xInfo.u16GrlFlags;
    Sbc_xInfo.u16BootOvuvStatus = Sbc_xInfo.u16OvuvStatus;
    if (E_OK == Sbc_ReadReg(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, &Sbc_xInfo.u16BootDiagSafety1))
    {
        Sbc_xInfo.bAbistAlarm = (0U == (Sbc_xInfo.u16BootDiagSafety1 & SBC_FS26_FS_ABIST1_PASS_MASK)) ||
            ((SBC_FS26_FS_ABIST2_DONE_PASS == (Sbc_xInfo.u16BootDiagSafety1 & SBC_FS26_FS_ABIST2_DONE_MASK)) &&
             (0U == (Sbc_xInfo.u16BootDiagSafety1 & SBC_FS26_FS_ABIST2_PASS_MASK)));
        if (TRUE == Sbc_xInfo.bAbistAlarm)
        {
            Sbc_xInfo.u8ShutdownRequests |= SBC_SHUTDOWN_ABIST;
        }
    }
    else
    {
        eResult = E_NOT_OK;
    }
    eResult |= Sbc_ReadReg(TRUE, SBC_FS26_FS_DIAG_SAFETY2_ADDR, &Sbc_xInfo.u16BootDiagSafety2);
    Sbc_xInfo.eBootDiagnosticsResult = eResult;
}

/*!
 * @brief       Update the MCU warm reset count retained in FS26 M_MEMORY1.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_UpdateMcuResetCount(void)
{
    uint16 u16Count;
    Std_ReturnType eResult = Sbc_ReadReg(FALSE, SBC_FS26_M_MEMORY1_ADDR, &u16Count);

    if (E_OK == eResult)
    {
        /* M_MEMORY1 starts at zero on FS26 POR. Count known MCU warm resets. */
        if ((SBC_RESET_POWER_ON != Sbc_xInfo.eResetCause) &&
            (SBC_RESET_DEBUG != Sbc_xInfo.eResetCause) &&
            (SBC_RESET_UNKNOWN != Sbc_xInfo.eResetCause) &&
            (u16Count <= SBC_MCU_RESET_LIMIT))
        {
            ++u16Count;
            eResult = Sbc_WriteReg(FALSE, SBC_FS26_M_MEMORY1_ADDR, u16Count);
        }

        Sbc_xInfo.u16McuResetCount = u16Count;
        if (u16Count > SBC_MCU_RESET_LIMIT)
        {
            Sbc_xInfo.u8ShutdownRequests |= SBC_SHUTDOWN_RESET_LIMIT;
        }
    }
    Sbc_xInfo.eMcuResetCountResult = eResult;
}

/*!
 * @brief       Evaluate a retained RSTB self-test request against the startup evidence.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_CheckPreviousRstbRequest(void)
{
    uint16 u16Key;

    if ((E_OK == Sbc_ReadReg(FALSE, SBC_FS26_M_MEMORY0_ADDR, &u16Key)) &&
        ((SBC_RSTB_CHECK_PENDING == u16Key) || (SBC_RSTB_CHECK_FAILED == u16Key)))
    {
        Sbc_xInfo.bRstbPathChecked = TRUE;
        Sbc_xInfo.bRstbPathOk = (SBC_RSTB_CHECK_PENDING == u16Key) &&
                                (SBC_RSTB_ATTRIBUTED == Sbc_xInfo.eRstbAttribution);
        (void)Sbc_WriteReg(FALSE, SBC_FS26_M_MEMORY0_ADDR, 0U);
    }
}

/*!
 * @brief       Track consecutive SPI CRC errors and clear the sampled latch bits.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_MonitorSpiCrc(void)
{
    uint16 u16DiagSafety1 = 0U;
    Std_ReturnType eResult = Sbc_ReadReg(FALSE, SBC_FS26_M_COM_FLG_ADDR, &Sbc_xInfo.u16ComFlg);
    uint16 u16MainCrc = (E_OK == eResult) ? (Sbc_xInfo.u16ComFlg & SBC_FS26_M_MSPI_CRC_I_MASK) : 0U;
    uint16 u16SafetyCrc;

    eResult |= Sbc_ReadReg(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, &u16DiagSafety1);
    u16SafetyCrc = u16DiagSafety1 & SBC_FS26_FS_SPI_FS_CRC_MASK;
    if (0U != u16MainCrc)
    {
        eResult |= Sbc_WriteReg(FALSE, SBC_FS26_M_COM_FLG_ADDR, u16MainCrc);
    }
    if (0U != u16SafetyCrc)
    {
        eResult |= Sbc_WriteReg(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, u16SafetyCrc);
    }

    /* An unreadable interval breaks the streak. A failed clear leaves stale evidence. */
    if ((E_OK != eResult) || (0U == (u16MainCrc | u16SafetyCrc)))
    {
        Sbc_xInfo.u32CrcErrStreak = 0U;
        return;
    }

    Sbc_xInfo.u32CrcErrCnt++;
    if (Sbc_xInfo.u32CrcErrStreak < SBC_CRC_LIMIT)
    {
        Sbc_xInfo.u32CrcErrStreak++;
    }
    if (Sbc_xInfo.u32CrcErrStreak >= SBC_CRC_LIMIT)
    {
        Sbc_xInfo.bCrcAlarm = TRUE;
    }
}

#ifdef SBC_FS26_ASYNC_TRANSMIT
/*!
 * @brief       Wait for the RTD asynchronous SPI transfer to finish or time out.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
static Std_ReturnType Sbc_WaitAsyncDone(void)
{
    Sbc_fs26_SpiAsyncStatusType eStatus;
#if (STD_ON == SBC_FS26_TIMEOUT_MECHANISM_LOOPS)
    uint32 u32Remaining = SBC_FS26_ASYNC_TIMEOUT_U32;
#else
    const OsIf_CounterType eCounter = (OsIf_CounterType)SBC_FS26_TIMEOUT_OSIF_COUNTER_TYPE;
    const uint32 u32Timeout = OsIf_MicrosToTicks(SBC_FS26_ASYNC_TIMEOUT_U32, eCounter);
    uint32 u32RefTicks = OsIf_GetCounter(eCounter);
    uint32 u32Elapsed = 0U;
#endif

    do
    {
        eStatus = Sbc_fs26_GetAsyncTransmissionStatus();
        if (SBC_FS26_TRANS_ON_GOING != eStatus)
        {
            return (SBC_FS26_TRANS_DONE == eStatus) ? E_OK : E_NOT_OK;
        }
#if (STD_ON == SBC_FS26_TIMEOUT_MECHANISM_LOOPS)
        --u32Remaining;
    } while (0U < u32Remaining);
#else
        u32Elapsed += OsIf_GetElapsed(&u32RefTicks, eCounter);
    } while (u32Elapsed < u32Timeout);
#endif

    return E_NOT_OK;
}
#endif

/*!
 * @brief       Allow the FS26 pad diagnostic time to settle.
 *
 * @param[in]   u32DelayUs: Settling time in microseconds.
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_WaitForPathDiagnostic(uint32 u32DelayUs)
{
    const OsIf_CounterType eCounter = (OsIf_CounterType)OSIF_COUNTER_SYSTEM;
    uint32 u32Ticks = OsIf_MicrosToTicks(u32DelayUs, eCounter);
    uint32 u32RefTicks = OsIf_GetCounter(eCounter);
    uint32 u32Elapsed = 0U;

    while (u32Elapsed < u32Ticks)
    {
        u32Elapsed += OsIf_GetElapsed(&u32RefTicks, eCounter);
    }
}

/*!
 * @brief       Request a functional reset after a failed path check when RTD supports it.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_ResetAfterPathFailure(void)
{
#if (STD_ON == MCU_PERFORM_RESET_API)
    /* The board's RTD McuResetType is configured as functional reset. */
    Mcu_PerformReset();
#endif
}

/*==================================================================================================
*                                        GLOBAL FUNCTIONS
==================================================================================================*/
/*!
 * @brief       Initialize SBC supervision and capture the startup evidence before clearing it.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
void Sbc_Init(void)
{
    if (TRUE == Sbc_bInitialized)
    {
        return;
    }

    (void)memset(&Sbc_xInfo, 0, sizeof(Sbc_xInfo));
    Sbc_xInfo.eInitResult = E_NOT_OK;
    Sbc_xInfo.eInitDeviceResult = E_NOT_OK;
    Sbc_xInfo.eDevState = FS_STATES_INVALID;
    Sbc_xInfo.eBootResetReadResult = E_NOT_OK;
    Sbc_xInfo.eBootResetClearResult = E_NOT_OK;
    Sbc_xInfo.eBootDiagnosticsResult = E_NOT_OK;
    Sbc_xInfo.eMcuResetCountResult = E_NOT_OK;

    Sbc_xInfo.eResetCause = Sbc_MapResetReason();
    Sbc_xInfo.u32McuResetRaw = (uint32)Mcu_GetResetRawValue();
    Sbc_LoadWatchdogTiming();
    Sbc_u32Fs0bPeriodTicks = pdMS_TO_TICKS(SBC_FS0B_MONITOR_MS);
    Sbc_u32SafetyPeriodTicks = pdMS_TO_TICKS(SBC_SAFETY_MONITOR_MS);
    Sbc_u32TsdPeriodTicks = pdMS_TO_TICKS(SBC_TSD_MONITOR_MS);
    Sbc_u32Fs0bRemain = Sbc_u32Fs0bPeriodTicks;
    Sbc_u32SafetyRemain = Sbc_u32SafetyPeriodTicks;
    Sbc_u32TsdRemain = Sbc_u32TsdPeriodTicks;
    Sbc_xLastTick = xTaskGetTickCount();

#if (STD_ON == SBC_FS26_PRECOMPILE_SUPPORT)
    Sbc_xInfo.eInitResult = Sbc_fs26_Init(NULL_PTR);
#else
    Sbc_xInfo.eInitResult = Sbc_fs26_Init(Sbc_pRtdConfig);
#endif

    if (E_OK != Sbc_xInfo.eInitResult)
    {
        return;
    }
    Sbc_bInitialized = TRUE;

    /* SSR-SbcMon-001: capture evidence before clearing it or initializing INIT_FS. */
    Sbc_xInfo.eBootResetReadResult =
        Sbc_ReadReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &Sbc_xInfo.u16BootSafeIos1);
    if (E_OK == Sbc_xInfo.eBootResetReadResult)
    {
        Sbc_xInfo.u16SafeIos1 = Sbc_xInfo.u16BootSafeIos1;
        Sbc_xInfo.bRSTBEvent = (0U != (Sbc_xInfo.u16BootSafeIos1 & SBC_FS26_FS_RSTB_EVENT_MASK));
        Sbc_xInfo.bExtRSTB = (0U != (Sbc_xInfo.u16BootSafeIos1 & SBC_FS26_FS_EXT_RSTB_MASK));
    }
    Sbc_xInfo.eRstbAttribution = Sbc_AttributeReset(Sbc_xInfo.eResetCause,
                                                   Sbc_xInfo.eBootResetReadResult,
                                                   Sbc_xInfo.u16BootSafeIos1);
    Sbc_CaptureBootDiagnostics();
    if (E_OK == Sbc_xInfo.eBootResetReadResult)
    {
        Sbc_xInfo.eBootResetClearResult = Sbc_ClearResetFlags();
    }
    Sbc_CheckPreviousRstbRequest();
    Sbc_UpdateMcuResetCount();

    (void)Sbc_ReadReg(FALSE, SBC_FS26_M_DEVICEID_ADDR, &Sbc_xInfo.u16DeviceId);
    (void)Sbc_ReadReg(FALSE, SBC_FS26_M_PROGID_ADDR, &Sbc_xInfo.u16ProgId);
    (void)Sbc_ReadReg(FALSE, SBC_FS26_M_COM_FLG_ADDR, &Sbc_xInfo.u16ComFlg);
    Sbc_ReadDeviceStatus();
    Sbc_ReadFccuDiagnostics();
    Sbc_MonitorFaultCounter();

#if (STD_ON == SBC_INIT_DEVICE)
    (void)Sbc_CloseInitFs();
#endif
}

/*!
 * @brief       Run watchdog service and the periodic SBC monitors when due.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
void Sbc_MainFunction(void)
{
    uint32 u32Delta;

    if (FALSE == Sbc_bInitialized)
    {
        return;
    }

    u32Delta = Sbc_ElapsedTicks();

    /* SSR-SbcMon-015: answer the watchdog challenge inside the window. */
    if ((TRUE == Sbc_xInfo.bWatchdogEnabled) &&
        ((TickType_t)(Sbc_xLastTick - Sbc_xLastWdgAttempt) >= Sbc_u32WdgPeriodTicks))
    {
        (void)Sbc_RefreshWatchdog();
    }

    if (TRUE == Sbc_IsDue(&Sbc_u32Fs0bRemain, u32Delta, Sbc_u32Fs0bPeriodTicks))
    {
        Sbc_MonitorFs0b();
    }

    /* SSR-SbcMon-014/016: poll independently of watchdog activation. */
    if (TRUE == Sbc_IsDue(&Sbc_u32SafetyRemain, u32Delta, Sbc_u32SafetyPeriodTicks))
    {
        (void)Sbc_ReadSafetyFlags();
        Sbc_MonitorFaultCounter();
    }

    if (u32Delta >= (Sbc_u32TsdRemain + Sbc_u32TsdPeriodTicks))
    {
        Sbc_xInfo.u32TsdStreak = 0U;
    }
    if (TRUE == Sbc_IsDue(&Sbc_u32TsdRemain, u32Delta, Sbc_u32TsdPeriodTicks))
    {
        Sbc_MonitorTemperature();
    }
}

/*!
 * @brief       Refresh the FS26 watchdog and collect safety and SPI diagnostics.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_RefreshWatchdog(void)
{
    Std_ReturnType eRefreshResult;
    Std_ReturnType eDiagnosticResult;

    if ((FALSE == Sbc_bInitialized) || (FALSE == Sbc_xInfo.bWatchdogEnabled))
    {
        return E_NOT_OK;
    }

    Sbc_xLastWdgAttempt = xTaskGetTickCount();
    eRefreshResult = Sbc_fs26_WdRefresh();
    Sbc_xInfo.u32RefreshCnt++;
    if (E_OK != eRefreshResult)
    {
        Sbc_xInfo.u32RefreshErrCnt++;
    }

    /* SSR-SbcMon-003: the diagnostic read also runs after a failed refresh. */
    eDiagnosticResult = Sbc_ReadSafetyFlags();
    if ((E_OK != eRefreshResult) || (E_OK != eDiagnosticResult) || (0U != Sbc_xInfo.u16GrlFlags))
    {
        Sbc_xInfo.u32GrlFaultCnt++;
        Sbc_xInfo.bSafetyDiagAlarm = TRUE;
    }
    Sbc_MonitorSpiCrc();

    return eRefreshResult;
}

/*!
 * @brief       Check the prerequisites and use RTD to close INIT_FS and start the watchdog.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_CloseInitFs(void)
{
    if ((FALSE == Sbc_bInitialized) || (FALSE == Sbc_xInfo.bWatchdogServiceable) ||
        (FALSE == Sbc_xInfo.bDeviceStateValid) || (TRUE == Sbc_xInfo.bDebugMode) ||
        (FS_STATES_INIT_FS != Sbc_xInfo.eDevState))
    {
        return E_NOT_OK;
    }

    Sbc_xInfo.bInitDeviceRequested = TRUE;
    Sbc_xInfo.eInitDeviceResult = Sbc_fs26_InitDevice();
    Sbc_xLastWdgAttempt = xTaskGetTickCount();
    Sbc_ReadDeviceStatus();
    Sbc_xInfo.bWatchdogEnabled = (E_OK == Sbc_xInfo.eInitDeviceResult) &&
                                 (FS_STATES_NORMAL_FS == Sbc_xInfo.eDevState) &&
                                 (FALSE == Sbc_xInfo.bDebugMode);
    Sbc_ReadFccuDiagnostics();
    Sbc_MonitorFaultCounter();

    return (TRUE == Sbc_xInfo.bWatchdogEnabled) ? E_OK : E_NOT_OK;
}

/*!
 * @brief       Disable the FS26 watchdog through RTD for debug use.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_DisableWatchdog(void)
{
    Std_ReturnType eResult;

    if (FALSE == Sbc_bInitialized)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    eResult = Sbc_fs26_DisableWatchdog();

    if ((Std_ReturnType)E_OK == eResult)
    {
        Sbc_xInfo.bWatchdogEnabled = FALSE;
    }

    return eResult;
}

/*!
 * @brief       Read one FS26 register through RTD and wait for SPI completion.
 *
 * @param[in]   bIsFailSafe: TRUE selects the fail-safe register map.
 * @param[in]   u8Addr: Register address.
 * @param[out]  pData: Register value on success.
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_ReadReg(boolean bIsFailSafe, uint8 u8Addr, uint16 *pData)
{
#ifdef SBC_FS26_ASYNC_TRANSMIT
    Sbc_fs26_RxFrameType *pFrame = &Sbc_xAsyncReadFrame;
#else
    Sbc_fs26_RxFrameType xFrame = {0};
    Sbc_fs26_RxFrameType *pFrame = &xFrame;
#endif
    Std_ReturnType eResult;

    if ((NULL_PTR == pData) ||
#if (STD_ON == SBC_TEST_ENABLE)
        ((FALSE == Sbc_bInitialized) && (E_OK != SbcTest_xInfo.eDriverInit)))
#else
        (FALSE == Sbc_bInitialized))
#endif
    {
        return E_NOT_OK;
    }

#ifdef SBC_FS26_ASYNC_TRANSMIT
    if (SBC_FS26_TRANS_ON_GOING == Sbc_fs26_GetAsyncTransmissionStatus())
    {
        return E_NOT_OK;
    }
#endif
    eResult = Sbc_fs26_ReadRegister(bIsFailSafe, u8Addr, pFrame);
#ifdef SBC_FS26_ASYNC_TRANSMIT
    if (E_OK == eResult)
    {
        eResult = Sbc_WaitAsyncDone();
    }
#endif
    if (E_OK == eResult)
    {
        *pData = pFrame->u16ReadData;
    }

    return eResult;
}

/*!
 * @brief       Write one FS26 register through RTD and wait for SPI completion.
 *
 * @param[in]   bIsFailSafe: TRUE selects the fail-safe register map.
 * @param[in]   u8Addr: Register address.
 * @param[in]   u16Data: Register value to write.
 * @param[out]  void
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_WriteReg(boolean bIsFailSafe, uint8 u8Addr, uint16 u16Data)
{
    Std_ReturnType eResult;

    if (FALSE == Sbc_bInitialized)
    {
        return E_NOT_OK;
    }
#ifdef SBC_FS26_ASYNC_TRANSMIT
    if (SBC_FS26_TRANS_ON_GOING == Sbc_fs26_GetAsyncTransmissionStatus())
    {
        return E_NOT_OK;
    }
#endif
    eResult = Sbc_fs26_WriteRegister(bIsFailSafe, u8Addr, u16Data);
#ifdef SBC_FS26_ASYNC_TRANSMIT
    if (E_OK == eResult)
    {
        eResult = Sbc_WaitAsyncDone();
    }
#endif
    return eResult;
}

/*!
 * @brief       Read the active FSSM configuration and return the current fault counter.
 *
 * @param[in]   void
 * @param[out]  pCounter: Current fault counter on success.
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_GetFaultCounter(uint8 *pCounter)
{
    static const uint8 au8FaultLimits[] = {2U, 6U, 8U, 12U};
    const Sbc_fs26_FssmRegType *pConfig = &Sbc_pRtdConfig->pInitConfig->xFssmReg;
    const uint16 u16ConfigMask = SBC_FS26_FS_FLT_ERR_CNT_LIMIT_MASK | SBC_FS26_FS_FLT_ERR_REACTION_MASK;
    uint16 u16Fssm;
    uint16 u16Count;
    uint16 u16LimitIndex;

    if ((NULL_PTR == pCounter) ||
        (E_OK != Sbc_ReadReg(TRUE, SBC_FS26_FS_I_FSSM_ADDR, &u16Fssm)))
    {
        return E_NOT_OK;
    }

    u16Count = u16Fssm & SBC_FS26_FS_FLT_ERR_CNT_MASK;
    if (SBC_FS26_FS_FLT_ERR_CNT_12 < u16Count)
    {
        return E_NOT_OK;
    }
    u16LimitIndex = (u16Fssm & SBC_FS26_FS_FLT_ERR_CNT_LIMIT_MASK) >> SBC_FS26_FS_FLT_ERR_CNT_LIMIT_SHIFT;
    Sbc_xInfo.u16Fssm = u16Fssm;
    Sbc_xInfo.u8FaultCounterLimit = au8FaultLimits[u16LimitIndex];
    Sbc_xInfo.bFaultConfigMatchesRtd = ((pConfig->u16FltErrCntLimit | pConfig->u16FltErrFs) ==
                                        (u16Fssm & u16ConfigMask));
    Sbc_xInfo.u8FaultCounter = (uint8)(u16Count >> SBC_FS26_FS_FLT_ERR_CNT_SHIFT);
    *pCounter = Sbc_xInfo.u8FaultCounter;

    return E_OK;
}

/*!
 * @brief       Release the FS0B output through the RTD sequence.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_ReleaseFs0b(void)
{
    return Sbc_fs26_FsxbRelease(SBC_FS26_FS_FS0B);
}

/*!
 * @brief       Mark the RSTB self-test and request a reset pulse through SPI.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_NOT_OK if the request returns without resetting the MCU.
 */
Std_ReturnType Sbc_RstbPathCheck(void)
{
    if (FALSE == Sbc_bInitialized)
    {
        return E_NOT_OK;
    }

    Sbc_xInfo.bRstbPathChecked = TRUE;
    Sbc_xInfo.bRstbPathOk = FALSE;
    if ((E_OK == Sbc_ClearResetFlags()) &&
        (E_OK == Sbc_WriteReg(FALSE, SBC_FS26_M_MEMORY0_ADDR, SBC_RSTB_CHECK_PENDING)) &&
        (E_OK == Sbc_WriteReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, SBC_FS26_FS_RSTB_REQ_MASK)))
    {
        /* With a working path the MCU resets and checks the retained key at boot. */
        Sbc_WaitForPathDiagnostic(SBC_RSTB_DIAG_WAIT_US);
        (void)Sbc_ReadReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &Sbc_xInfo.u16SafeIos1);
    }

    (void)Sbc_WriteReg(FALSE, SBC_FS26_M_MEMORY0_ADDR, SBC_RSTB_CHECK_FAILED);
    Sbc_ResetAfterPathFailure();
    return E_NOT_OK;
}

/*!
 * @brief       Assert FS0B and verify its driver state, pad sense, and diagnostic flag.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_Fs0bPathCheck(void)
{
    uint16 u16Ios;

    if (FALSE == Sbc_bInitialized)
    {
        return E_NOT_OK;
    }

    Sbc_xInfo.bFs0bPathChecked = TRUE;
    Sbc_xInfo.bFs0bPathOk = FALSE;
    if ((E_OK == Sbc_WriteReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, SBC_FS26_FS_FS0B_DIAG_MASK)) &&
        (E_OK == Sbc_WriteReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, SBC_FS26_FS_FS0B_REQ_MASK)))
    {
        Sbc_WaitForPathDiagnostic(SBC_FS0B_DIAG_WAIT_US);
        if (E_OK == Sbc_ReadReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &u16Ios))
        {
            Sbc_xInfo.u16SafeIos1 = u16Ios;
            Sbc_xInfo.bFs0bPathOk =
                (0U == (u16Ios & (SBC_FS26_FS_FS0B_DIAG_MASK | SBC_FS26_FS_FS0B_SNS_MASK |
                                   SBC_FS26_FS_FS0B_DRV_MASK)));
        }
    }

    if (FALSE == Sbc_xInfo.bFs0bPathOk)
    {
        Sbc_ResetAfterPathFailure();
        return E_NOT_OK;
    }
    return E_OK;
}

/*!
 * @brief       Copy the current supervision snapshot to the caller.
 *
 * @param[in]   void
 * @param[out]  pInfo: Destination for the supervision snapshot.
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_GetInfo(Sbc_InfoType *pInfo)
{
#if (STD_ON == SBC_TEST_ENABLE)
    Std_ReturnType eResult = E_NOT_OK;
    uint8 u8FaultCounter;
#endif

    if (NULL_PTR == pInfo)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

#if (STD_ON == SBC_TEST_ENABLE)
    /* CLI samples the live registers through the CDD already opened by
     * SbcTest_Init. The normal supervision task is not running in test mode.
     */
    (void)memset(&Sbc_xInfo, 0, sizeof(Sbc_xInfo));
    Sbc_xInfo.eInitResult = SbcTest_xInfo.eDriverInit;
    Sbc_xInfo.eInitDeviceResult = SbcTest_xInfo.eDeviceInit;
    Sbc_xInfo.bInitDeviceRequested = (E_OK == SbcTest_xInfo.eDriverInit);
    Sbc_xInfo.eDevState = FS_STATES_INVALID;
    Sbc_xInfo.u8FaultCounter = 0xFFU;
    Sbc_xInfo.eBootResetReadResult = E_NOT_OK;
    Sbc_xInfo.eBootResetClearResult = E_NOT_OK;
    Sbc_xInfo.eBootDiagnosticsResult = E_NOT_OK;
    Sbc_xInfo.eMcuResetCountResult = E_NOT_OK;
    Sbc_xInfo.eResetCause = Sbc_MapResetReason();
    Sbc_xInfo.u32McuResetRaw = (uint32)Mcu_GetResetRawValue();
    Sbc_LoadWatchdogTiming();

    if (E_OK == SbcTest_xInfo.eDriverInit)
    {
        eResult = Sbc_ReadReg(FALSE, SBC_FS26_M_DEVICEID_ADDR, &Sbc_xInfo.u16DeviceId);
        eResult |= Sbc_ReadReg(FALSE, SBC_FS26_M_PROGID_ADDR, &Sbc_xInfo.u16ProgId);
        eResult |= Sbc_ReadReg(FALSE, SBC_FS26_M_COM_FLG_ADDR, &Sbc_xInfo.u16ComFlg);
        eResult |= Sbc_ReadReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &Sbc_xInfo.u16SafeIos1);
        eResult |= Sbc_ReadSafetyFlags();
        eResult |= Sbc_GetFaultCounter(&u8FaultCounter);
        Sbc_ReadDeviceStatus();
        Sbc_ReadFccuDiagnostics();
        if ((FALSE == Sbc_xInfo.bDeviceStateValid) || (FS_STATES_INVALID == Sbc_xInfo.eDevState) ||
            (FALSE == Sbc_xInfo.bFccuDiagValid))
        {
            eResult = E_NOT_OK;
        }
    }
#endif

    (void)memcpy(pInfo, &Sbc_xInfo, sizeof(Sbc_InfoType));

#if (STD_ON == SBC_TEST_ENABLE)
    return eResult;
#else
    return (Std_ReturnType)E_OK;
#endif
}

/*!
 * @brief       Return a display name for an FS26 device state.
 *
 * @param[in]   eState: FS26 device state.
 * @param[out]  void
 *
 * @return      Read-only display name.
 */
const char *Sbc_StateName(Sbc_fs26_DeviceState eState)
{
    const char *pcName;

    switch (eState)
    {
        case FS_STATES_DEBUG_ENTRY:  pcName = "DEBUG_ENTRY";  break;
        case FS_STATES_MONITORING:   pcName = "MONITORING";   break;
        case FS_STATES_RSTB_RELEASE: pcName = "RSTB_RELEASE"; break;
        case FS_STATES_INIT_FS:      pcName = "INIT_FS";      break;
        case FS_STATES_FS0B_ASSERT:  pcName = "FS0B_ASSERT";  break;
        case FS_STATES_NORMAL_FS:    pcName = "NORMAL_FS";    break;
        default:                     pcName = "INVALID";      break;
    }

    return pcName;
}

/*!
 * @brief       Clear the FS26 RSTB event and diagnostic flags and confirm by readback.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_ClearResetFlags(void)
{
    const uint16 u16Mask = SBC_FS26_FS_RSTB_EVENT_MASK | SBC_FS26_FS_EXT_RSTB_MASK |
                           SBC_FS26_FS_RSTB_DIAG_MASK;
    uint16 u16Ios;

    if ((E_OK != Sbc_WriteReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, u16Mask)) ||
        (E_OK != Sbc_ReadReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &u16Ios)))
    {
        return E_NOT_OK;
    }
    return (0U == (u16Ios & u16Mask)) ? E_OK : E_NOT_OK;
}

/*!
 * @brief       Return a display name for the MCU reset cause.
 *
 * @param[in]   eCause: MCU reset cause.
 * @param[out]  void
 *
 * @return      Read-only display name.
 */
const char *Sbc_ResetCauseName(Sbc_ResetCauseType eCause)
{
    const char *pcName;

    switch (eCause)
    {
        case SBC_RESET_PIN_RSTB: pcName = "External reset pin"; break;
        case SBC_RESET_DEBUG:    pcName = "debug";           break;
        case SBC_RESET_SOFTWARE: pcName = "software";        break;
        case SBC_RESET_POWER_ON: pcName = "power-on";        break;
        case SBC_RESET_MULTIPLE: pcName = "multiple";        break;
        case SBC_RESET_OTHER:    pcName = "other";           break;
        default:                 pcName = "unknown";         break;
    }

    return pcName;
}

#endif

#ifdef __cplusplus
}
#endif

/** @} */
