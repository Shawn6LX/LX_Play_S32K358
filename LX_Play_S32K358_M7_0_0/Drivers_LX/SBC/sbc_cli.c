/*==================================================================================================
*   Project              : LX_Play_S32K358
*   Platform             : Cortex-M7
*   Board                : FRDM-A-S32K358
==================================================================================================*/
/**
 * @file sbc_cli.c
 * @brief FS26 debug console using RTD CDD_Sbc_fs26.
 */
#include "sbc_cli.h"
#include <stdlib.h>
#include <errno.h>

#if (STD_ON == SBC_CLI_ENABLE)

#ifdef __cplusplus
extern "C" {
#endif

#define SBC_CLI_REG_MAX (0x3FU)

static Sbc_InfoType xInfo;
static Sbc_ResultType xResult;
static const char * const apcInitStage[] =
{
    "IDLE", "DRIVER", "CHECK_RESET", "ENTER_INIT_FS",
    "DEVICE", "CHECK_FCCU", "CHECK_NORMAL", "DONE"
};

static const char *Sbc_Cli_ResultName(Std_ReturnType eResult)
{
    return (E_OK == eResult) ? "OK" : "FAIL";
}

static const char *Sbc_Cli_SigStateName(Sbc_SignalType eSigAttr)
{
    switch (eSigAttr)
    {
        case SBC_SIG_UNKNOWN:           return "Unknown";
        case SBC_SIG_ASSERTED:          return "Asserted";
        case SBC_SIG_NOT_ASSERTED:      return "Released";
        default:                        return "Invalid";
    }
}

/*!
 * @brief       Convert the FS_STATES register value into a display name.
 *
 * @param[in]   u16FsStates: Value read from FS_STATES.
 * @param[out]  void
 *
 * @return      Read-only state name.
 */
static const char *Sbc_Cli_StateName(uint16 u16FsStates)
{
    switch (u16FsStates & SBC_FS26_FS_FS_STATES_MASK)
    {
        case SBC_FS26_FS_FS_STATES_DEBUG_ENTRY:  return "DEBUG_ENTRY";
        case SBC_FS26_FS_FS_STATES_MONITORING:   return "MONITORING";
        case SBC_FS26_FS_FS_STATES_RSTB_RELEASE: return "RSTB_RELEASE";
        case SBC_FS26_FS_FS_STATES_INIT_FS:      return "INIT_FS";
        case SBC_FS26_FS_FS_STATES_FS0B_ASSERT:  return "FS0B_ASSERT";
        case SBC_FS26_FS_FS_STATES_NORMAL_FS:    return "NORMAL_FS";
        default:                    return "INVALID";
    }
}

static void Sbc_Cli_Help(void)
{
    (void)CLI_Printf("  sbc info          - initialization, state and device config\r\n");
    (void)CLI_Printf("  sbc status        - current state, fault counter and diagnostics\r\n");
    (void)CLI_Printf("  sbc scheck        - startup safety self-check results\r\n");
    (void)CLI_Printf("  sbc flags         - fail-safe, SPI, voltage and temperature flags\r\n");
    (void)CLI_Printf("  sbc fault         - fault error counter and limit\r\n");
    (void)CLI_Printf("  sbc wdg [off|slow|fast] - refresh/fault info, or switch WDG mode\r\n");
    (void)CLI_Printf("  sbc reset [clear] - boot reset attribution and live RSTB flags\r\n");
    (void)CLI_Printf("  sbc rd <m|fs> <addr> - register read\r\n");
#if (STD_ON == SBC_CLI_ALLOW_WRITE)
    (void)CLI_Printf("  sbc wr <m|fs> <addr> <val> - register write\r\n");
#endif
    (void)CLI_Printf("  sbc release       - release FS0B\r\n");
    (void)CLI_Printf("  sbc mode <standby|lpoff> force - enter low power\r\n");
#if (STD_ON == SBC_FS26_AMUX_CHANNEL_API)
    (void)CLI_Printf("  sbc amux <off|vcore|ldo1|ldo2|die|vsup> - analog mux\r\n");
#endif
#if (STD_ON == SBC_FS26_LDT_FUNCTION_API)
    (void)CLI_Printf("  sbc ldt [seconds] - long duration timer\r\n");
#endif
#if (STD_ON == SBC_FS26_WAKEUP_API)
    (void)CLI_Printf("  sbc wu [clear]    - wake-up flags\r\n");
#endif
#if (STD_ON == SBC_FS26_VERSION_INFO_API)
    (void)CLI_Printf("  sbc ver           - driver version\r\n");
#endif
    (void)CLI_Printf("  sbc help          - list commands\r\n");
}

static boolean Sbc_Cli_ParseU32(const char *pcStr, uint32 *pValue)
{
    char *pcEnd;
    unsigned long ulValue;
    int iBase = 10;

    if ((pcStr[0] < '0') || (pcStr[0] > '9'))
    {
        return FALSE;
    }

    if (('0' == pcStr[0]) && (('x' == pcStr[1]) || ('X' == pcStr[1])))
    {
        iBase = 16;
    }

    errno = 0;
    ulValue = strtoul(pcStr, &pcEnd, iBase);
    if ((ERANGE == errno) || (pcEnd == pcStr) || ('\0' != *pcEnd) || (ulValue > 0xFFFFFFFFUL))
    {
        return FALSE;
    }

    *pValue = (uint32)ulValue;
    return TRUE;
}

/* Display a register directly through the CDD. */
static void Sbc_Cli_PrintRegister(boolean bIsFailSafe, uint8 u8Addr, const char *pcName)
{
    Sbc_fs26_RxFrameType xRx = {0};

    if (E_OK == Sbc_fs26_ReadRegister(bIsFailSafe, u8Addr, &xRx))
    {
        (void)CLI_Printf("%-14s: 0x%04X\r\n", pcName, xRx.u16ReadData);
    }
    else
    {
        (void)CLI_Printf("%-14s: read failed\r\n", pcName);
    }
}

/*!
 * @brief       Show the saved initialization result and current FS26 state.
 * @details     The state and fault counter are read from the device when the
 *              command runs, independently of the startup snapshot.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_ShowSummary(void)
{
    Sbc_fs26_RxFrameType xRx = {0};
    uint8 u8FaultCounter;
    const char *pcStage = "UNKNOWN";

    if (xInfo.eInitStage < (sizeof(apcInitStage) / sizeof(apcInitStage[0])))
    {
        pcStage = apcInitStage[xInfo.eInitStage];
    }
    (void)CLI_Printf("Init result : %s (%s)\r\n", Sbc_Cli_ResultName(xResult.eSbcInit), pcStage);

    if (E_OK == Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_STATES_ADDR, &xRx))
    {
        (void)CLI_Printf("State       : %s (0x%04X)\r\n",
                         Sbc_Cli_StateName(xRx.u16ReadData),
                         xRx.u16ReadData);
        (void)CLI_Printf("Debug mode  : %s\r\n",
                         (0U != (xRx.u16ReadData & SBC_FS26_FS_DBG_MODE_MASK)) ? "yes" : "no");
    }
    else
    {
        (void)CLI_Printf("State       : read failed\r\n");
    }

    if (E_OK == Sbc_fs26_GetFaultErrorCounterValue(&u8FaultCounter))
    {
        (void)CLI_Printf("Fault count : %u\r\n", u8FaultCounter);
    }
    else
    {
        (void)CLI_Printf("Fault count : read failed\r\n");
    }
}

/*!
 * @brief       Show the device identity and the INIT configuration registers.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_ShowInfo(void)
{
    Sbc_fs26_RxFrameType xRx = {0};

    Sbc_Cli_ShowSummary();

    if (E_OK == Sbc_fs26_ReadRegister(FALSE, SBC_FS26_M_DEVICEID_ADDR, &xRx))
    {
        (void)CLI_Printf("DEV_ID      : 0x%02X\r\n", (xRx.u16ReadData & SBC_FS26_M_DEV_ID_MASK));
        (void)CLI_Printf("FAM_ID      : 0x%X\r\n",
                         ((xRx.u16ReadData & SBC_FS26_M_FAM_ID_MASK) >> SBC_FS26_M_FAM_ID_SHIFT));
    }
    else
    {
        (void)CLI_Printf("DEVICEID    : read failed\r\n");
    }

    Sbc_Cli_PrintRegister(FALSE, SBC_FS26_M_PROGID_ADDR, "M_PROGID");
    Sbc_Cli_PrintRegister(TRUE, SBC_FS26_FS_I_SAFE_INPUTS_ADDR, "FS_SAFE_INPUTS");
    Sbc_Cli_PrintRegister(TRUE, SBC_FS26_FS_I_FSSM_ADDR, "FS_I_FSSM");
    Sbc_Cli_PrintRegister(TRUE, SBC_FS26_FS_WDW_DURATION_ADDR, "FS_WDW_DURATION");
}

/*!
 * @brief       Show the live fail-safe, SPI, voltage and temperature flags.
 * @details     Reads the diagnostic and status registers directly from the device.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_ShowFlags(void)
{
    Sbc_fs26_RxFrameType xRx = {0};
    uint16 u16Data;

    if (E_OK == Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_GRL_FLAGS_ADDR, &xRx))
    {
        u16Data = xRx.u16ReadData;
        (void)CLI_Printf("FS_GRL_FLAGS  : 0x%04X\r\n", u16Data);
        (void)CLI_Printf("  BIST=%u OVUV=%u IO=%u WD=%u COM=%u\r\n",
                         (0U != (u16Data & SBC_FS26_FS_FS_BIST_G_MASK)),
                         (0U != (u16Data & SBC_FS26_FS_FS_REG_OVUV_G_MASK)),
                         (0U != (u16Data & SBC_FS26_FS_FS_IO_G_MASK)),
                         (0U != (u16Data & SBC_FS26_FS_FS_WD_G_MASK)),
                         (0U != (u16Data & SBC_FS26_FS_FS_COM_G_MASK)));
    }
    else
    {
        (void)CLI_Printf("FS_GRL_FLAGS  : read failed\r\n");
    }

    if (E_OK == Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &xRx))
    {
        u16Data = xRx.u16ReadData;
        (void)CLI_Printf("FS_SAFE_IOS_1 : 0x%04X (RSTB=%u FS0B=%u FS1B=%u)\r\n",
                         u16Data,
                         (0U != (u16Data & SBC_FS26_FS_RSTB_SNS_MASK)),
                         (0U != (u16Data & SBC_FS26_FS_FS0B_SNS_MASK)),
                         (0U != (u16Data & SBC_FS26_FS_FS1B_SNS_MASK)));
    }
    else
    {
        (void)CLI_Printf("FS_SAFE_IOS_1 : read failed\r\n");
    }

    if (E_OK == Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, &xRx))
    {
        u16Data = xRx.u16ReadData;
        (void)CLI_Printf("FS_DIAG_SAFETY1: 0x%04X (ABIST1=%u LBIST=%u SPI_CRC=%u)\r\n",
                         u16Data, (0U != (u16Data & SBC_FS26_FS_ABIST1_PASS_MASK)),
                         (u16Data & SBC_FS26_FS_LBIST_STATUS_MASK),
                         (0U != (u16Data & SBC_FS26_FS_SPI_FS_CRC_MASK)));
    }
    else
    {
        (void)CLI_Printf("FS_DIAG_SAFETY1: read failed\r\n");
    }

    if (E_OK == Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY2_ADDR, &xRx))
    {
        u16Data = xRx.u16ReadData;
        (void)CLI_Printf("FS_DIAG_SAFETY2: 0x%04X (FCCU12 fault=%u, FCCU1/2=%u/%u)\r\n",
                         u16Data, (0U != (u16Data & SBC_FS26_FS_FCCU12_MASK)),
                         (0U != (u16Data & SBC_FS26_FS_FCCU1_RT_MASK)),
                         (0U != (u16Data & SBC_FS26_FS_FCCU2_RT_MASK)));
    }
    else
    {
        (void)CLI_Printf("FS_DIAG_SAFETY2: read failed\r\n");
    }

    if (E_OK == Sbc_fs26_ReadRegister(FALSE, SBC_FS26_M_COM_FLG_ADDR, &xRx))
    {
        u16Data = xRx.u16ReadData;
        (void)CLI_Printf("M_COM_FLG     : 0x%04X (req=%u clk=%u crc=%u)\r\n",
                         u16Data, (0U != (u16Data & SBC_FS26_M_MSPI_REQ_I_MASK)),
                         (0U != (u16Data & SBC_FS26_M_MSPI_CLK_I_MASK)),
                         (0U != (u16Data & SBC_FS26_M_MSPI_CRC_I_MASK)));
    }
    else
    {
        (void)CLI_Printf("M_COM_FLG     : read failed\r\n");
    }

    Sbc_Cli_PrintRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, "FS_OVUV_STATUS");
    Sbc_Cli_PrintRegister(FALSE, SBC_FS26_M_STATUS_ADDR, "M_STATUS");
    Sbc_Cli_PrintRegister(FALSE, SBC_FS26_M_TSD_FLG_ADDR, "M_TSD_FLG");
}

/*!
 * @brief       Show the summary, latched shutdown reasons and FS0B snapshot.
 * @details     The FS0B latch and assertion reason are captured by the 500 ms task.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_ShowStatus(void)
{
    Sbc_Cli_ShowSummary();
    (void)CLI_Printf("Shutdown reason: 0x%02X\r\n", (unsigned int)xInfo.u8ShutdownReason);

#if (SBC_DIE_TEMP_ENABLED == STD_ON)

    if (0U != xInfo.u16DieTempMv)
    {
        const unsigned int uTemp = (unsigned int)abs((int)xInfo.s16DieTempDeciC);

        (void)CLI_Printf("SBC Die Temp  : %s%u.%u C (AMUX %u mV)\r\n",
                         (xInfo.s16DieTempDeciC < 0) ? "-" : "", uTemp / 10U, uTemp % 10U,
                         (unsigned int)xInfo.u16DieTempMv);
    }
    else
    {
        (void)CLI_Printf("SBC Die Temp  : N/A\r\n");
    }
#endif

    /* Display the 500 ms monitor snapshot before reading the live flags. */
    (void)CLI_Printf("FS0B State: %s (latched=%u)\r\n", Sbc_Cli_SigStateName(xInfo.eFs0bAttr),
                     xInfo.bFs0bLatched);
    if (TRUE == xInfo.bFs0bLatched)
    {
        (void)CLI_Printf("FS0B Aserted reason : 0x%04X\r\n", xInfo.u16Fs0bReason);
    }

    Sbc_Cli_ShowFlags();
}

