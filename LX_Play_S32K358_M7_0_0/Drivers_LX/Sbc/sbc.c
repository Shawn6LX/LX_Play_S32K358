/*==================================================================================================
*   Project              : LX_Play_S32K358
*   Platform             : Cortex-M7
*   Board                : FRDM-A-S32K358
*   Peripheral           : SBC (NXP FS26)
*
*   Toolchain            : S32 Design Studio 3.6.10
*   RTD Version          : S32K3_RTD_7_0_0_QLP03_D2512
*   SW  Version          : V1.0
==================================================================================================*/
/**
*   @file       sbc.c
*   @brief      SBC (FS26) monitor module of LX_Play_S32K358.
*   @author     Shawn.Liu
*   @version    V1.0
*   @date       2026-12-06
*
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                          INCLUDE FILES
==================================================================================================*/
#include "sbc.h"
#include "sbc_fs26.h"
#include "sbc_spi.h"
#include "sbc_fccu.h"
#include "cli.h"

/*==================================================================================================
*                      LOCAL TYPEDEFS(STRUCTURES, UNIONS, ENUMS) OR MACROS
==================================================================================================*/
#define SBC_MASK_U16(mask)              ((uint16)(mask))

/*==================================================================================================
*                                 LOCAL CONSTANTS OR VARIABLES
==================================================================================================*/
static SBC_StatusType Sbc_Status;

static uint32  Sbc_TickMs = 0U;
static uint32  Sbc_LastDiagEventMs = 0xFFFFFFFFU;
static uint8   Sbc_CrcErrorCycles = 0U;
static uint8   Sbc_TemperatureOvtCycles = 0U;
static uint8   Sbc_WatchdogErrorCycles = 0U;
static boolean Sbc_Fs0bAssertedReported = FALSE;

/*==================================================================================================
*                                 GLOBAL CONSTANTS OR VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                         LOCAL FUNCTIONS
==================================================================================================*/
/*!
 * @brief       Functional reset of the MCU.
 * @details     The MCU driver reset API is not generated in the current configuration
 *              (MCU_PERFORM_RESET_API == STD_OFF), therefore the ARMv7-M AIRCR is used:
 *              VECTKEY = 0x05FA, SYSRESETREQ = 1.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void (does not return)
 */
static void SBC_PerformReset(void)
{
    *((volatile uint32 *)0xE000ED0CU) = 0x05FA0004U;
    for (;;)
    {
        /* Wait for the reset. */
    }
}

/*!
 * @brief       Return a printable name of an SBC event.
 *
 * @param[in]   event : Event type.
 * @param[out]  void
 *
 * @return      Constant string.
 */
const char * SBC_GetEventName(SBC_EventType event)
{
    const char *name;

    switch (event)
    {
        case SBC_EVENT_NONE:                 name = "none";                      break;
        case SBC_EVENT_RESET_CAUSE_RSTB:     name = "reset cause RSTB";          break;
        case SBC_EVENT_FS0B_ASSERTED:        name = "FS0B asserted";             break;
        case SBC_EVENT_SPI_DIAGNOSTIC:       name = "SPI safety diagnostic";     break;
        case SBC_EVENT_RSTB_PATH_FAILURE:    name = "RSTB path check failed";    break;
        case SBC_EVENT_FS0B_PATH_FAILURE:    name = "FS0B path check failed";    break;
        case SBC_EVENT_ABIST_FAILURE:        name = "BIST failure";              break;
        case SBC_EVENT_SPI_CRC_WARNING:      name = "SPI CRC warning";           break;
        case SBC_EVENT_OVERTEMPERATURE:      name = "overtemperature";           break;
        case SBC_EVENT_POWER_RAIL:           name = "power rail out of range";   break;
        case SBC_EVENT_WD_FAULT_COUNTER:     name = "watchdog fault counter";    break;
        case SBC_EVENT_WD_REFRESH_ERROR:     name = "watchdog refresh error";    break;
        case SBC_EVENT_RESET_COUNT_EXCEEDED: name = "reset counter exceeded";    break;
        case SBC_EVENT_DEBUG_MODE:           name = "debug mode active";         break;
        case SBC_EVENT_FCCU_CONFIG:          name = "FCCU configuration";        break;
        case SBC_EVENT_COMMUNICATION:        name = "SPI communication";         break;
        default:                             name = "unknown";                   break;
    }

    return name;
}

