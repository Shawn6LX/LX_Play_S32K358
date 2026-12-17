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
*   @file       sbc_cli.c
*   @brief      Debug console for the FS26 SBC, built on the RTD interfaces.
*   @details    Every command ends up in one of these driver calls:
*                 Sbc_fs26_ReadRegister / Sbc_fs26_WriteRegister
*                 Sbc_fs26_WdRefresh / Sbc_fs26_DisableWatchdog
*                 Sbc_fs26_InitDevice / Sbc_fs26_GetDeviceState
*                 Sbc_fs26_GetFaultErrorCounterValue / Sbc_fs26_FsxbRelease
*                 Sbc_fs26_PerformAbist2Check / Sbc_fs26_SetAmux / Sbc_fs26_SetLDT
*                 Sbc_fs26_SetWakeup / Sbc_fs26_GetWakeup / Sbc_fs26_GetVersionInfo
*                 Sbc_fs26_SetOperatingMode
*               or in the supervision helpers of sbc.c.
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
#include "sbc_cli.h"
#include "CDD_Sbc_fs26_Regs.h"

#if (STD_ON == SBC_CLI_ENABLE)
/*==================================================================================================
*                      LOCAL TYPEDEFS(STRUCTURES, UNIONS, ENUMS) OR MACROS
==================================================================================================*/
#define SBC_CLI_REG_MAX_U8          (0x3FU)
/*==================================================================================================
*                                 LOCAL CONSTANTS OR VARIABLES
==================================================================================================*/
static Sbc_InfoType Sbc_Cli_xInfo;
/*==================================================================================================
*                            LOCAL FUNCTION DECLARATIONS
==================================================================================================*/
static void    Sbc_Cli_Help(void);
static boolean Sbc_Cli_ParseU32(const char *pcStr, uint32 *pValue);
static boolean Sbc_Cli_ParseMap(const char *pcStr, boolean *pbIsFailSafe);
static const char *Sbc_Cli_ResultName(Std_ReturnType eResult);
static void    Sbc_Cli_ShowInfo(void);
static void    Sbc_Cli_ShowReset(void);
static void    Sbc_Cli_ShowStatus(void);
static void    Sbc_Cli_ShowFlags(void);
static void    Sbc_Cli_Watchdog(const char *pcArg);
static void    Sbc_Cli_Fault(void);
static void    Sbc_Cli_Read(const char *pcArgs);
static void    Sbc_Cli_Path(const char *pcArgs);
static void    Sbc_Cli_Mode(const char *pcArgs);
#if (STD_ON == SBC_CLI_ALLOW_WRITE)
static void    Sbc_Cli_Write(const char *pcArgs);
#endif
#if (STD_ON == SBC_FS26_AMUX_CHANNEL_API)
static void    Sbc_Cli_Amux(const char *pcArg);
#endif
#if (STD_ON == SBC_FS26_LDT_FUNCTION_API)
static void    Sbc_Cli_Ldt(const char *pcArgs);
#endif
#if (STD_ON == SBC_FS26_WAKEUP_API)
static void    Sbc_Cli_Wakeup(const char *pcArg);
#endif
#if (STD_ON == SBC_FS26_VERSION_INFO_API)
static void    Sbc_Cli_Version(void);
#endif
/*==================================================================================================
*                                         LOCAL FUNCTIONS
==================================================================================================*/
/*!
 * @brief       Print the command list.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_Help(void)
{
    (void)CLI_Printf("  sbc info          - device id, state, watchdog, FCCU config\r\n");
    (void)CLI_Printf("  sbc status        - supervision counters and alarms\r\n");
    (void)CLI_Printf("  sbc flags         - fail-safe flags and SPI status\r\n");
    (void)CLI_Printf("  sbc wd <refresh|off|init> - watchdog control\r\n");
    (void)CLI_Printf("  sbc fault         - fault error counter\r\n");
    (void)CLI_Printf("  sbc reset [clear] - MCU reset cause, FS26 reset flags\r\n");
    (void)CLI_Printf("  sbc release       - release FS0B (FsxbRelease)\r\n");
    (void)CLI_Printf("  sbc path <rstb|fs0b> force - safety path self-check\r\n");
    (void)CLI_Printf("  sbc rd <m|fs> <addr>       - register read\r\n");
#if (STD_ON == SBC_CLI_ALLOW_WRITE)
    (void)CLI_Printf("  sbc wr <m|fs> <addr> <val> - register write\r\n");
#endif
    (void)CLI_Printf("  sbc mode <standby|lpoff> force - enter low power\r\n");
#if (STD_ON == SBC_FS26_AMUX_CHANNEL_API)
    (void)CLI_Printf("  sbc amux <off|vcore|ldo1|ldo2|die|vsup> - analog mux\r\n");
#endif
#if (STD_ON == SBC_FS26_LDT_FUNCTION_API)
    (void)CLI_Printf("  sbc ldt [seconds]  - long duration timer\r\n");
#endif
#if (STD_ON == SBC_FS26_WAKEUP_API)
    (void)CLI_Printf("  sbc wu [clear]     - wake-up flags\r\n");
#endif
#if (STD_ON == SBC_FS26_VERSION_INFO_API)
    (void)CLI_Printf("  sbc ver            - driver version\r\n");
#endif
}

/*!
 * @brief       Parse an unsigned number, decimal or 0x prefixed hex.
 *
 * @param[in]   pcStr: input text.
 * @param[out]  pValue: parsed value.
 *
 * @return      TRUE on success.
 */