/*!
 * @brief       Show the fault error counter value and the configured limit.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_Fault(void)
{
    static const uint8 au8FaultLimits[] = {2U, 6U, 8U, 12U};
    Sbc_fs26_RxFrameType xRx = {0};
    uint8 u8Counter;
    uint8 u8Limit;

    if (E_OK == Sbc_fs26_GetFaultErrorCounterValue(&u8Counter))
    {
        (void)CLI_Printf("FaultCount    : %u\r\n", u8Counter);
    }
    else
    {
        (void)CLI_Printf("FaultCount    : read failed\r\n");
    }

    if (E_OK == Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_I_FSSM_ADDR, &xRx))
    {
        u8Limit = (uint8)((xRx.u16ReadData & SBC_FS26_FS_FLT_ERR_CNT_LIMIT_MASK) >>
                          SBC_FS26_FS_FLT_ERR_CNT_LIMIT_SHIFT);
        (void)CLI_Printf("FSSM          : 0x%04X (limit %u)\r\n",
                         xRx.u16ReadData, au8FaultLimits[u8Limit]);
    }
    else
    {
        (void)CLI_Printf("FSSM          : read failed\r\n");
    }
}

static const char *Sbc_Cli_ResetName(Mcu_ResetType eReason)
{
    switch (eReason)
    {
        case MCU_F_EXR_RESET:           return "external reset pin";
        case MCU_JTAG_RST_RESET:
        case MCU_DEBUG_FUNC_RESET:
        case MCU_DEBUG_DEST_RESET:      return "debug";
        case MCU_SW_FUNC_RESET:
        case MCU_SW_DEST_RESET:         return "software";
        case MCU_POWER_ON_RESET:        return "power-on";
        case MCU_MULTIPLE_RESET_REASON: return "multiple";
        case MCU_NO_RESET_REASON:
        case MCU_RESET_UNDEFINED:       return "unknown";
        default:                        return "other";
    }
}

/*!
 * @brief       Text of the latched FS_DIAG_SAFETY2 FCCU pair status.
 *
 * @param[in]   eFccu: FCCU pair status captured at startup.
 * @param[out]  void
 *
 * @return      Read-only display name.
 */