/*!
 * @brief       Register and report one event.
 *
 * @param[in]   event   : Event type.
 * @param[in]   detail  : Event detail.
 * @param[out]  void
 *
 * @return      void
 */
static void SBC_RaiseEvent(SBC_EventType event, uint16 detail)
{
    Sbc_Status.eventCount++;
    Sbc_Status.lastEvent = event;
    Sbc_Status.lastDetail = detail;

    SBC_ReportEvent(event, detail);
}

/*!
 * @brief       Raise a diagnostic event at most once per period.
 * @details     The SPI/FCCU diagnostic bits may stay set over several refresh cycles, the
 *              corresponding CAN message shall not be flooded.
 *
 * @param[in]   event    : Event type.
 * @param[in]   detail   : Event detail.
 * @param[in]   periodMs : Minimum delay between two reports.
 * @param[out]  void
 *
 * @return      void
 */
static void SBC_RaisePeriodicEvent(SBC_EventType event, uint16 detail, uint32 periodMs)
{
    if ((0xFFFFFFFFU == Sbc_LastDiagEventMs) ||
        ((Sbc_TickMs - Sbc_LastDiagEventMs) >= periodMs))
    {
        Sbc_LastDiagEventMs = Sbc_TickMs;
        SBC_RaiseEvent(event, detail);
    }
}

/*!
 * @brief       Read the status registers and update the diagnostic snapshot.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK when all read accesses succeeded.
 */
static Std_ReturnType SBC_UpdateSnapshot(void)
{
    Std_ReturnType status = E_OK;
    uint16 value = 0U;

    if (E_OK == SbcFs26_ReadFsReg(SBC_FS26_FS_STATES_ADDR, &value))
    {
        Sbc_Status.lastStates = value;
    }
    else
    {
        status = E_NOT_OK;
    }

    if (E_OK == SbcFs26_ReadFsReg(SBC_FS26_FS_GRL_FLAGS_ADDR, &value))
    {
        Sbc_Status.lastGrlFlags = value;
    }
    else
    {
        status = E_NOT_OK;
    }

    if (E_OK == SbcFs26_ReadFsReg(SBC_FS26_FS_DIAG_SAFETY1_ADDR, &value))
    {
        Sbc_Status.lastDiagSafety1 = value;
    }
    else
    {
        status = E_NOT_OK;
    }

    if (E_OK == SbcFs26_ReadFsReg(SBC_FS26_FS_DIAG_SAFETY2_ADDR, &value))
    {
        Sbc_Status.lastDiagSafety2 = value;
    }
    else
    {
        status = E_NOT_OK;
    }

    if (E_OK == SbcFs26_ReadFsReg(SBC_FS26_FS_SAFE_IOS_1_ADDR, &value))
    {
        Sbc_Status.lastSafeIos1 = value;
    }
    else
    {
        status = E_NOT_OK;
    }

    Sbc_Status.spiErrorCount = SbcFs26_GetSpiErrorCount();

    return status;
}

/*!
 * @brief       SSR-SbcMon-014: check the SBC voltage monitor status.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void SBC_MonitorPowerRails(void)
{
    uint16 status = 0U;

    if (E_OK != SbcFs26_ReadFsReg(SBC_FS26_FS_OVUV_REG_STATUS_ADDR, &status))
    {
        return;
    }

    Sbc_Status.lastOvuvStatus = status;

    if (0U != status)
    {
        /* A critical rail deviation is latched by the FS26, the SBC already reacts with
         * RSTB/FS0B (see FS_I_OVUV_SAFE_REACTIONx); request the safe state immediately. */
        SBC_Shutdown(SBC_EVENT_POWER_RAIL, status);
    }
}