static boolean Sbc_Cli_ParseU32(const char *pcStr, uint32 *pValue)
{
    uint32 u32Value = 0U;
    uint32 u32Base = 10U;
    uint32 u32Digit;
    boolean bOk = TRUE;
    uint32 u32Idx = 0U;

    if ((NULL_PTR == pcStr) || (NULL_PTR == pValue) || ('\0' == pcStr[0]))
    {
        return FALSE;
    }

    if (('0' == pcStr[0]) && (('x' == pcStr[1]) || ('X' == pcStr[1])))
    {
        u32Base = 16U;
        u32Idx = 2U;
    }

    if ('\0' == pcStr[u32Idx])
    {
        return FALSE;
    }

    while ((bOk == TRUE) && ('\0' != pcStr[u32Idx]))
    {
        char cChar = pcStr[u32Idx];

        if ((cChar >= '0') && (cChar <= '9'))
        {
            u32Digit = (uint32)(cChar - '0');
        }
        else if ((16U == u32Base) && (cChar >= 'a') && (cChar <= 'f'))
        {
            u32Digit = (uint32)(cChar - 'a') + 10U;
        }
        else if ((16U == u32Base) && (cChar >= 'A') && (cChar <= 'F'))
        {
            u32Digit = (uint32)(cChar - 'A') + 10U;
        }
        else
        {
            bOk = FALSE;
            u32Digit = 0U;
        }

        if (TRUE == bOk)
        {
            u32Value = (u32Value * u32Base) + u32Digit;
            u32Idx++;
        }
    }

    if (TRUE == bOk)
    {
        *pValue = u32Value;
    }

    return bOk;
}

/*!
 * @brief       Parse the register map selector "m" or "fs".
 *
 * @param[in]   pcStr: input text.
 * @param[out]  pbIsFailSafe: TRUE for the fail-safe map.
 *
 * @return      TRUE on success.
 */
static boolean Sbc_Cli_ParseMap(const char *pcStr, boolean *pbIsFailSafe)
{
    boolean bOk = TRUE;

    if (true == Cli_IsPrefix("main", pcStr))
    {
        *pbIsFailSafe = FALSE;
    }
    else if ((true == Cli_IsPrefix("failsafe", pcStr)) || (true == Cli_IsEqual("fs", pcStr)))
    {
        *pbIsFailSafe = TRUE;
    }
    else
    {
        bOk = FALSE;
    }

    return bOk;
}

/*!
 * @brief       Text of an Std_ReturnType.
 *
 * @param[in]   eResult: result to translate.
 * @param[out]  void
 *
 * @return      Read only string.
 */
static const char *Sbc_Cli_ResultName(Std_ReturnType eResult)
{
    return ((Std_ReturnType)E_OK == eResult) ? "OK" : "FAIL";
}