static const char *Sbc_Cli_FccuName(Sbc_FccuType eFccu)
{
    switch (eFccu)
    {
        case SBC_FCCU_NO_FAULT_10:      return "OK (1/0)";
        case SBC_FCCU_NO_FAULT_00:      return "no fault (0/0)";
        case SBC_FCCU_NO_FAULT_01:      return "no fault (0/1)";
        case SBC_FCCU_NO_FAULT_11:      return "no fault (1/1)";
        case SBC_FCCU_FAULT_FCCU1_LOW:  return "fault FCCU1 low";
        case SBC_FCCU_FAULT_BOTH:       return "fault both";
        case SBC_FCCU_FAULT_LATCHED:    return "fault latched, levels normal";
        case SBC_FCCU_FAULT_FCCU2_HIGH: return "fault FCCU2 high";
        default:                        return "unknown";
    }
}

/*!
 * @brief       Show the startup safety self-check results.
 * @details     Reports the FCCU pair status (SSR-SbcMon-007), the RSTB/FS0B
 *              attribution (SSR-SbcMon-001/002), the FS0B path check
 *              (SSR-SbcMon-010), the latched watchdog safety faults
 *              (SSR-SbcMon-003), the die temperature warning (SSR-SbcMon-020)
 *              and the pending shutdown reasons.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_Scheck(void)
{
    Sbc_Cli_ShowSummary();
    (void)CLI_Printf("FCCU pair    : %s (0x%02X)\r\n", Sbc_Cli_FccuName(xInfo.eFccu),
                     (unsigned int)xInfo.eFccu);
    (void)CLI_Printf("RSTB attr    : %s\r\n", Sbc_Cli_SigStateName(xInfo.eRstbAttr));
    (void)CLI_Printf("FS0B path    : %s\r\n", (TRUE == xInfo.bFs0bPathOk) ? "OK" : "FAIL/NOT DONE");
    (void)CLI_Printf("FS0B state   : %s (latched=%u)\r\n", Sbc_Cli_SigStateName(xInfo.eFs0bAttr),
                     xInfo.bFs0bLatched);
    if (TRUE == xInfo.bFs0bLatched)
    {
        (void)CLI_Printf("FS0B reason  : 0x%04X\r\n", xInfo.u16Fs0bReason);
    }
    (void)CLI_Printf("Safety fault : 0x%04X (wdg_err=%u)\r\n", xInfo.u16SafetyFault, xInfo.bWdgErr);
    (void)CLI_Printf("Temperature  : alarm %u, streak %u/%u\r\n",
                     xInfo.bTsdAlarm, xInfo.u8TsdStreak, SBC_TSD_LIMIT);
    (void)CLI_Printf("Shutdown req : 0x%02X\r\n", (unsigned int)xInfo.u8ShutdownReason);
}


/*!
 * @brief       Check the FCCU pair before a CLI request to release FS0B.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK:       FS0B released.
 *              E_NOT_OK:   Initialization, FCCU check or FS0B release failed.
 */