/*!
 * @brief       SSR-SbcMon-002: check the FS0B safety output every 500 ms.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void SBC_MonitorFs0b(void)
{
    uint16 safeIos1 = 0U;

    if (E_OK != SbcFs26_ReadFsReg(SBC_FS26_FS_SAFE_IOS_1_ADDR, &safeIos1))
    {
        return;
    }
    Sbc_Status.lastSafeIos1 = safeIos1;

    if (SBC_FS26_FS_FS0B_SNS_LOW == (safeIos1 & SBC_FS26_FS_FS0B_SNS_MASK))
    {
        if (FALSE == Sbc_Fs0bAssertedReported)
        {
            /* Read the reason of the assertion: global fault flags + voltage monitors. */
            (void)SBC_UpdateSnapshot();
            SBC_RaiseEvent(SBC_EVENT_FS0B_ASSERTED, Sbc_Status.lastGrlFlags);
            Sbc_Fs0bAssertedReported = TRUE;
        }
    }
    else
    {
        Sbc_Fs0bAssertedReported = FALSE;
    }
}

/*!
 * @brief       SSR-SbcMon-020: check the SBC die temperature flags every 100 ms.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void SBC_MonitorTemperature(void)
{
    uint16 tsdFlags = 0U;

    if (E_OK != SbcFs26_ReadMainReg(SBC_FS26_M_TSD_FLG_ADDR, &tsdFlags))
    {
        return;
    }

    if (0U != (tsdFlags & SBC_FS26_M_TSD_ALL_MASK))
    {
        if (Sbc_TemperatureOvtCycles < 0xFFU)
        {
            Sbc_TemperatureOvtCycles++;
        }
        if (Sbc_TemperatureOvtCycles >= (uint8)SBC_CFG_TEMP_OVT_CONSECUTIVE)
        {
            SBC_Shutdown(SBC_EVENT_OVERTEMPERATURE, tsdFlags);
        }
    }
    else
    {
        Sbc_TemperatureOvtCycles = 0U;
    }
}

/*!
 * @brief       SSR-SbcMon-003/015/016/019: watchdog refresh and post-refresh diagnostics.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void SBC_ServiceWatchdog(void)
{
    Std_ReturnType status;
    uint16 grlFlags = 0U;
    uint16 diag1 = 0U;
    uint16 diag2 = 0U;
    uint8 faultCounter = 0U;

    status = SbcFs26_WatchdogRefresh();
    if (E_OK != status)
    {
        /* A single SPI glitch is retried by the driver, count consecutive failures. */
        if (Sbc_WatchdogErrorCycles < 0xFFU)
        {
            Sbc_WatchdogErrorCycles++;
        }
        if (Sbc_WatchdogErrorCycles >= (uint8)SBC_CFG_CRC_ERR_CONSECUTIVE)
        {
            SBC_RaiseEvent(SBC_EVENT_WD_REFRESH_ERROR, (uint16)Sbc_WatchdogErrorCycles);
            Sbc_WatchdogErrorCycles = 0U;
        }
        Sbc_Status.spiErrorCount = SbcFs26_GetSpiErrorCount();
        return;
    }
    Sbc_WatchdogErrorCycles = 0U;

    (void)SbcFs26_ReadFsReg(SBC_FS26_FS_GRL_FLAGS_ADDR, &grlFlags);
    (void)SbcFs26_ReadFsReg(SBC_FS26_FS_DIAG_SAFETY1_ADDR, &diag1);
    (void)SbcFs26_ReadFsReg(SBC_FS26_FS_DIAG_SAFETY2_ADDR, &diag2);

    Sbc_Status.lastGrlFlags = grlFlags;
    Sbc_Status.lastDiagSafety1 = diag1;
    Sbc_Status.lastDiagSafety2 = diag2;
    Sbc_Status.spiErrorCount = SbcFs26_GetSpiErrorCount();

    /* SSR-SbcMon-015: the refresh was rejected by the FS26 (bad timing or bad data). */
    if (0U != (grlFlags & SBC_FS26_FS_FS_WD_G_BAD_REFRESH))
    {
        SBC_RaiseEvent(SBC_EVENT_WD_REFRESH_ERROR, grlFlags);
    }

    /* SSR-SbcMon-003: SPI / safety diagnostics after every watchdog refresh. */
    if (0U != (diag1 & (SBC_FS26_FS_SPI_FS_CRC_MASK | SBC_FS26_FS_SPI_FS_REQ_MASK | SBC_FS26_FS_SPI_FS_CLK_MASK)))
    {
        SBC_RaisePeriodicEvent(SBC_EVENT_SPI_DIAGNOSTIC, diag1, 1000U);
    }

    /* SSR-SbcMon-017: the FS26 reports a fault on the FCCU1/FCCU2/ERRMON inputs. */
    if (0U != (diag2 & (SBC_FS26_FS_FCCU1_MASK | SBC_FS26_FS_FCCU2_MASK |
                        SBC_FS26_FS_FCCU12_MASK | SBC_FS26_FS_ERRMON_MASK)))
    {
        SBC_RaisePeriodicEvent(SBC_EVENT_SPI_DIAGNOSTIC, diag2, 1000U);
    }

    /* SSR-SbcMon-019: consecutive SPI CRC errors. */
    if (0U != (diag1 & SBC_FS26_FS_SPI_FS_CRC_MASK))
    {
        if (Sbc_CrcErrorCycles < 0xFFU)
        {
            Sbc_CrcErrorCycles++;
        }
        if ((uint8)SBC_CFG_CRC_ERR_CONSECUTIVE == Sbc_CrcErrorCycles)
        {
            SBC_RaiseEvent(SBC_EVENT_SPI_CRC_WARNING, (uint16)Sbc_CrcErrorCycles);
        }
    }
    else
    {
        Sbc_CrcErrorCycles = 0U;
    }

    /* SSR-SbcMon-016: read the watchdog fault counter after each refresh. */
    if (E_OK == SbcFs26_GetFaultErrorCounter(&faultCounter))
    {
        Sbc_Status.faultErrCounter = faultCounter;
        if (faultCounter >= (uint8)SBC_CFG_WD_FAULT_CNT_THRESHOLD)
        {
            SBC_Shutdown(SBC_EVENT_WD_FAULT_COUNTER, (uint16)faultCounter);
        }
    }

    /* Clear the evaluated flags, each interval is measured independently. */
    (void)SbcFs26_WriteFsReg(SBC_FS26_FS_DIAG_SAFETY1_ADDR,
                             SBC_MASK_U16(SBC_FS26_FS_SPI_FS_CRC_MASK | SBC_FS26_FS_SPI_FS_REQ_MASK |
                                          SBC_FS26_FS_SPI_FS_CLK_MASK));
    (void)SbcFs26_WriteFsReg(SBC_FS26_FS_DIAG_SAFETY2_ADDR,
                             SBC_MASK_U16(SBC_FS26_FS_FCCU1_MASK | SBC_FS26_FS_FCCU2_MASK |
                                          SBC_FS26_FS_FCCU12_MASK | SBC_FS26_FS_ERRMON_MASK));
}