/*!
 * @brief       Show the identification and the configuration evidence.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_ShowInfo(void)
{
    (void)Sbc_GetInfo(&Sbc_Cli_xInfo);

    (void)CLI_Printf("Init driver : %s\r\n", Sbc_Cli_ResultName(Sbc_Cli_xInfo.eInitResult));
    if (TRUE == Sbc_Cli_xInfo.bInitDeviceRequested)
    {
        (void)CLI_Printf("Init device : %s\r\n", Sbc_Cli_ResultName(Sbc_Cli_xInfo.eInitDeviceResult));
    }
    else
    {
        (void)CLI_Printf("Init device : skipped\r\n");
    }
    (void)CLI_Printf("State       : %s\r\n", Sbc_StateName(Sbc_Cli_xInfo.eDevState));
    (void)CLI_Printf("DEV_ID      : 0x%02X (expected 0x%02X)\r\n",
                     (unsigned)(Sbc_Cli_xInfo.u16DeviceId & SBC_FS26_M_DEV_ID_MASK),
                     (unsigned)SBC_DEV_ID_EXPECTED_U8);
    (void)CLI_Printf("FAM_ID      : 0x%1X\r\n",
                     (unsigned)((Sbc_Cli_xInfo.u16DeviceId & SBC_FS26_M_FAM_ID_MASK) >> SBC_FS26_M_FAM_ID_SHIFT));
    (void)CLI_Printf("PROG_ID     : 0x%04X\r\n", (unsigned)Sbc_Cli_xInfo.u16ProgId);
    (void)CLI_Printf("Watchdog    : %s\r\n", (TRUE == Sbc_Cli_xInfo.bWatchdogEnabled) ? "running" : "not started");
    (void)CLI_Printf("MCU reset   : %s\r\n", Sbc_ResetCauseName(Sbc_Cli_xInfo.eResetCause));
    (void)CLI_Printf("Debug mode  : %s\r\n", (FALSE == Sbc_Cli_xInfo.bDeviceStateValid) ? "unknown" :
                     ((TRUE == Sbc_Cli_xInfo.bDebugMode) ? "yes" : "no"));
    (void)CLI_Printf("SAFE_INPUTS : 0x%04X\r\n", (unsigned)Sbc_Cli_xInfo.u16SafeInputs);
    (void)CLI_Printf("FCCU config : %s, DIAG2 0x%04X (%s, pins %u/%u)\r\n",
                     (TRUE == Sbc_Cli_xInfo.bSafeInputsMatchRtd) ? "matches RTD" : "unconfirmed",
                     (unsigned)Sbc_Cli_xInfo.u16DiagSafety2,
                     (FALSE == Sbc_Cli_xInfo.bFccuDiagValid) ? "unreadable" :
                     ((TRUE == Sbc_Cli_xInfo.bFccuPairFault) ? "pair fault" : "no pair fault"),
                     (unsigned)Sbc_Cli_xInfo.bFccu1High, (unsigned)Sbc_Cli_xInfo.bFccu2High);
}

/*!
 * @brief       Show the reset cause: MCU RGM + FS26 latched flags. SSR-SbcMon-001.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_ShowReset(void)
{
    const char *pcAttribution;

    (void)Sbc_GetInfo(&Sbc_Cli_xInfo);
    switch (Sbc_Cli_xInfo.eRstbAttribution)
    {
        case SBC_RSTB_ATTRIBUTED:     pcAttribution = "RGM/SPI match"; break;
        case SBC_RSTB_NOT_ATTRIBUTED: pcAttribution = "no FS26 evidence"; break;
        default:                      pcAttribution = "undetermined"; break;
    }

    (void)CLI_Printf("MCU reset   : %s (0x%08lX)\r\n",
                     Sbc_ResetCauseName(Sbc_Cli_xInfo.eResetCause),
                     (unsigned long)Sbc_Cli_xInfo.u32McuResetRaw);
    (void)CLI_Printf("FS26 reset  : %s\r\n", pcAttribution);
    (void)CLI_Printf("Boot IOS    : 0x%04X (RSTB_EVT %u EXT_RSTB %u, read %s, clear %s)\r\n",
                     (unsigned)Sbc_Cli_xInfo.u16BootSafeIos1,
                     (unsigned)Sbc_Cli_xInfo.bRSTBEvent, (unsigned)Sbc_Cli_xInfo.bExtRSTB,
                     Sbc_Cli_ResultName(Sbc_Cli_xInfo.eBootResetReadResult),
                     Sbc_Cli_ResultName(Sbc_Cli_xInfo.eBootResetClearResult));
    (void)CLI_Printf("Boot flags  : GRL 0x%04X DIAG1 0x%04X DIAG2 0x%04X OVUV 0x%04X (%s)\r\n",
                     (unsigned)Sbc_Cli_xInfo.u16BootGrlFlags, (unsigned)Sbc_Cli_xInfo.u16BootDiagSafety1,
                     (unsigned)Sbc_Cli_xInfo.u16BootDiagSafety2, (unsigned)Sbc_Cli_xInfo.u16BootOvuvStatus,
                     Sbc_Cli_ResultName(Sbc_Cli_xInfo.eBootDiagnosticsResult));
    (void)CLI_Printf("Warm resets : %u (%s, limit %u)\r\n",
                     (unsigned)Sbc_Cli_xInfo.u16McuResetCount,
                     Sbc_Cli_ResultName(Sbc_Cli_xInfo.eMcuResetCountResult), (unsigned)SBC_MCU_RESET_LIMIT);
}

/*!
 * @brief       Show the supervision counters.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_ShowStatus(void)
{
    (void)Sbc_GetInfo(&Sbc_Cli_xInfo);

    (void)CLI_Printf("Refresh     : %lu (fail %lu)\r\n",
                     (unsigned long)Sbc_Cli_xInfo.u32RefreshCnt,
                     (unsigned long)Sbc_Cli_xInfo.u32RefreshErrCnt);
    (void)CLI_Printf("GRL faults  : %lu\r\n", (unsigned long)Sbc_Cli_xInfo.u32GrlFaultCnt);
    (void)CLI_Printf("SPI errors  : %lu (streak %lu)\r\n",
                     (unsigned long)Sbc_Cli_xInfo.u32CrcErrCnt,
                     (unsigned long)Sbc_Cli_xInfo.u32CrcErrStreak);
    (void)CLI_Printf("FS0B assert : %lu\r\n", (unsigned long)Sbc_Cli_xInfo.u32Fs0bAssertCnt);
    (void)CLI_Printf("TSD streak  : %lu\r\n", (unsigned long)Sbc_Cli_xInfo.u32TsdStreak);
    (void)CLI_Printf("Fault count : %u (limit %u)\r\n",
                     (unsigned)Sbc_Cli_xInfo.u8FaultCounter,
                     (unsigned)Sbc_Cli_xInfo.u8FaultCounterLimit);
    (void)CLI_Printf("Fault cfg   : 0x%04X (%s)\r\n", (unsigned)Sbc_Cli_xInfo.u16Fssm,
                     (TRUE == Sbc_Cli_xInfo.bFaultConfigMatchesRtd) ? "matches RTD" : "unconfirmed");
    (void)CLI_Printf("Alarms      : diag=%u crc=%u shutdown=0x%02X\r\n",
                     (unsigned)Sbc_Cli_xInfo.bSafetyDiagAlarm,
                     (unsigned)Sbc_Cli_xInfo.bCrcAlarm, (unsigned)Sbc_Cli_xInfo.u8ShutdownRequests);
    (void)CLI_Printf("FS0B reason : GRL 0x%04X DIAG1 0x%04X DIAG2 0x%04X OVUV 0x%04X (%s)\r\n",
                     (unsigned)Sbc_Cli_xInfo.u16Fs0bGrlFlags, (unsigned)Sbc_Cli_xInfo.u16Fs0bDiagSafety1,
                     (unsigned)Sbc_Cli_xInfo.u16Fs0bDiagSafety2, (unsigned)Sbc_Cli_xInfo.u16Fs0bOvuvStatus,
                     (TRUE == Sbc_Cli_xInfo.bFs0bReasonValid) ? "captured" : "unavailable");
    (void)CLI_Printf("Path checks : rstb=%u/%u fs0b=%u/%u\r\n",
                     (unsigned)Sbc_Cli_xInfo.bRstbPathChecked,
                     (unsigned)Sbc_Cli_xInfo.bRstbPathOk,
                     (unsigned)Sbc_Cli_xInfo.bFs0bPathChecked,
                     (unsigned)Sbc_Cli_xInfo.bFs0bPathOk);
}

/*!
 * @brief       Show the fail-safe flags decoded bit by bit.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_ShowFlags(void)
{
    uint16 u16Flags = 0U;
    uint16 u16Com = 0U;
    uint16 u16Tsd = 0U;
    uint16 u16Ios = 0U;

    if (E_OK != Sbc_ReadReg(TRUE, SBC_FS26_FS_GRL_FLAGS_ADDR, &u16Flags))
    {
        (void)CLI_Printf("FS_GRL_FLAGS read failed\r\n");
        return;
    }

    (void)CLI_Printf("FS_GRL_FLAGS : 0x%04X\r\n", (unsigned)u16Flags);
    (void)CLI_Printf("  BIST  : %u  OVUV : %u\r\n",
                     (unsigned)((u16Flags & SBC_FS26_FS_FS_BIST_G_MASK) >> SBC_FS26_FS_FS_BIST_G_SHIFT),
                     (unsigned)((u16Flags & SBC_FS26_FS_FS_REG_OVUV_G_MASK) >> SBC_FS26_FS_FS_REG_OVUV_G_SHIFT));
    (void)CLI_Printf("  IO    : %u  WD   : %u\r\n",
                     (unsigned)((u16Flags & SBC_FS26_FS_FS_IO_G_MASK) >> SBC_FS26_FS_FS_IO_G_SHIFT),
                     (unsigned)((u16Flags & SBC_FS26_FS_FS_WD_G_MASK) >> SBC_FS26_FS_FS_WD_G_SHIFT));
    (void)CLI_Printf("  COM   : %u\r\n",
                     (unsigned)((u16Flags & SBC_FS26_FS_FS_COM_G_MASK) >> SBC_FS26_FS_FS_COM_G_SHIFT));

    if (E_OK == Sbc_ReadReg(FALSE, SBC_FS26_M_COM_FLG_ADDR, &u16Com))
    {
        (void)CLI_Printf("M_COM_FLG    : 0x%04X (req %u clk %u crc %u)\r\n",
                         (unsigned)u16Com,
                         (unsigned)((u16Com & SBC_FS26_M_MSPI_REQ_I_MASK) >> SBC_FS26_M_MSPI_REQ_I_SHIFT),
                         (unsigned)((u16Com & SBC_FS26_M_MSPI_CLK_I_MASK) >> SBC_FS26_M_MSPI_CLK_I_SHIFT),
                         (unsigned)((u16Com & SBC_FS26_M_MSPI_CRC_I_MASK) >> SBC_FS26_M_MSPI_CRC_I_SHIFT));
    }

    if (E_OK == Sbc_ReadReg(FALSE, SBC_FS26_M_TSD_FLG_ADDR, &u16Tsd))
    {
        (void)CLI_Printf("M_TSD_FLG    : 0x%04X\r\n", (unsigned)u16Tsd);
    }

    if (E_OK == Sbc_ReadReg(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &u16Ios))
    {
        (void)CLI_Printf("FS_SAFE_IOS_1: 0x%04X (rstb_ev %u fs0b_sns %u)\r\n",
                         (unsigned)u16Ios,
                         (unsigned)((u16Ios & SBC_FS26_FS_RSTB_EVENT_MASK) >> SBC_FS26_FS_RSTB_EVENT_SHIFT),
                         (unsigned)((u16Ios & SBC_FS26_FS_FS0B_SNS_MASK) >> SBC_FS26_FS_FS0B_SNS_SHIFT));
    }
}

/*!
 * @brief       Watchdog control: refresh, off or init.
 *
 * @param[in]   pcArg: sub command.
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_Watchdog(const char *pcArg)
{
    Std_ReturnType eResult;

    if (true == Cli_IsPrefix("refresh", pcArg))
    {
        eResult = Sbc_RefreshWatchdog();
        (void)CLI_Printf("WdRefresh   : %s\r\n", Sbc_Cli_ResultName(eResult));
    }
    else if (true == Cli_IsPrefix("off", pcArg))
    {
        eResult = Sbc_DisableWatchdog();
        (void)CLI_Printf("WdDisable   : %s (debug only)\r\n", Sbc_Cli_ResultName(eResult));
    }
    else if (true == Cli_IsPrefix("init", pcArg))
    {
        eResult = Sbc_CloseInitFs();
        (void)Sbc_GetInfo(&Sbc_Cli_xInfo);
        (void)CLI_Printf("InitDevice  : %s (RTD window %u ms, service %s)\r\n",
                         Sbc_Cli_ResultName(eResult), (unsigned)Sbc_Cli_xInfo.u16WdgWindowMs,
                         (TRUE == Sbc_Cli_xInfo.bWatchdogServiceable) ? "configured" : "unavailable");
    }
    else
    {
        (void)CLI_Printf("Usage: sbc wd <refresh|off|init>\r\n");
    }
}

/*!
 * @brief       Read the fault error counter.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_Fault(void)
{
    uint8 u8Counter = 0U;

    if (E_OK == Sbc_GetFaultCounter(&u8Counter))
    {
        (void)Sbc_GetInfo(&Sbc_Cli_xInfo);
        (void)CLI_Printf("FaultCount  : %u (limit %u)\r\n",
                         (unsigned)u8Counter,
                         (unsigned)Sbc_Cli_xInfo.u8FaultCounterLimit);
    }
    else
    {
        (void)CLI_Printf("FaultCount  : read failed\r\n");
    }
}

/*!
 * @brief       Read one register: sbc rd <m|fs> <addr>.
 *
 * @param[in]   pcArgs: argument string.
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_Read(const char *pcArgs)
{
    char acMap[CLI_ARG_MAX];
    char acAddr[CLI_ARG_MAX];
    boolean bIsFailSafe = FALSE;
    uint32 u32Addr = 0U;
    uint16 u16Value = 0U;

    if ((false == Cli_ArgGet(pcArgs, 0U, acMap, (uint16)CLI_ARG_MAX)) ||
        (false == Cli_ArgGet(pcArgs, 1U, acAddr, (uint16)CLI_ARG_MAX)) ||
        (false == Sbc_Cli_ParseMap(acMap, &bIsFailSafe)) ||
        (false == Sbc_Cli_ParseU32(acAddr, &u32Addr)) ||
        (u32Addr > (uint32)SBC_CLI_REG_MAX_U8))
    {
        (void)CLI_Printf("Usage: sbc rd <m|fs> <addr>\r\n");
        return;
    }

    if (E_OK == Sbc_ReadReg(bIsFailSafe, (uint8)u32Addr, &u16Value))
    {
        (void)CLI_Printf("%s[0x%02X] = 0x%04X\r\n",
                         (TRUE == bIsFailSafe) ? "FS" : "M",
                         (unsigned)u32Addr,
                         (unsigned)u16Value);
    }
    else
    {
        (void)CLI_Printf("%s[0x%02X] read failed\r\n",
                         (TRUE == bIsFailSafe) ? "FS" : "M",
                         (unsigned)u32Addr);
    }
}

#if (STD_ON == SBC_CLI_ALLOW_WRITE)
/*!
 * @brief       Write one register: sbc wr <m|fs> <addr> <val>.
 *
 * @param[in]   pcArgs: argument string.
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_Write(const char *pcArgs)
{
    char acMap[CLI_ARG_MAX];
    char acAddr[CLI_ARG_MAX];
    char acVal[CLI_ARG_MAX];
    boolean bIsFailSafe = FALSE;
    uint32 u32Addr = 0U;
    uint32 u32Val = 0U;

    if ((false == Cli_ArgGet(pcArgs, 0U, acMap, (uint16)CLI_ARG_MAX)) ||
        (false == Cli_ArgGet(pcArgs, 1U, acAddr, (uint16)CLI_ARG_MAX)) ||
        (false == Cli_ArgGet(pcArgs, 2U, acVal, (uint16)CLI_ARG_MAX)) ||
        (false == Sbc_Cli_ParseMap(acMap, &bIsFailSafe)) ||
        (false == Sbc_Cli_ParseU32(acAddr, &u32Addr)) ||
        (false == Sbc_Cli_ParseU32(acVal, &u32Val)) ||
        (u32Addr > (uint32)SBC_CLI_REG_MAX_U8) || (u32Val > 0xFFFFU))
    {
        (void)CLI_Printf("Usage: sbc wr <m|fs> <addr> <val>\r\n");
        return;
    }

    if (E_OK == Sbc_WriteReg(bIsFailSafe, (uint8)u32Addr, (uint16)u32Val))
    {
        (void)CLI_Printf("%s[0x%02X] <- 0x%04X\r\n",
                         (TRUE == bIsFailSafe) ? "FS" : "M",
                         (unsigned)u32Addr,
                         (unsigned)u32Val);
    }
    else
    {
        (void)CLI_Printf("%s[0x%02X] write failed\r\n",
                         (TRUE == bIsFailSafe) ? "FS" : "M",
                         (unsigned)u32Addr);
    }
}
#endif /* (STD_ON == SBC_CLI_ALLOW_WRITE) */