static Std_ReturnType Sbc_Cli_ReleaseFS0B(void)
{
    uint16 u16SafeInputs = 0U;
    uint16 u16DiagSafety2 = 0U;

    if ((E_OK != xResult.eSbcInit) ||
        (E_OK != Sbc_ReadRegister(SBC_REG_FS, SBC_FS26_FS_I_SAFE_INPUTS_ADDR, &u16SafeInputs)) ||
        (E_OK != Sbc_ReadRegister(SBC_REG_FS, SBC_FS26_FS_DIAG_SAFETY2_ADDR, &u16DiagSafety2)) ||
        (SBC_FCCU_CONFIG_EXPECTED != (u16SafeInputs & SBC_FCCU_CONFIG_MASK)) ||
        (SBC_FCCU_DIAG_NORMAL != (u16DiagSafety2 & SBC_FCCU_DIAG_MASK)))
    {
        return E_NOT_OK;
    }

    return Sbc_fs26_FsxbRelease(SBC_FS26_FS_FS0B);
}

/*!
 * @brief       Show the watchdog refresh, SPI CRC and fault counter monitoring.
 * @details     SSR-SbcMon-003/015/016/019: reports the counters latched by the
 *              cyclic supervision and the live FS_GRL_FLAGS.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_Wdg(const char *pcArgs)
{
    Sbc_fs26_RxFrameType xRx = {0};
    char acMode[CLI_ARG_MAX];
    Std_ReturnType eResult;
    uint16 u16WdwDuration;
    const char *pcWdgState = "UNKNOWN (read failed)";

    /* Optional mode switch: 'sbc wdg off|slow|fast'.
     * OFF re-enters INIT_FS. RTD handles the configured FS0B release. */
    if (TRUE == Cli_ArgGet(pcArgs, 1U, acMode, CLI_ARG_MAX))
    {
        if (TRUE == Cli_IsPrefix("off", acMode))
        {
            eResult = Wdg_43_fs26_SetMode(WDGIF_OFF_MODE);
        }
        else if (TRUE == Cli_IsPrefix("slow", acMode))
        {
            eResult = Wdg_43_fs26_SetMode(WDGIF_SLOW_MODE);
        }
        else if (TRUE == Cli_IsPrefix("fast", acMode))
        {
            eResult = Wdg_43_fs26_SetMode(WDGIF_FAST_MODE);
        }
        else
        {
            (void)CLI_Printf("Usage: sbc wdg [off|slow|fast]\r\n");
            return;
        }
        (void)CLI_Printf("SetMode       : %s\r\n", Sbc_Cli_ResultName(eResult));
    }

    if (E_OK == Sbc_ReadRegister(SBC_REG_FS, SBC_FS26_FS_WDW_DURATION_ADDR, &u16WdwDuration))
    {
        pcWdgState = ((u16WdwDuration & SBC_FS26_FS_WDW_PERIOD_MASK) ==
                      SBC_FS26_FS_WDW_PERIOD_INFINITE) ? "OFF" : "ON";
    }
    (void)CLI_Printf("WDG         : %s\r\n", pcWdgState);

    (void)CLI_Printf("WDG refresh  : flag %s, ErrCnt %u\r\n",
                     (TRUE == xInfo.bWdgErr) ? "fail" : "ok", xInfo.u8WdgErrCnt);
    (void)CLI_Printf("SPI CRC      : %u consecutive, threshold hit %u\r\n",
                     xInfo.u8CrcErrCnt, xInfo.bCrcErrThresh);
    (void)CLI_Printf("Fault counter: %u\r\n", xInfo.u8FaultCounter);

    if (E_OK == Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_GRL_FLAGS_ADDR, &xRx))
    {
        (void)CLI_Printf("FS_GRL_FLAGS : 0x%04X (WD=%u)\r\n", xRx.u16ReadData,
                         (0U != (xRx.u16ReadData & SBC_FS26_FS_FS_WD_G_MASK)));
    }
}

