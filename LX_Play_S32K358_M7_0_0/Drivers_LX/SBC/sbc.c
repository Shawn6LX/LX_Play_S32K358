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

/*==================================================================================================
*                                          INCLUDE FILES
==================================================================================================*/
#include <string.h>
#include "sbc.h"
#include "Mcu.h"
/*==================================================================================================
*                      LOCAL TYPEDEFS(STRUCTURES, UNIONS, ENUMS) OR MACROS
==================================================================================================*/
/**
* @brief   Any thermal event reported by M_TSD_FLG, used by SSR-SbcMon-020.
*/
#define SBC_TSD_ANY_MASK        ((uint16)(SBC_FS26_M_LDO1TSD_I_MASK | SBC_FS26_M_LDO2TSD_I_MASK | \
                                          SBC_FS26_M_CORETSD_I_MASK | SBC_FS26_M_TRK1TSD_I_MASK | \
                                          SBC_FS26_M_TRK2TSD_I_MASK  | SBC_FS26_M_VPRETSD_I_MASK | \
                                          SBC_FS26_M_GPIO1TSD_I_MASK | SBC_FS26_M_TWARN_I_MASK))

/**
* @brief   Any SPI error reported by M_COM_FLG, used by SSR-SbcMon-019.
*/
#define SBC_COM_ERR_MASK        ((uint16)(SBC_FS26_M_MSPI_REQ_I_MASK | \
                                          SBC_FS26_M_MSPI_CLK_I_MASK | \
                                          SBC_FS26_M_MSPI_CRC_I_MASK))

/**
* @brief   Voltage monitoring group of FS_GRL_FLAGS, used by SSR-SbcMon-014.
*/
#define SBC_GRL_RAIL_MASK       ((uint16)SBC_FS26_FS_FS_REG_OVUV_G_MASK)
/*==================================================================================================
*                                 LOCAL CONSTANTS OR VARIABLES
==================================================================================================*/
/* Module state and last snapshot. */
static boolean      Sbc_bInitialized = FALSE;
static Sbc_InfoType Sbc_xInfo;

/* Supervision time base, all counters are wrap safe tick deltas. */
static uint32 Sbc_u32LastTick;
static uint32 Sbc_u32WdgRemain;
static uint32 Sbc_u32Fs0bRemain;
static uint32 Sbc_u32FaultRemain;
static uint32 Sbc_u32TsdRemain;
static uint32 Sbc_u32WdgPeriodTicks;
static uint32 Sbc_u32Fs0bPeriodTicks;
static uint32 Sbc_u32FaultPeriodTicks;
static uint32 Sbc_u32TsdPeriodTicks;
/*==================================================================================================
*                            LOCAL FUNCTION DECLARATIONS
==================================================================================================*/
static uint32 Sbc_TicksFromMs(uint32 u32Ms);
static Sbc_ResetCauseType Sbc_MapResetReason(void);
static uint32 Sbc_ElapsedTicks(void);
static boolean Sbc_IsDue(uint32 *pRemainTicks, uint32 u32DeltaTicks, uint32 u32PeriodTicks);
static void Sbc_MonitorFs0b(void);
static void Sbc_MonitorFaultCounter(void);
static void Sbc_MonitorTemperature(void);
static void Sbc_DeferredPathChecks(void);
#ifdef SBC_FS26_ASYNC_TRANSMIT
static Std_ReturnType Sbc_WaitAsyncDone(void);
#endif
/*==================================================================================================
*                                         LOCAL FUNCTIONS
==================================================================================================*/
/*!
 * @brief       Map the MCU reset reason to the module type. SSR-SbcMon-001.
 * @details     Only MCU_F_EXR_RESET (external reset, the RSTB pin) counts as "the
 *              SBC reset the MCU". A debugger reset must not be reported as RSTB.
 *
 * @param[in]   eReason: Mcu_GetResetReason() value.
 * @param[out]  void
 *
 * @return      Module reset cause.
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
 * @brief       Convert a millisecond value into system counter ticks.
 *
 * @param[in]   u32Ms: time in ms.
 * @param[out]  void
 *
 * @return      Time in ticks.
 */
static uint32 Sbc_TicksFromMs(uint32 u32Ms)
{
    return OsIf_MicrosToTicks(u32Ms * 1000U, (OsIf_CounterType)OSIF_COUNTER_SYSTEM);
}