/*!
 * @brief       Safety path self-check: sbc path <rstb|fs0b> force.
 *
 * @param[in]   pcArgs: argument string.
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_Path(const char *pcArgs)
{
    char acWhich[CLI_ARG_MAX];
    char acForce[CLI_ARG_MAX];
    Std_ReturnType eResult;

    if ((false == Cli_ArgGet(pcArgs, 0U, acWhich, (uint16)CLI_ARG_MAX)) ||
        (false == Cli_ArgGet(pcArgs, 1U, acForce, (uint16)CLI_ARG_MAX)) ||
        (false == Cli_IsEqual("force", acForce)))
    {
        (void)CLI_Printf("Usage: sbc path <rstb|fs0b> force\r\n");
        return;
    }

    if (true == Cli_IsPrefix("rstb", acWhich))
    {
        /* This request resets the MCU, the result is visible on the next boot. */
        (void)CLI_Printf("RSTB request sent, expect a reset...\r\n");
        eResult = Sbc_RstbPathCheck();
        (void)CLI_Printf("RSTB path   : %s\r\n", Sbc_Cli_ResultName(eResult));
    }
    else if (true == Cli_IsPrefix("fs0b", acWhich))
    {
        eResult = Sbc_Fs0bPathCheck();
        (void)CLI_Printf("FS0B path   : %s\r\n", Sbc_Cli_ResultName(eResult));
        (void)CLI_Printf("Release with: sbc release\r\n");
    }
    else
    {
        (void)CLI_Printf("Usage: sbc path <rstb|fs0b> force\r\n");
    }
}