/*!
 * @brief       Clear the latched RSTB event / EXT_RSTB / RSTB_DIAG flags.
 * @details     Writes the mask with W1C semantics and verifies by readback.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_ResetClear(void)
{
    Sbc_fs26_RxFrameType xRx = {0};
    const uint16 u16Mask = SBC_FS26_FS_RSTB_EVENT_MASK | SBC_FS26_FS_EXT_RSTB_MASK |
                           SBC_FS26_FS_RSTB_DIAG_MASK;
    Std_ReturnType eResult;

    eResult = Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, u16Mask);
    if (E_OK == eResult)
    {
        eResult = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &xRx);
        if ((E_OK == eResult) && (0U != (xRx.u16ReadData & u16Mask)))
        {
            eResult = E_NOT_OK;
        }
    }
    (void)CLI_Printf("ClearReset    : %s\r\n", Sbc_Cli_ResultName(eResult));
}

/*!
 * @brief       Display the saved reset evidence and the current RSTB flags.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_ResetRead(void)
{
    Sbc_fs26_RxFrameType xRx = {0};

    (void)CLI_Printf("MCU boot reset: %s\r\n", Sbc_Cli_ResetName(xInfo.eMcuRstReason));

    /* Show the captured register only if the startup read succeeded. */
    if (E_OK == xResult.eRegRead)
    {
        (void)CLI_Printf("Boot IOS1     : 0x%04X (RSTB_EVENT=%u EXT_RSTB=%u RSTB_DIAG=%u)\r\n",
                         xInfo.u16BootSafeIos1,
                         (0U != (xInfo.u16BootSafeIos1 & SBC_FS26_FS_RSTB_EVENT_MASK)),
                         (0U != (xInfo.u16BootSafeIos1 & SBC_FS26_FS_EXT_RSTB_MASK)),
                         (0U != (xInfo.u16BootSafeIos1 & SBC_FS26_FS_RSTB_DIAG_MASK)));
    }
    else
    {
        (void)CLI_Printf("Boot IOS1     : read failed\r\n");
    }
    (void)CLI_Printf("RSTB State    : %s\r\n", Sbc_Cli_SigStateName(xInfo.eRstbAttr));
    (void)CLI_Printf("Boot flag clear: %s\r\n", Sbc_Cli_ResultName(xResult.eRstbClear));

    /* Show FS_SAFE_IOS_1 in current runtime. */
    if (E_OK == Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &xRx))
    {
        (void)CLI_Printf("Live IOS1     : 0x%04X (RSTB_EVENT=%u EXT_RSTB=%u RSTB_DIAG=%u)\r\n",
                         xRx.u16ReadData,
                         (0U != (xRx.u16ReadData & SBC_FS26_FS_RSTB_EVENT_MASK)),
                         (0U != (xRx.u16ReadData & SBC_FS26_FS_EXT_RSTB_MASK)),
                         (0U != (xRx.u16ReadData & SBC_FS26_FS_RSTB_DIAG_MASK)));
    }
    else
    {
        (void)CLI_Printf("Live IOS1     : read failed\r\n");
    }
}