/*!
 * @brief       Ticks elapsed since the previous call.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      Elapsed ticks, wrap safe.
 */
static uint32 Sbc_ElapsedTicks(void)
{
    uint32 u32Now = OsIf_GetCounter((OsIf_CounterType)OSIF_COUNTER_SYSTEM);
    uint32 u32Delta = u32Now - Sbc_u32LastTick;

    Sbc_u32LastTick = u32Now;

    return u32Delta;
}

/*!
 * @brief       Single shot timer helper.
 *
 * @param[in]   pRemainTicks: remaining ticks, reloaded when the timer expires.
 * @param[in]   u32DeltaTicks: ticks elapsed since the previous call.
 * @param[in]   u32PeriodTicks: period in ticks.
 * @param[out]  void
 *
 * @return      TRUE when the period elapsed.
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
        *pRemainTicks = u32PeriodTicks;
        bDue = TRUE;
    }

    return bDue;
}

/*!
 * @brief       FS0B supervision, SSR-SbcMon-002.
 * @details     FS0B_SNS is the pad sense, active low. When it is asserted the
 *              safety reason is read from FS_GRL_FLAGS.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_MonitorFs0b(void)
{
    uint16 u16Ios = 0U;
    uint16 u16Flags = 0U;

    if (E_OK != Sbc_ReadReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &u16Ios))
    {
        return;
    }

    Sbc_xInfo.u16SafeIos1 = u16Ios;

    if (0U == (u16Ios & SBC_FS26_FS_FS0B_SNS_MASK))
    {
        Sbc_xInfo.u32Fs0bAssertCnt++;

        if (E_OK == Sbc_ReadReg(TRUE, SBC_FS26_FS_GRL_FLAGS_ADDR, &u16Flags))
        {
            Sbc_xInfo.u16GrlFlags = u16Flags;
        }
    }
}

/*!
 * @brief       Fault error counter supervision, SSR-SbcMon-016.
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

    Sbc_xInfo.u8FaultCounter = u8Counter;

    if (u8Counter >= SBC_FAULT_COUNTER_LIMIT)
    {
        Sbc_xInfo.bFaultLimitReached = TRUE;
    }
}

/*!
 * @brief       Thermal supervision, SSR-SbcMon-020.
 * @details     The die temperature itself is an analog channel (AMUX). The
 *              digital evidence available over SPI is the thermal warning and
 *              the per rail thermal shutdown flags.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_MonitorTemperature(void)
{
    uint16 u16Tsd = 0U;

    if (E_OK != Sbc_ReadReg(FALSE, SBC_FS26_M_TSD_FLG_ADDR, &u16Tsd))
    {
        return;
    }

    Sbc_xInfo.u16TsdFlg = u16Tsd;

    if (0U != (u16Tsd & SBC_TSD_ANY_MASK))
    {
        Sbc_xInfo.u32TsdStreak++;

        if (Sbc_xInfo.u32TsdStreak >= SBC_TSD_LIMIT)
        {
            Sbc_xInfo.bTsdAlarm = TRUE;
        }
    }
    else
    {
        Sbc_xInfo.u32TsdStreak = 0U;
    }
}

/*!
 * @brief       Run the path self-checks once the device is operational.
 * @details     IM chapter 6.3.1: the RSTB path check is expected after the first
 *              INIT_FS was closed and the fault error counter decreased to zero.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_DeferredPathChecks(void)
{
    if ((FALSE == Sbc_xInfo.bWatchdogEnabled) || (0U != Sbc_xInfo.u8FaultCounter))
    {
        return;
    }

#if (STD_ON == SBC_FS0B_PATH_CHECK)
    if (FALSE == Sbc_xInfo.bFs0bPathChecked)
    {
        (void)Sbc_Fs0bPathCheck();
    }
#endif

#if (STD_ON == SBC_RSTB_PATH_CHECK)
    if (FALSE == Sbc_xInfo.bRstbPathChecked)
    {
        /* This request resets the MCU, the result is known on the next boot. */
        (void)Sbc_RstbPathCheck();
    }