/*!
 * @brief       Enter a low power mode: sbc mode <standby|lpoff> force.
 *
 * @param[in]   pcArgs: argument string.
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_Mode(const char *pcArgs)
{
    char acMode[CLI_ARG_MAX];
    char acForce[CLI_ARG_MAX];
    Std_ReturnType eResult;

    if ((false == Cli_ArgGet(pcArgs, 0U, acMode, (uint16)CLI_ARG_MAX)) ||
        (false == Cli_ArgGet(pcArgs, 1U, acForce, (uint16)CLI_ARG_MAX)) ||
        (false == Cli_IsEqual("force", acForce)))
    {
        (void)CLI_Printf("Usage: sbc mode <standby|lpoff> force\r\n");
        return;
    }

    if (true == Cli_IsPrefix("standby", acMode))
    {
        eResult = Sbc_fs26_SetOperatingMode(SBC_FS26_OPMODE_STANDBY);
    }
    else if (true == Cli_IsPrefix("lpoff", acMode))
    {
        eResult = Sbc_fs26_SetOperatingMode(SBC_FS26_OPMODE_LPOFF);
    }
    else
    {
        (void)CLI_Printf("Usage: sbc mode <standby|lpoff> force\r\n");
        return;
    }

    (void)CLI_Printf("SetMode     : %s\r\n", Sbc_Cli_ResultName(eResult));
}

#if (STD_ON == SBC_FS26_AMUX_CHANNEL_API)
/*!
 * @brief       Route one analog channel to the AMUX pin.
 *
 * @param[in]   pcArg: channel name.
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_Amux(const char *pcArg)
{
    Sbc_fs26_AmuxChanType eChannel;
    Std_ReturnType eResult;
    boolean bKnown = TRUE;

    if (true == Cli_IsPrefix("off", pcArg))
    {
        eChannel = SBC_FS26_AMUXCHAN_DISABLED;
    }
    else if (true == Cli_IsPrefix("vcore", pcArg))
    {
        eChannel = SBC_FS26_AMUXCHAN_VCORE;
    }
    else if (true == Cli_IsPrefix("ldo1", pcArg))
    {
        eChannel = SBC_FS26_AMUXCHAN_LDO1;
    }
    else if (true == Cli_IsPrefix("ldo2", pcArg))
    {
        eChannel = SBC_FS26_AMUXCHAN_LDO2;
    }
    else if (true == Cli_IsPrefix("die", pcArg))
    {
        eChannel = SBC_FS26_AMUXCHAN_DIE_TEMP;
    }
    else if (true == Cli_IsPrefix("vsup", pcArg))
    {
        eChannel = SBC_FS26_AMUXCHAN_VSUP;
    }
    else
    {
        bKnown = FALSE;
        eChannel = SBC_FS26_AMUXCHAN_DISABLED;
    }

    if (TRUE == bKnown)
    {
        eResult = Sbc_fs26_SetAmux(eChannel, SBC_FS26_AMUXDIV_LOW);
        (void)CLI_Printf("SetAmux     : %s\r\n", Sbc_Cli_ResultName(eResult));
    }
    else
    {
        (void)CLI_Printf("Usage: sbc amux <off|vcore|ldo1|ldo2|die|vsup>\r\n");
    }
}
#endif /* (STD_ON == SBC_FS26_AMUX_CHANNEL_API) */