/*!
 * @brief       Show the reset attribution, or clear the RSTB flags on "clear".
 *
 * @param[in]   pcArgs: Command arguments.
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_Reset(const char *pcArgs)
{
    char acArg[CLI_ARG_MAX];

    if (TRUE == Cli_ArgGet(pcArgs, 1U, acArg, CLI_ARG_MAX))
    {
        if (TRUE == Cli_IsEqual("clear", acArg))
        {
            Sbc_Cli_ResetClear();
        }
        else
        {
            (void)CLI_Printf("Usage: sbc reset [clear]\r\n");
        }
    }
    else
    {
        Sbc_Cli_ResetRead();
    }
}

/*!
 * @brief       Read or write one SBC register through the CDD.
 *
 * @param[in]   pcArgs: Command arguments (map, address [, value]).
 * @param[in]   bWrite: TRUE for a register write, FALSE for a read.
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_Register(const char *pcArgs, boolean bWrite)
{
    char acMap[CLI_ARG_MAX];
    char acAddr[CLI_ARG_MAX];
#if (STD_ON == SBC_CLI_ALLOW_WRITE)
    char acVal[CLI_ARG_MAX];
    uint32 u32Val;
#endif
    boolean bIsFailSafe;
    uint32 u32Addr;
    Sbc_fs26_RxFrameType xRx = {0};

    if ((FALSE == Cli_ArgGet(pcArgs, 1U, acMap, CLI_ARG_MAX)) ||
        (FALSE == Cli_ArgGet(pcArgs, 2U, acAddr, CLI_ARG_MAX)) ||
        (FALSE == Sbc_Cli_ParseU32(acAddr, &u32Addr)))
    {
        (void)CLI_Printf("Usage: sbc rd <m|fs> <addr> / sbc wr <m|fs> <addr> <val>\r\n");
        return;
    }

    if (TRUE == Cli_IsPrefix("main", acMap))
    {
        bIsFailSafe = FALSE;
    }
    else if ((TRUE == Cli_IsPrefix("failsafe", acMap)) || (TRUE == Cli_IsEqual("fs", acMap)))
    {
        bIsFailSafe = TRUE;

        /* Also accept the 0x40..0x7F addresses used in AN14492. */
        if ((u32Addr >= 0x40U) && (u32Addr <= 0x7FU))
        {
            u32Addr &= SBC_CLI_REG_MAX;
        }
    }
    else
    {
        (void)CLI_Printf("Register map must be m or fs\r\n");
        return;
    }

    if (u32Addr > SBC_CLI_REG_MAX)
    {
        (void)CLI_Printf("Invalid register address\r\n");
        return;
    }

    if (TRUE == bWrite)
    {
#if (STD_ON == SBC_CLI_ALLOW_WRITE)
        if ((FALSE == Cli_ArgGet(pcArgs, 3U, acVal, CLI_ARG_MAX)) ||
            (FALSE == Sbc_Cli_ParseU32(acVal, &u32Val)) || (u32Val > 0xFFFFU))
        {
            (void)CLI_Printf("Usage: sbc wr <m|fs> <addr> <val>\r\n");
            return;
        }

        (void)CLI_Printf("%s[0x%02X] <- 0x%04X: %s\r\n",
                         (TRUE == bIsFailSafe) ? "FS" : "M", u32Addr, u32Val,
                         Sbc_Cli_ResultName(Sbc_fs26_WriteRegister(bIsFailSafe, (uint8)u32Addr,
                                                                  (uint16)u32Val)));
#endif
        return;
    }

    if (E_OK == Sbc_fs26_ReadRegister(bIsFailSafe, (uint8)u32Addr, &xRx))
    {
        (void)CLI_Printf("%s[0x%02X] = 0x%04X\r\n", (TRUE == bIsFailSafe) ? "FS" : "M",
                         u32Addr, xRx.u16ReadData);
    }
    else
    {
        (void)CLI_Printf("SBC read failed\r\n");
    }
}