#endif
}
/*==================================================================================================
*                                        GLOBAL FUNCTIONS
==================================================================================================*/
/*!
 * @brief       Initialise the FS26 driver and the supervision.
 * @details     Integration Manual chapter 4.1: the MCU, Port, Mcl and Spi modules
 *              are initialized before this call. Sbc_fs26_Init() only stores the
 *              configuration, Sbc_fs26_InitDevice() writes the INIT_FS registers,
 *              closes the window and releases FS0B.
 *
 * @param[in]   pConfig: post-build configuration, NULL_PTR with precompile support.
 * @param[out]  void
 *
 * @return      E_OK when the driver is ready, E_NOT_OK otherwise.
 */
void Sbc_Init(void)
{
    uint16 u16Value = 0U;
#if (STD_ON == SBC_INIT_DEVICE)
    Std_ReturnType eResult = (Std_ReturnType)E_NOT_OK;
#endif

    (void)memset(&Sbc_xInfo, 0, sizeof(Sbc_xInfo));
    Sbc_xInfo.eInitResult = E_NOT_OK;
    Sbc_xInfo.eInitDeviceResult = E_NOT_OK;
    Sbc_xInfo.eDevState = FS_STATES_INVALID;

    /* SSR-SbcMon-001: the MCU reset source, sampled before any FS26 flag is used. */
    Sbc_xInfo.eResetCause = Sbc_MapResetReason();

    /* Supervision time base, the watchdog is serviced on the first cycle. */
    Sbc_u32WdgPeriodTicks   = Sbc_TicksFromMs(SBC_WDG_REFRESH_MS);
    Sbc_u32Fs0bPeriodTicks  = Sbc_TicksFromMs(SBC_FS0B_MONITOR_MS);
    Sbc_u32FaultPeriodTicks = Sbc_TicksFromMs(SBC_FAULT_MONITOR_MS);
    Sbc_u32TsdPeriodTicks   = Sbc_TicksFromMs(SBC_TSD_MONITOR_MS);
    Sbc_u32WdgRemain        = 0U;
    Sbc_u32Fs0bRemain       = Sbc_u32Fs0bPeriodTicks;
    Sbc_u32FaultRemain      = Sbc_u32FaultPeriodTicks;
    Sbc_u32TsdRemain        = Sbc_u32TsdPeriodTicks;
    Sbc_u32LastTick         = OsIf_GetCounter((OsIf_CounterType)OSIF_COUNTER_SYSTEM);

    /* Driver configuration, precompile or post-build. */
#if (STD_ON == SBC_FS26_PRECOMPILE_SUPPORT)
    Sbc_xInfo.eInitResult = Sbc_fs26_Init(NULL_PTR);
#else
    Sbc_xInfo.eInitResult = Sbc_fs26_Init(&Sbc_fs26_xConfig);
#endif

    if ((Std_ReturnType)E_OK != Sbc_xInfo.eInitResult)
    {
        return;
    }

    Sbc_bInitialized = TRUE;

    /* Identification. */
    if (E_OK == Sbc_ReadReg(FALSE, SBC_FS26_M_DEVICEID_ADDR, &u16Value))
    {
        Sbc_xInfo.u16DeviceId = u16Value;
    }

    if (E_OK == Sbc_ReadReg(FALSE, SBC_FS26_M_PROGID_ADDR, &u16Value))
    {
        Sbc_xInfo.u16ProgId = u16Value;
    }

    /* FS26 RSTB_EVENT, a latched event: it is set at every FS26 power-up and is
     * not cleared by an MCU reset. It is not the reset cause, see eResetCause. */
    if (E_OK == Sbc_ReadReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &u16Value))
    {
        Sbc_xInfo.u16SafeIos1 = u16Value;
        Sbc_xInfo.bRSTBEvent = (0U != (u16Value & SBC_FS26_FS_RSTB_EVENT_MASK));
        Sbc_xInfo.bExtRSTB = (0U != (u16Value & SBC_FS26_FS_EXT_RSTB_MASK));
    }

    /* SSR-SbcMon-003/014: initial fail-safe flags. */
    if (E_OK == Sbc_ReadReg(TRUE, SBC_FS26_FS_GRL_FLAGS_ADDR, &u16Value))
    {
        Sbc_xInfo.u16GrlFlags = u16Value;
        Sbc_xInfo.bRailAlarm = (0U != (u16Value & SBC_GRL_RAIL_MASK));
    }

    /* The reset events are latched and were sampled above and from the MCU RGM.
     * Clear them now, so RSTB_EVENT at the next boot means a new event. */
    (void)Sbc_ClearResetFlags();

    /* SSR-SbcMon-005/006/007: FCCU configuration is written by InitDevice from
     * the CDD configuration, here the applied value is captured as evidence. */
    (void)Sbc_ReadReg(TRUE, SBC_FS26_FS_I_SAFE_INPUTS_ADDR, &Sbc_xInfo.u16SafeInputs);

    /* SSR-SbcMon-019: communication status. */
    (void)Sbc_ReadReg(FALSE, SBC_FS26_M_COM_FLG_ADDR, &Sbc_xInfo.u16ComFlg);

    /* SSR-SbcMon-012: the device must not be left in debug mode. */
    Sbc_xInfo.eDevState = Sbc_fs26_GetDeviceState();
    Sbc_xInfo.bDebugMode = (FS_STATES_DEBUG_ENTRY == Sbc_xInfo.eDevState);