/*!
 * @brief       SSR-SbcMon-012: verify that the SBC is not running in debug mode.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void SBC_CheckDebugMode(void)
{
    boolean debugMode = FALSE;

    if (E_OK != SbcFs26_IsDebugMode(&debugMode))
    {
        return;
    }

    if (TRUE == debugMode)
    {
#if (STD_ON == SBC_CFG_EXIT_DEBUG_MODE)
        (void)SbcFs26_ExitDebugMode();
        (void)SbcFs26_IsDebugMode(&debugMode);
#endif
        if (TRUE == debugMode)
        {
            SBC_Shutdown(SBC_EVENT_DEBUG_MODE, 0U);
        }
    }
}

/*!
 * @brief       SSR-SbcMon-001: read and report the reset reason.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void SBC_CheckResetReason(void)
{
    uint16 safeIos1 = 0U;

    if (E_OK != SbcFs26_ReadFsReg(SBC_FS26_FS_SAFE_IOS_1_ADDR, &safeIos1))
    {
        return;
    }
    Sbc_Status.lastSafeIos1 = safeIos1;

    if (0U != (safeIos1 & SBC_FS26_FS_RSTB_EVENT_MASK))
    {
        Sbc_Status.resetCauseRstb = TRUE;
        SBC_RaiseEvent(SBC_EVENT_RESET_CAUSE_RSTB, safeIos1);
        /* Clear the latched reset event. */
        (void)SbcFs26_WriteFsReg(SBC_FS26_FS_SAFE_IOS_1_ADDR, SBC_FS26_FS_RSTB_EVENT_MASK);
    }
}