static void Sbc_Cli_Mode(const char *pcArgs)
{
    char acMode[CLI_ARG_MAX];
    char acForce[CLI_ARG_MAX];
    Sbc_fs26_OpModeType eMode;

    if ((FALSE == Cli_ArgGet(pcArgs, 1U, acMode, CLI_ARG_MAX)) ||
        (FALSE == Cli_ArgGet(pcArgs, 2U, acForce, CLI_ARG_MAX)) ||
        (FALSE == Cli_IsEqual("force", acForce)))
    {
        (void)CLI_Printf("Usage: sbc mode <standby|lpoff> force\r\n");
        return;
    }

    if (TRUE == Cli_IsPrefix("standby", acMode))
    {
        eMode = SBC_FS26_OPMODE_STANDBY;
    }
    else if (TRUE == Cli_IsPrefix("lpoff", acMode))
    {
        eMode = SBC_FS26_OPMODE_LPOFF;
    }
    else
    {
        (void)CLI_Printf("Usage: sbc mode <standby|lpoff> force\r\n");
        return;
    }

    (void)CLI_Printf("SetMode       : %s\r\n", Sbc_Cli_ResultName(Sbc_fs26_SetOperatingMode(eMode)));
}

#if (STD_ON == SBC_FS26_AMUX_CHANNEL_API)
static void Sbc_Cli_Amux(const char *pcArgs)
{
    char acChannel[CLI_ARG_MAX];
    Sbc_fs26_AmuxChanType eChannel;

    if (FALSE == Cli_ArgGet(pcArgs, 1U, acChannel, CLI_ARG_MAX))
    {
        (void)CLI_Printf("Usage: sbc amux <off|vcore|ldo1|ldo2|die|vsup>\r\n");
        return;
    }

    if (TRUE == Cli_IsPrefix("off", acChannel))
    {
        eChannel = SBC_FS26_AMUXCHAN_DISABLED;
    }
    else if (TRUE == Cli_IsPrefix("vcore", acChannel))
    {
        eChannel = SBC_FS26_AMUXCHAN_VCORE;
    }
    else if (TRUE == Cli_IsPrefix("ldo1", acChannel))
    {
        eChannel = SBC_FS26_AMUXCHAN_LDO1;
    }
    else if (TRUE == Cli_IsPrefix("ldo2", acChannel))
    {
        eChannel = SBC_FS26_AMUXCHAN_LDO2;
    }
    else if (TRUE == Cli_IsPrefix("die", acChannel))
    {
        eChannel = SBC_FS26_AMUXCHAN_DIE_TEMP;
    }
    else if (TRUE == Cli_IsPrefix("vsup", acChannel))
    {
        eChannel = SBC_FS26_AMUXCHAN_VSUP;
    }
    else
    {
        (void)CLI_Printf("Usage: sbc amux <off|vcore|ldo1|ldo2|die|vsup>\r\n");
        return;
    }

#if (SBC_DIE_TEMP_ENABLED == STD_ON)
    (void)CLI_Printf("SetAmux       : %s\r\n", Sbc_Cli_ResultName(Sbc_SetAmuxChannel(eChannel)));
#else
    (void)CLI_Printf("SetAmux has been disabled!\r\n");
#endif
}
#endif

#if (STD_ON == SBC_FS26_LDT_FUNCTION_API)
static void Sbc_Cli_Ldt(const char *pcArgs)
{
    char acValue[CLI_ARG_MAX];
    uint32 u32Seconds;

    if (FALSE == Cli_ArgGet(pcArgs, 1U, acValue, CLI_ARG_MAX))
    {
        if (E_OK == Sbc_fs26_GetLDTValue(&u32Seconds))
        {
            (void)CLI_Printf("LDT value     : %lu s\r\n", (unsigned long)u32Seconds);
        }
        else
        {
            (void)CLI_Printf("LDT value     : read failed\r\n");
        }
        return;
    }

    if ((FALSE == Sbc_Cli_ParseU32(acValue, &u32Seconds)) || (0U == u32Seconds) ||
        (u32Seconds > 0xFFFFU))
    {
        (void)CLI_Printf("Usage: sbc ldt [seconds (1..65535)]\r\n");
        return;
    }

    (void)CLI_Printf("SetLDT        : %s\r\n",
                     Sbc_Cli_ResultName(Sbc_fs26_SetLDT(SBC_FS26_LDTFUNC_FUNC1, SBC_FS26_LDTMODE_LONG,
                                                       (uint16)u32Seconds, u32Seconds, SBC_FS26_LDTLP_STANDBY)));
}
#endif