#if (STD_ON == SBC_FS26_LDT_FUNCTION_API)
/*!
 * @brief       Read or program the long duration timer.
 *
 * @param[in]   pcArgs: optional period in seconds.
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_Ldt(const char *pcArgs)
{
    char acValue[CLI_ARG_MAX];
    uint32 u32Seconds = 0U;
    uint32 u32Value = 0U;
    Std_ReturnType eResult;

    if (false == Cli_ArgGet(pcArgs, 0U, acValue, (uint16)CLI_ARG_MAX))
    {
        eResult = Sbc_fs26_GetLDTValue(&u32Value);
        (void)CLI_Printf("LDT value   : %lu s (%s)\r\n",
                         (unsigned long)u32Value,
                         Sbc_Cli_ResultName(eResult));
        return;
    }

    if ((false == Sbc_Cli_ParseU32(acValue, &u32Seconds)) || (0U == u32Seconds))
    {
        (void)CLI_Printf("Usage: sbc ldt [seconds]\r\n");
        return;
    }

    /* Function 1: count in NORMAL mode and raise the flag at the after-run value. */
    eResult = Sbc_fs26_SetLDT(SBC_FS26_LDTFUNC_FUNC1,
                              SBC_FS26_LDTMODE_LONG,
                              (uint16)u32Seconds,
                              u32Seconds,
                              SBC_FS26_LDTLP_STANDBY);
    (void)CLI_Printf("SetLDT      : %s\r\n", Sbc_Cli_ResultName(eResult));
}
#endif /* (STD_ON == SBC_FS26_LDT_FUNCTION_API) */