/*!
 * @brief       SSR-SbcMon-009: shutdown when the SBC fault/reset counter exceeds the limit.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void SBC_CheckResetCounter(void)
{
    uint8 faultCounter = 0U;

    if (E_OK != SbcFs26_GetFaultErrorCounter(&faultCounter))
    {
        return;
    }
    Sbc_Status.faultErrCounter = faultCounter;

    if (faultCounter > (uint8)SBC_CFG_RESET_CNT_THRESHOLD)
    {
        SBC_Shutdown(SBC_EVENT_RESET_COUNT_EXCEEDED, (uint16)faultCounter);
    }
}

/*!
 * @brief       SSR-SbcMon-018: verify the BIST results and run ABIST on demand.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void SBC_CheckAbist(void)
{
    uint16 diag1 = 0U;
#if (STD_ON == SBC_CFG_ABIST_ON_DEMAND)
    boolean passed = FALSE;
#endif

    if (E_OK != SbcFs26_ReadFsReg(SBC_FS26_FS_DIAG_SAFETY1_ADDR, &diag1))
    {
        return;
    }

    /* LBIST and ABIST1 are executed by the SBC during its own startup. */
    if (((uint16)SBC_FS26_FS_LBIST_STATUS_FAIL == (diag1 & SBC_FS26_FS_LBIST_STATUS_MASK)) ||
        ((uint16)SBC_FS26_FS_LBIST_STATUS_RESERVED == (diag1 & SBC_FS26_FS_LBIST_STATUS_MASK)) ||
        (0U == (diag1 & SBC_FS26_FS_ABIST1_PASS_MASK)))
    {
        SBC_Shutdown(SBC_EVENT_ABIST_FAILURE, diag1);
    }

#if (STD_ON == SBC_CFG_ABIST_ON_DEMAND)
    if (E_OK == SbcFs26_RunAbist(&passed))
    {
        if (FALSE == passed)
        {
            SBC_Shutdown(SBC_EVENT_ABIST_FAILURE, diag1);
        }
    }
    /* E_NOT_OK: the test could not run in the INIT_FS window, this is not a BIST failure. */
#endif
}

/*!
 * @brief       SSR-SbcMon-008: RSTB path self-check.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
#if (STD_ON == SBC_CFG_RSTB_PATH_CHECK)
static void SBC_CheckRstbPath(void)
{
    boolean passed = FALSE;

    if (E_OK == SbcFs26_CheckRstbPath(&passed))
    {
        if (FALSE == passed)
        {
            SBC_RaiseEvent(SBC_EVENT_RSTB_PATH_FAILURE, Sbc_Status.lastSafeIos1);
            /* The requirement asks for a functional reset when the safety path is broken. */
            SBC_PerformReset();
        }
    }
}
#endif /* (STD_ON == SBC_CFG_RSTB_PATH_CHECK) */

/*!
 * @brief       SSR-SbcMon-010: FS0B path self-check.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
#if (STD_ON == SBC_CFG_FS0B_PATH_CHECK)
static void SBC_CheckFs0bPath(void)
{
    boolean passed = FALSE;

    if (E_OK == SbcFs26_CheckFs0bPath(&passed))
    {
        if (FALSE == passed)
        {
            SBC_RaiseEvent(SBC_EVENT_FS0B_PATH_FAILURE, Sbc_Status.lastSafeIos1);
            SBC_PerformReset();
        }
        else
        {
            /* FS0B was asserted by the check, release it again. */
            (void)SbcFs26_ReleaseFs0b();
        }
    }
}
#endif /* (STD_ON == SBC_CFG_FS0B_PATH_CHECK) */