#if (STD_ON == SBC_INIT_DEVICE)
    /* SSR-SbcMon-004/013: close INIT_FS and start the external watchdog. */
    eResult = Sbc_CloseInitFs();

    if (((Std_ReturnType)E_OK == eResult) && (TRUE == SBC_WDG_SERVABLE))
    {
        Sbc_u32WdgRemain = 0U;
    }
#else
    /* INIT_FS is kept open on purpose, see SBC_INIT_DEVICE in sbc.h. */
    Sbc_xInfo.eInitDeviceResult = E_NOT_OK;
#endif

#if (STD_ON == SBC_ABIST2_AT_STARTUP) && (STD_ON == SBC_FS26_ABIST2_CHECK_API)
    /* SSR-SbcMon-018: analog self-test of the supervised rails. */
    (void)Sbc_fs26_PerformAbist2Check(SBC_FS26_MOR_VCORE);
#endif
}

/*!
 * @brief       Cyclic supervision.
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
        (TRUE == Sbc_IsDue(&Sbc_u32WdgRemain, u32Delta, Sbc_u32WdgPeriodTicks)))
    {
        (void)Sbc_RefreshWatchdog();
    }

    /* SSR-SbcMon-002: FS0B supervision. */
    if (TRUE == Sbc_IsDue(&Sbc_u32Fs0bRemain, u32Delta, Sbc_u32Fs0bPeriodTicks))
    {
        Sbc_MonitorFs0b();
    }

    /* SSR-SbcMon-016: watchdog failure counter. */
    if (TRUE == Sbc_IsDue(&Sbc_u32FaultRemain, u32Delta, Sbc_u32FaultPeriodTicks))
    {
        Sbc_MonitorFaultCounter();
    }

    /* SSR-SbcMon-020: thermal supervision. */
    if (TRUE == Sbc_IsDue(&Sbc_u32TsdRemain, u32Delta, Sbc_u32TsdPeriodTicks))
    {
        Sbc_MonitorTemperature();
    }

    Sbc_DeferredPathChecks();
}

/*!
 * @brief       Refresh the external watchdog once.
 * @details     The safety diagnostics are read after every refresh, SSR-SbcMon-003,
 *              and the SPI status is evaluated for SSR-SbcMon-019.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK when the SBC accepted the refresh, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_RefreshWatchdog(void)
{
    Std_ReturnType eResult;
    uint16 u16Value = 0U;

    if ((FALSE == Sbc_bInitialized) || (FALSE == Sbc_xInfo.bWatchdogEnabled))
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    eResult = Sbc_fs26_WdRefresh();
    Sbc_xInfo.u32RefreshCnt++;

    if ((Std_ReturnType)E_OK != eResult)
    {
        Sbc_xInfo.u32RefreshErrCnt++;
        return eResult;
    }

    /* SSR-SbcMon-003: no refresh without a safety diagnostic read. */
    if (E_OK == Sbc_ReadReg(TRUE, SBC_FS26_FS_GRL_FLAGS_ADDR, &u16Value))
    {
        Sbc_xInfo.u16GrlFlags = u16Value;

        if (0U != u16Value)
        {
            Sbc_xInfo.u32GrlFaultCnt++;
        }

        /* SSR-SbcMon-014: rails supervision through the same flag word. */
        if (0U != (u16Value & SBC_GRL_RAIL_MASK))
        {
            Sbc_xInfo.bRailAlarm = TRUE;
        }
    }

    /* SSR-SbcMon-019: SPI CRC monitor, counted in consecutive cycles. */
    if (E_OK == Sbc_ReadReg(FALSE, SBC_FS26_M_COM_FLG_ADDR, &u16Value))
    {
        Sbc_xInfo.u16ComFlg = u16Value;

        if (0U != (u16Value & SBC_COM_ERR_MASK))
        {
            Sbc_xInfo.u32CrcErrStreak++;
            Sbc_xInfo.u32CrcErrCnt++;

            if (Sbc_xInfo.u32CrcErrStreak >= SBC_CRC_LIMIT)
            {
                Sbc_xInfo.bCrcAlarm = TRUE;
            }
        }
        else
        {
            Sbc_xInfo.u32CrcErrStreak = 0U;
        }
    }

    return eResult;
}