#if (STD_ON == SBC_FS26_WAKEUP_API)
/*!
 * @brief       Read the wake-up flags, optionally clearing them.
 *
 * @param[in]   pcArg: "clear" to clear the flags.
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_Wakeup(const char *pcArg)
{
    Sbc_fs26_WuReasonType xReason = {FALSE, FALSE, FALSE, FALSE, FALSE, 0U};
    Std_ReturnType eResult;
    boolean bClear = (true == Cli_IsEqual("clear", pcArg));

    eResult = Sbc_fs26_GetWakeup(bClear, &xReason);

    if (E_OK == eResult)
    {
        (void)CLI_Printf("Wake-up     : wk1=%u wk2=%u gpio1=%u gpio2=%u ldt=%u\r\n",
                         (unsigned)xReason.bWk1Flag,
                         (unsigned)xReason.bWk2Flag,
                         (unsigned)xReason.bGpio1Flag,
                         (unsigned)xReason.bGpio2Flag,
                         (unsigned)xReason.bLdtFlag);
        (void)CLI_Printf("Event       : 0x%02X%s\r\n",
                         (unsigned)xReason.u8WuEvent,
                         (TRUE == bClear) ? " (cleared)" : "");
    }
    else
    {
        (void)CLI_Printf("Wake-up     : read failed\r\n");
    }
}
#endif /* (STD_ON == SBC_FS26_WAKEUP_API) */

#if (STD_ON == SBC_FS26_VERSION_INFO_API)
/*!
 * @brief       Show the driver version.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Cli_Version(void)
{
    Std_VersionInfoType xVersion = {0U};

    Sbc_fs26_GetVersionInfo(&xVersion);

    (void)CLI_Printf("Driver      : %u.%u.%u (vendor %u)\r\n",
                     (unsigned)xVersion.sw_major_version,
                     (unsigned)xVersion.sw_minor_version,
                     (unsigned)xVersion.sw_patch_version,
                     (unsigned)xVersion.vendorID);
}
#endif /* (STD_ON == SBC_FS26_VERSION_INFO_API) */
/*==================================================================================================
*                                        GLOBAL FUNCTIONS
==================================================================================================*/
/*!
 * @brief       Command "sbc": dispatch one debug sub command.
 *
 * @param[in]   argStr: raw argument string.
 * @param[out]  void
 *
 * @return      void
 */