/*==================================================================================================
*                                        GLOBAL FUNCTIONS
==================================================================================================*/
void SBC_Init(void)
{
#if (STD_ON == SBC_CFG_ENABLE)
    uint16 fsState = 0U;

    Sbc_Status.state = SBC_STATE_INIT;
    Sbc_Status.initComplete = FALSE;
    Sbc_Status.resetCauseRstb = FALSE;

    /* Transport first: the SBC is the SPI master's only device. */
    if (E_OK != SBC_Spi_Init())
    {
        Sbc_Status.state = SBC_STATE_SAFE_STATE;
        SBC_RaiseEvent(SBC_EVENT_COMMUNICATION, 0x0001U);
        return;
    }

    if (E_OK != SbcFs26_Init())
    {
        Sbc_Status.state = SBC_STATE_SAFE_STATE;
        SBC_RaiseEvent(SBC_EVENT_COMMUNICATION, 0x0002U);
        return;
    }

    /* SSR-SbcMon-012: the SBC must not run in debug mode. */
    SBC_CheckDebugMode();

    /* SSR-SbcMon-001: report a reset caused by RSTB (also validates the RSTB path check). */
    SBC_CheckResetReason();

    /* SSR-SbcMon-009: too many resets/faults -> shutdown. */
    SBC_CheckResetCounter();

    /* Report a voltage monitor flag latched before the reset (reason of a previous shutdown). */
    {
        uint16 ovuvStatus = 0U;
        if ((E_OK == SbcFs26_ReadFsReg(SBC_FS26_FS_OVUV_REG_STATUS_ADDR, &ovuvStatus)) &&
            (0U != ovuvStatus))
        {
            Sbc_Status.lastOvuvStatus = ovuvStatus;
            SBC_RaiseEvent(SBC_EVENT_POWER_RAIL, ovuvStatus);
        }
    }

    /* SSR-SbcMon-008: RSTB path self-check (disabled by default). */
#if (STD_ON == SBC_CFG_RSTB_PATH_CHECK)
    if (0U == (Sbc_Status.lastSafeIos1 & SBC_FS26_FS_RSTB_EVENT_MASK))
    {
        SBC_CheckRstbPath();
    }
#endif

    /* SSR-SbcMon-010: FS0B path self-check (disabled by default). */
#if (STD_ON == SBC_CFG_FS0B_PATH_CHECK)
    SBC_CheckFs0bPath();
#endif

    /* SSR-SbcMon-005/006/007: FCCU bi-stable protocol, polarity and EOUT signaling. */
#if (STD_ON == SBC_CFG_FCCU_ENABLE)
    if (E_OK != SBC_Fccu_Init())
    {
        SBC_RaiseEvent(SBC_EVENT_FCCU_CONFIG, 0x0001U);
    }
#endif

    /* Configure the FS26 only while it is in INIT_FS (SSR-SbcMon-004/011/013/015). */
    if (E_OK != SbcFs26_GetState(&fsState))
    {
        Sbc_Status.state = SBC_STATE_SAFE_STATE;
        SBC_RaiseEvent(SBC_EVENT_COMMUNICATION, 0x0003U);
        return;
    }

    if ((uint16)SBC_FS26_FS_FS_STATES_INIT_FS == fsState)
    {
        if (E_OK != SbcFs26_ConfigureInitFs())
        {
            Sbc_Status.state = SBC_STATE_SAFE_STATE;
            SBC_RaiseEvent(SBC_EVENT_COMMUNICATION, 0x0004U);
            return;
        }
    }
    else
    {
        /* The INIT_FS window is closed, the FS26 keeps its previous configuration. */
        SBC_RaiseEvent(SBC_EVENT_COMMUNICATION, fsState);
    }

    /* SSR-SbcMon-018: BIST checks (ABIST on demand runs during INIT_FS). */
    SBC_CheckAbist();

#if (STD_ON == SBC_CFG_CLEAR_FAULTS_AT_INIT)
    (void)SbcFs26_ClearDiagFlags();
#endif

    /* SSR-SbcMon-004/013: first good refresh closes INIT_FS, then release FS0B. */
    if (E_OK != SbcFs26_EnterNormal(500U))
    {
        Sbc_Status.state = SBC_STATE_SAFE_STATE;
        SBC_RaiseEvent(SBC_EVENT_COMMUNICATION, 0x0005U);
        return;
    }

    /* SSR-SbcMon-007: re-apply the FCCU configuration after the RSTB release. */
#if (STD_ON == SBC_CFG_FCCU_ENABLE)
    if (E_OK != SBC_Fccu_CheckConfig())
    {
        if (E_OK != SBC_Fccu_Init())
        {
            SBC_RaiseEvent(SBC_EVENT_FCCU_CONFIG, 0x0002U);
        }
    }
#endif

    (void)SBC_UpdateSnapshot();

    Sbc_TickMs = 0U;
    Sbc_LastDiagEventMs = 0xFFFFFFFFU;
    Sbc_CrcErrorCycles = 0U;
    Sbc_TemperatureOvtCycles = 0U;
    Sbc_WatchdogErrorCycles = 0U;
    Sbc_Fs0bAssertedReported = FALSE;

    Sbc_Status.state = SBC_STATE_RUN;
    Sbc_Status.initComplete = TRUE;
#else
    Sbc_Status.state = SBC_STATE_UNINIT;
#endif /* (STD_ON == SBC_CFG_ENABLE) */
}