/*!
 * @brief       Close the INIT_FS window and start the watchdog.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK when the device reached NORMAL_FS, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_CloseInitFs(void)
{
    Std_ReturnType eResult;

    if (FALSE == Sbc_bInitialized)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    /* A window shorter than the task period can only end in a reset loop. */
    if (FALSE == SBC_WDG_SERVABLE)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    Sbc_xInfo.bInitDeviceRequested = TRUE;
    eResult = Sbc_fs26_InitDevice();
    Sbc_xInfo.eInitDeviceResult = eResult;
    Sbc_xInfo.eDevState = Sbc_fs26_GetDeviceState();
    Sbc_xInfo.bWatchdogEnabled = ((Std_ReturnType)E_OK == eResult) &&
                                 (FS_STATES_NORMAL_FS == Sbc_xInfo.eDevState);

    if (TRUE == Sbc_xInfo.bWatchdogEnabled)
    {
        Sbc_u32WdgRemain = 0U;
    }

    return eResult;
}

/*!
 * @brief       Disable the watchdog, debug only.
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

#ifdef SBC_FS26_ASYNC_TRANSMIT
/*!
 * @brief       Wait until the async SPI transfer completes or fails.
 * @details     In async builds Sbc_fs26_ReadRegister only queues the frame;
 *              the queued frame is filled later by Sbc_fs26_SpiNotification().
 *              Poll the CDD async status here, mirroring the CDD internal
 *              WaitTransmissionDone timeout policy.
 *
 * @return      E_OK when the transfer finished, E_NOT_OK on failure/timeout.
 */
static Std_ReturnType Sbc_WaitAsyncDone(void)
{
    Sbc_fs26_SpiAsyncStatusType eStatus;
    uint32 u32Timeout;
    uint32 u32RefTicks;
    uint32 u32ElapsedTicks = 0U;

    u32Timeout = OsIf_MicrosToTicks(SBC_FS26_ASYNC_TIMEOUT_U32, (OsIf_CounterType)OSIF_COUNTER_SYSTEM);
    u32RefTicks = OsIf_GetCounter((OsIf_CounterType)OSIF_COUNTER_SYSTEM);
    /* Wait until transmission finished. */
    do
    {
        eStatus = Sbc_fs26_GetAsyncTransmissionStatus();
        if (SBC_FS26_TRANS_FAILED == eStatus)
        {
            /* Fail state catches */
            break;
        }
        u32ElapsedTicks += OsIf_GetElapsed(&u32RefTicks, (OsIf_CounterType)OSIF_COUNTER_SYSTEM);
    } while ((u32ElapsedTicks <= u32Timeout) && (SBC_FS26_TRANS_ON_GOING == eStatus));

    return (SBC_FS26_TRANS_DONE == eStatus) ? (Std_ReturnType)E_OK : (Std_ReturnType)E_NOT_OK;
}
#endif

/*!
 * @brief       Read one register through the RTD driver.
 *
 * @param[in]   bIsFailSafe: register map.
 * @param[in]   u8Addr: register address.
 * @param[out]  pData: register content.
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_ReadReg(boolean bIsFailSafe, uint8 u8Addr, uint16 *pData)
{
    Sbc_fs26_RxFrameType xFrame = {0U, 0U};
    Std_ReturnType eResult;

    if (NULL_PTR == pData)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    eResult = Sbc_fs26_ReadRegister(bIsFailSafe, u8Addr, &xFrame);
#ifdef SBC_FS26_ASYNC_TRANSMIT
    /* Async: the queued frame is filled by the SPI completion callback, so
     * wait for DONE/FAILED before copying the register value. */
    if ((Std_ReturnType)E_OK == eResult)
    {
        eResult = Sbc_WaitAsyncDone();
    }