void Sbc_Cli_Cmd(const char *argStr)
{
    char acSub[CLI_ARG_MAX];
    char acRest[CLI_LINE_MAX];
    uint32 u32Used = 0U;

    if (false == Cli_ArgGet(argStr, 0U, acSub, (uint16)CLI_ARG_MAX))
    {
        Sbc_Cli_ShowInfo();
        Sbc_Cli_Help();
        return;
    }

    /* Remaining text after the first argument, handed to the sub parsers. */
    acRest[0] = '\0';
    if ('\0' != argStr[0])
    {
        while ((CLI_LINE_MAX > u32Used) && ('\0' != argStr[u32Used]) && (' ' != argStr[u32Used]))
        {
            u32Used++;
        }
        while ((CLI_LINE_MAX > u32Used) && (' ' == argStr[u32Used]))
        {
            u32Used++;
        }
        (void)strncpy(acRest, &argStr[u32Used], (size_t)(CLI_LINE_MAX - 1U));
        acRest[CLI_LINE_MAX - 1U] = '\0';
    }

    if (true == Cli_IsPrefix("info", acSub))
    {
        Sbc_Cli_ShowInfo();
    }
    else if (true == Cli_IsPrefix("status", acSub))
    {
        Sbc_Cli_ShowStatus();
    }
    else if (true == Cli_IsPrefix("flags", acSub))
    {
        Sbc_Cli_ShowFlags();
    }
    else if ((true == Cli_IsPrefix("watchdog", acSub)) || (true == Cli_IsEqual("wd", acSub)))
    {
        char acArg[CLI_ARG_MAX];
        (void)Cli_ArgGet(acRest, 0U, acArg, (uint16)CLI_ARG_MAX);
        Sbc_Cli_Watchdog(acArg);
    }
    else if (true == Cli_IsPrefix("fault", acSub))
    {
        Sbc_Cli_Fault();
    }
    else if (true == Cli_IsPrefix("reset", acSub))
    {
        char acArg[CLI_ARG_MAX];

        if ((true == Cli_ArgGet(acRest, 0U, acArg, (uint16)CLI_ARG_MAX)) &&
            (true == Cli_IsEqual("clear", acArg)))
        {
            (void)CLI_Printf("ClearReset  : %s\r\n", Sbc_Cli_ResultName(Sbc_ClearResetFlags()));
        }
        else
        {
            Sbc_Cli_ShowReset();
        }
    }
    else if (true == Cli_IsPrefix("release", acSub))
    {
        (void)CLI_Printf("FsxbRelease : %s\r\n", Sbc_Cli_ResultName(Sbc_ReleaseFs0b()));
    }
    else if (true == Cli_IsPrefix("path", acSub))
    {
        Sbc_Cli_Path(acRest);
    }
    else if (true == Cli_IsPrefix("mode", acSub))
    {
        Sbc_Cli_Mode(acRest);
    }
    else if (true == Cli_IsPrefix("rd", acSub))
    {
        Sbc_Cli_Read(acRest);
    }
#if (STD_ON == SBC_CLI_ALLOW_WRITE)
    else if (true == Cli_IsPrefix("wr", acSub))
    {
        Sbc_Cli_Write(acRest);
    }
#endif
#if (STD_ON == SBC_FS26_AMUX_CHANNEL_API)
    else if (true == Cli_IsPrefix("amux", acSub))
    {
        char acArg[CLI_ARG_MAX];
        (void)Cli_ArgGet(acRest, 0U, acArg, (uint16)CLI_ARG_MAX);
        Sbc_Cli_Amux(acArg);
    }
#endif
#if (STD_ON == SBC_FS26_LDT_FUNCTION_API)
    else if (true == Cli_IsPrefix("ldt", acSub))
    {
        Sbc_Cli_Ldt(acRest);
    }
#endif
#if (STD_ON == SBC_FS26_WAKEUP_API)
    else if (true == Cli_IsPrefix("wu", acSub))
    {
        char acArg[CLI_ARG_MAX];
        (void)Cli_ArgGet(acRest, 0U, acArg, (uint16)CLI_ARG_MAX);
        Sbc_Cli_Wakeup(acArg);
    }
#endif
#if (STD_ON == SBC_FS26_VERSION_INFO_API)
    else if (true == Cli_IsPrefix("ver", acSub))
    {
        Sbc_Cli_Version();
    }
#endif
    else
    {
        (void)CLI_Printf("Unknown subcommand: %s\r\n", acSub);
        Sbc_Cli_Help();
    }
}

#endif /* (STD_ON == SBC_CLI_ENABLE) */

#ifdef __cplusplus
}
#endif

/** @} */