void SBC_MainFunction(void)
{
    if (SBC_STATE_RUN != Sbc_Status.state)
    {
        return;
    }

    Sbc_TickMs += (uint32)SBC_CFG_TASK_PERIOD_MS;

    /* SSR-SbcMon-014: voltage rails every 10 ms (FTTI 100 ms). */
    if (0U == (Sbc_TickMs % (uint32)SBC_CFG_OVUV_PERIOD_MS))
    {
        SBC_MonitorPowerRails();
    }

    /* SSR-SbcMon-003/015/016/019: watchdog refresh and post-refresh diagnostics. */
    if (0U == (Sbc_TickMs % (uint32)SBC_CFG_WD_REFRESH_MS))
    {
        SBC_ServiceWatchdog();
    }

    /* SSR-SbcMon-020: die temperature every 100 ms. */
    if (0U == (Sbc_TickMs % (uint32)SBC_CFG_TEMP_PERIOD_MS))
    {
        SBC_MonitorTemperature();
    }

    /* SSR-SbcMon-002: FS0B output every 500 ms. */
    if (0U == (Sbc_TickMs % (uint32)SBC_CFG_FS0B_PERIOD_MS))
    {
        SBC_MonitorFs0b();
    }
}

void SBC_Shutdown(SBC_EventType reason, uint16 detail)
{
    Sbc_Status.state = SBC_STATE_SAFE_STATE;

    SBC_RaiseEvent(reason, detail);

    /* Request the FS26 safe state: FS0B asserted. */
    (void)SbcFs26_WriteFsReg(SBC_FS26_FS_SAFE_IOS_1_ADDR, SBC_FS26_FS_FS0B_REQ_ASSERT);

    if (FALSE == Sbc_Status.initComplete)
    {
        /* During startup the watchdog may not be able to reset the MCU yet. */
        SBC_PerformReset();
    }

    /* Stop refreshing the watchdog: the FS26 will assert RSTB/FS0B by itself. */
    portDISABLE_INTERRUPTS();
    for (;;)
    {
        /* Stay in the safe state. */
    }
}

Std_ReturnType SBC_GetStatus(SBC_StatusType *pStatus)
{
    if (NULL_PTR == pStatus)
    {
        return E_NOT_OK;
    }

    *pStatus = Sbc_Status;
    return E_OK;
}

Std_ReturnType SBC_ReadRegister(boolean isFailSafe, uint8 addr, uint16 *pData)
{
    if (TRUE == isFailSafe)
    {
        return SbcFs26_ReadFsReg(addr, pData);
    }
    return SbcFs26_ReadMainReg(addr, pData);
}

Std_ReturnType SBC_WriteRegister(boolean isFailSafe, uint8 addr, uint16 data)
{
    if (TRUE == isFailSafe)
    {
        return SbcFs26_WriteFsReg(addr, data);
    }
    return SbcFs26_WriteMainReg(addr, data);
}

/* Weak default implementation: override it to transmit the SBC messages on CAN. */
#if defined(__GNUC__)
__attribute__((weak))
#endif
void SBC_ReportEvent(SBC_EventType event, uint16 detail)
{
#if (STD_ON == SBC_CFG_USE_CLI_LOG)
    (void)CLI_Printf("[SBC] event: %s (0x%04X)\r\n",
                     SBC_GetEventName(event), (unsigned int)detail);
#else
    (void)event;
    (void)detail;
#endif
}

#ifdef __cplusplus
}
#endif

/** @} */