#endif

    if ((Std_ReturnType)E_OK == eResult)
    {
        *pData = xFrame.u16ReadData;
    }

    return eResult;
}

/*!
 * @brief       Write one register through the RTD driver.
 *
 * @param[in]   bIsFailSafe: register map.
 * @param[in]   u8Addr: register address.
 * @param[in]   u16Data: value to write.
 * @param[out]  void
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_WriteReg(boolean bIsFailSafe, uint8 u8Addr, uint16 u16Data)
{
    return Sbc_fs26_WriteRegister(bIsFailSafe, u8Addr, u16Data);
}

/*!
 * @brief       Read the fault error counter.
 *
 * @param[in]   void
 * @param[out]  pCounter: counter value.
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_GetFaultCounter(uint8 *pCounter)
{
    Std_ReturnType eResult;

    if (NULL_PTR == pCounter)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    eResult = Sbc_fs26_GetFaultErrorCounterValue(pCounter);

    if ((Std_ReturnType)E_OK == eResult)
    {
        Sbc_xInfo.u8FaultCounter = *pCounter;
    }

    return eResult;
}

/*!
 * @brief       Release FS0B through the RTD sequence.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK when the SBC accepted the release, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_ReleaseFs0b(void)
{
    return Sbc_fs26_FsxbRelease(SBC_FS26_FS_FS0B);
}

/*!
 * @brief       RSTB path self-check, SSR-SbcMon-008.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK when the path was proven, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_RstbPathCheck(void)
{
    Std_ReturnType eResult;
    uint16 u16Memory = 0U;
    uint16 u16Ios = 0U;

    if (FALSE == Sbc_bInitialized)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    eResult = Sbc_ReadReg(FALSE, SBC_FS26_M_MEMORY0_ADDR, &u16Memory);

    if ((Std_ReturnType)E_OK != eResult)
    {
        Sbc_xInfo.bRstbPathChecked = TRUE;
        Sbc_xInfo.bRstbPathOk = FALSE;
        return eResult;
    }

    if (SBC_RSTB_KEY_U16 == u16Memory)
    {
        /* The key survived, the RSTB request did reset the MCU. */
        (void)Sbc_WriteReg(FALSE, SBC_FS26_M_MEMORY0_ADDR, SBC_RSTB_I_KEY_U16);
        Sbc_xInfo.bRstbPathChecked = TRUE;
        Sbc_xInfo.bRstbPathOk = TRUE;
        return (Std_ReturnType)E_OK;
    }

    if (SBC_RSTB_I_KEY_U16 == u16Memory)
    {
        /* A previous attempt did not reset the MCU. */
        Sbc_xInfo.bRstbPathChecked = TRUE;
        Sbc_xInfo.bRstbPathOk = FALSE;
        return (Std_ReturnType)E_NOT_OK;
    }

    /* First pass: mark the attempt, then request RSTB. */
    eResult = Sbc_WriteReg(FALSE, SBC_FS26_M_MEMORY0_ADDR, SBC_RSTB_KEY_U16);

    if ((Std_ReturnType)E_OK == eResult)
    {
        eResult = Sbc_ReadReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &u16Ios);
    }

    if ((Std_ReturnType)E_OK == eResult)
    {
        eResult = Sbc_WriteReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR,
                               (uint16)(u16Ios | SBC_FS26_FS_RSTB_REQ_MASK));
    }

    /* Read back the diagnostic bit: set means the pad did not follow the command. */
    if ((Std_ReturnType)E_OK == eResult)
    {
        (void)Sbc_ReadReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &u16Ios);
    }

    /* Reaching this line means the MCU was not reset. */
    (void)Sbc_WriteReg(FALSE, SBC_FS26_M_MEMORY0_ADDR, SBC_RSTB_I_KEY_U16);
    Sbc_xInfo.bRstbPathChecked = TRUE;
    Sbc_xInfo.bRstbPathOk = FALSE;

    return (Std_ReturnType)E_NOT_OK;
}