#if (STD_ON == SBC_FS26_WAKEUP_API)
static void Sbc_Cli_Wakeup(const char *pcArgs)
{
    char acArg[CLI_ARG_MAX];
    Sbc_fs26_WuReasonType xReason = {0};
    boolean bClear = FALSE;

    if (TRUE == Cli_ArgGet(pcArgs, 1U, acArg, CLI_ARG_MAX))
    {
        if (FALSE == Cli_IsEqual("clear", acArg))
        {
            (void)CLI_Printf("Usage: sbc wu [clear]\r\n");
            return;
        }
        bClear = TRUE;
    }

    if (E_OK == Sbc_fs26_GetWakeup(bClear, &xReason))
    {
        (void)CLI_Printf("Wake-up       : wk1=%u wk2=%u gpio1=%u gpio2=%u ldt=%u\r\n",
                         xReason.bWk1Flag, xReason.bWk2Flag,
                         xReason.bGpio1Flag, xReason.bGpio2Flag,
                         xReason.bLdtFlag);
        (void)CLI_Printf("Event         : 0x%02X%s\r\n", xReason.u8WuEvent,
                         (TRUE == bClear) ? " (cleared)" : "");
    }
    else
    {
        (void)CLI_Printf("Wake-up       : read failed\r\n");
    }
}
#endif

#if (STD_ON == SBC_FS26_VERSION_INFO_API)
static void Sbc_Cli_Version(void)
{
    Std_VersionInfoType xVersion = {0};

    Sbc_fs26_GetVersionInfo(&xVersion);
    (void)CLI_Printf("Driver        : %u.%u.%u (vendor %u)\r\n",
                     xVersion.sw_major_version, xVersion.sw_minor_version,
                     xVersion.sw_patch_version, xVersion.vendorID);
}
#endif

void Sbc_Cli_Cmd(const char *argStr)
{
    char acSub[CLI_ARG_MAX];

    (void)Sbc_GetInfo(&xInfo);
    (void)Sbc_GetResult(&xResult);

    if (SBC_INIT_IDLE == xInfo.eInitStage)
    {
        (void)CLI_Printf("SBC driver not ready (stage %u).\r\n", (unsigned int)xInfo.eInitStage);
        return;
    }

    if ((FALSE == Cli_ArgGet(argStr, 0U, acSub, CLI_ARG_MAX)) ||
        (TRUE == Cli_IsPrefix("info", acSub)))
    {
        Sbc_Cli_ShowInfo();
    }
    else if (TRUE == Cli_IsPrefix("status", acSub))
    {
        Sbc_Cli_ShowStatus();
    }
    else if (TRUE == Cli_IsPrefix("scheck", acSub))
    {
        Sbc_Cli_Scheck();
    }
    else if (TRUE == Cli_IsPrefix("flags", acSub))
    {
        Sbc_Cli_ShowFlags();
    }
    else if (TRUE == Cli_IsPrefix("fault", acSub))
    {
        Sbc_Cli_Fault();
    }
    else if (TRUE == Cli_IsPrefix("wdg", acSub))
    {
        Sbc_Cli_Wdg(argStr);
    }
    else if (TRUE == Cli_IsPrefix("reset", acSub))
    {
        Sbc_Cli_Reset(argStr);
    }
    else if (TRUE == Cli_IsPrefix("release", acSub))
    {
        (void)CLI_Printf("Release FS0B  : %s\r\n",
                         Sbc_Cli_ResultName(Sbc_Cli_ReleaseFS0B()));
    }
    else if (TRUE == Cli_IsEqual("rd", acSub))
    {
        Sbc_Cli_Register(argStr, FALSE);
    }
#if (STD_ON == SBC_CLI_ALLOW_WRITE)
    else if (TRUE == Cli_IsEqual("wr", acSub))
    {
        Sbc_Cli_Register(argStr, TRUE);
    }
#endif
    else if (TRUE == Cli_IsPrefix("mode", acSub))
    {
        Sbc_Cli_Mode(argStr);
    }
#if (STD_ON == SBC_FS26_AMUX_CHANNEL_API)
    else if (TRUE == Cli_IsPrefix("amux", acSub))
    {
        Sbc_Cli_Amux(argStr);
    }
#endif
#if (STD_ON == SBC_FS26_LDT_FUNCTION_API)
    else if (TRUE == Cli_IsPrefix("ldt", acSub))
    {
        Sbc_Cli_Ldt(argStr);
    }
#endif
#if (STD_ON == SBC_FS26_WAKEUP_API)
    else if (TRUE == Cli_IsPrefix("wu", acSub))
    {
        Sbc_Cli_Wakeup(argStr);
    }
#endif
#if (STD_ON == SBC_FS26_VERSION_INFO_API)
    else if (TRUE == Cli_IsPrefix("ver", acSub))
    {
        Sbc_Cli_Version();
    }
#endif
    else
    {
        Sbc_Cli_Help();
    }
}

#ifdef __cplusplus
}
#endif

#endif /* SBC_CLI_ENABLE */