/*!
 * @brief       FS0B path self-check, SSR-SbcMon-010.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK when the path was proven, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_Fs0bPathCheck(void)
{
    Std_ReturnType eResult;
    uint16 u16Ios = 0U;
    uint16 u16Check = 0U;

    if (FALSE == Sbc_bInitialized)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    eResult = Sbc_ReadReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &u16Ios);

    if ((Std_ReturnType)E_OK != eResult)
    {
        Sbc_xInfo.bFs0bPathChecked = TRUE;
        Sbc_xInfo.bFs0bPathOk = FALSE;
        return eResult;
    }

    /* Assert FS0B through the digital command. */
    eResult = Sbc_WriteReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR,
                           (uint16)(u16Ios | SBC_FS26_FS_FS0B_REQ_MASK));

    if ((Std_ReturnType)E_OK == eResult)
    {
        eResult = Sbc_ReadReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &u16Check);
    }

    if ((Std_ReturnType)E_OK == eResult)
    {
        /* FS0B_DIAG set means the pad does not follow the digital command. */
        Sbc_xInfo.bFs0bPathOk = (0U == (u16Check & SBC_FS26_FS_FS0B_DIAG_MASK));
    }

    /* Remove the request again, the FS0B release is a separate sequence. */
    (void)Sbc_WriteReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR,
                       (uint16)(u16Ios & (uint16)(~SBC_FS26_FS_FS0B_REQ_MASK)));

    Sbc_xInfo.bFs0bPathChecked = TRUE;

    return (TRUE == Sbc_xInfo.bFs0bPathOk) ? (Std_ReturnType)E_OK : (Std_ReturnType)E_NOT_OK;
}

/*!
 * @brief       Read the supervision snapshot.
 *
 * @param[in]   void
 * @param[out]  pInfo: destination.
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_GetInfo(Sbc_InfoType *pInfo)
{
    if (NULL_PTR == pInfo)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    (void)memcpy(pInfo, &Sbc_xInfo, sizeof(Sbc_InfoType));

    return (Std_ReturnType)E_OK;
}

/*!
 * @brief       Text of a device state.
 *
 * @param[in]   eState: device state.
 * @param[out]  void
 *
 * @return      Read only string.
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
 * @brief       Reset cause of the MCU. SSR-SbcMon-001.
 *
 * @param[in]   void
 * @param[out]  pCause: reset cause.
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_GetResetCause(Sbc_ResetCauseType *pCause)
{
    if (NULL_PTR == pCause)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    *pCause = Sbc_xInfo.eResetCause;

    return (Std_ReturnType)E_OK;
}

/*!
 * @brief       Clear the latched FS26 reset event flags. SSR-SbcMon-001.
 * @details     FS_SAFE_IOS_1 is clear-on-write: writing '1' clears RSTB_EVENT
 *              and EXT_RSTB. Every command bit is written as 0, so the request
 *              bits (RSTB_REQ, FS0B_REQ, FS1B_REQ, GOTO_INIT) stay inactive.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_ClearResetFlags(void)
{
    if (FALSE == Sbc_bInitialized)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    return Sbc_WriteReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR,
                        (uint16)(SBC_FS26_FS_RSTB_EVENT_MASK | SBC_FS26_FS_EXT_RSTB_MASK));
}

/*!
 * @brief       Text of a reset cause.
 *
 * @param[in]   eCause: reset cause.
 * @param[out]  void
 *
 * @return      Read only string.
 */
const char *Sbc_ResetCauseName(Sbc_ResetCauseType eCause)
{
    const char *pcName;

    switch (eCause)
    {
        case SBC_RESET_PIN_RSTB: pcName = "RSTB pin (FS26)"; break;
        case SBC_RESET_DEBUG:    pcName = "debug";           break;
        case SBC_RESET_SOFTWARE: pcName = "software";        break;
        case SBC_RESET_POWER_ON: pcName = "power-on";        break;
        case SBC_RESET_MULTIPLE: pcName = "multiple";        break;
        case SBC_RESET_OTHER:    pcName = "other";           break;
        default:                 pcName = "unknown";         break;
    }

    return pcName;
}

#ifdef __cplusplus
}
#endif

/** @} */
