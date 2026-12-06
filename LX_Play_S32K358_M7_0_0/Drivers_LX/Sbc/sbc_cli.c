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
*   @file       sbc_cli.c
*   @brief      CLI command of the SBC (FS26) module.
*   @author     Shawn.Liu
*   @version    V1.0
*   @date       2026-12-07
*
*   @details    Console shell used to learn and debug the FS26 without a debugger:
*
*                 sbc                       command overview
*                 sbc status                module + FS26 summary
*                 sbc diag                  decoded DIAG_SAFETY1/2, GRL_FLAGS, SAFE_IOS_1
*                 sbc fccu                  FCCU pair / polarity configuration
*                 sbc dump                  dump the key FS26 registers
*                 sbc reg <m|f> <adr>       read one register (hex address)
*                 sbc write <m|f> <adr> <val>  write one register (hex value)
*                 sbc wd                    watchdog token, answer and timing
*                 sbc rails                 voltage monitor flags
*                 sbc temp                  thermal shutdown flags
*
*               "m" selects the main register map, "f" the fail-safe register map.
*               All addresses and values are hexadecimal, the 0x prefix is optional.
*
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                          INCLUDE FILES
==================================================================================================*/
#include "sbc_cli.h"
#include "sbc.h"
#include "sbc_fs26.h"
#include "sbc_fs26_regs.h"
#include "sbc_fccu.h"
#include "cli.h"

/*==================================================================================================
*                      LOCAL TYPEDEFS(STRUCTURES, UNIONS, ENUMS) OR MACROS
==================================================================================================*/
#define SBC_CLI_ARG_MAX         (16U)

/*! One entry of the register dump table. */
typedef struct
{
    boolean isFailSafe;         /*!< TRUE: fail-safe register map, FALSE: main map. */
    uint8   address;            /*!< Register address. */
    const char *name;           /*!< Printable name. */
} SbcCli_RegItemType;

/*==================================================================================================
*                                 LOCAL CONSTANTS OR VARIABLES
==================================================================================================*/
static const SbcCli_RegItemType SbcCli_DumpList[] =
{
    { FALSE, SBC_FS26_M_DEVICE_ID_ADDR,        "M_DEVICE_ID"        },
    { FALSE, SBC_FS26_M_PROG_ID_ADDR,          "M_PROG_ID"          },
    { FALSE, SBC_FS26_M_STATUS_ADDR,           "M_STATUS"           },
    { FALSE, SBC_FS26_M_TSD_FLG_ADDR,          "M_TSD_FLG"          },
    { FALSE, SBC_FS26_M_REG_FLG_ADDR,          "M_REG_FLG"          },
    { FALSE, SBC_FS26_M_COM_FLG_ADDR,          "M_COM_FLG"          },
    { TRUE,  SBC_FS26_FS_GRL_FLAGS_ADDR,       "FS_GRL_FLAGS"       },
    { TRUE,  SBC_FS26_FS_I_WD_CFG_ADDR,        "FS_I_WD_CFG"        },
    { TRUE,  SBC_FS26_FS_I_SAFE_INPUTS_ADDR,   "FS_I_SAFE_INPUTS"   },
    { TRUE,  SBC_FS26_FS_I_FSSM_ADDR,          "FS_I_FSSM"          },
    { TRUE,  SBC_FS26_FS_WDW_DURATION_ADDR,    "FS_WDW_DURATION"    },
    { TRUE,  SBC_FS26_FS_WD_TOKEN_ADDR,        "FS_WD_TOKEN"        },
    { TRUE,  SBC_FS26_FS_ABIST_ON_DEMAND_ADDR, "FS_ABIST_ON_DEMAND" },
    { TRUE,  SBC_FS26_FS_OVUV_REG_STATUS_ADDR, "FS_OVUV_REG_STATUS" },
    { TRUE,  SBC_FS26_FS_RELEASE_FS0B_FS1B_ADDR, "FS_RELEASE_FS0B"  },
    { TRUE,  SBC_FS26_FS_SAFE_IOS_1_ADDR,      "FS_SAFE_IOS_1"      },
    { TRUE,  SBC_FS26_FS_SAFE_IOS_2_ADDR,      "FS_SAFE_IOS_2"      },
    { TRUE,  SBC_FS26_FS_DIAG_SAFETY1_ADDR,    "FS_DIAG_SAFETY1"    },
    { TRUE,  SBC_FS26_FS_DIAG_SAFETY2_ADDR,    "FS_DIAG_SAFETY2"    },
    { TRUE,  SBC_FS26_FS_INTB_MASK_ADDR,       "FS_INTB_MASK"       },
    { TRUE,  SBC_FS26_FS_STATES_ADDR,          "FS_STATES"          }
};

/*==================================================================================================
*                            LOCAL FUNCTION DECLARATIONS
==================================================================================================*/
static char SbcCli_ToLower(char ch);
static boolean SbcCli_Equal(const char *pcLeft, const char *pcRight);
static boolean SbcCli_ArgGet(const char *pcArgs, uint8 argIdx, char *pcOut, uint16 outMax);
static boolean SbcCli_ParseHex(const char *pcText, uint32 *pValue);
static boolean SbcCli_ParseBank(const char *pcText, boolean *pIsFailSafe);

static const char * SbcCli_ModuleName(SBC_StateType state);
static const char * SbcCli_FsStateName(uint16 state);
static const char * SbcCli_LbistName(uint16 status);
static const char * SbcCli_Abist2Name(uint16 diag1);
static const char * SbcCli_Ok(boolean isOk);
static const char * SbcCli_Level(uint16 value);
static const char * SbcCli_FccuCfgName(uint16 cfg);
static const char * SbcCli_FccuPolName(uint16 pol);
static const char * SbcCli_FccuFilterName(uint16 filter);

static void SbcCli_Usage(void);
static void SbcCli_Status(void);
static void SbcCli_Diag(void);
static void SbcCli_Fccu(void);
static void SbcCli_Dump(void);
static void SbcCli_Reg(const char *argStr);
static void SbcCli_Write(const char *argStr);
static void SbcCli_Wd(void);
static void SbcCli_Rails(void);
static void SbcCli_Temp(void);

/*==================================================================================================
*                                         LOCAL FUNCTIONS
==================================================================================================*/
static char SbcCli_ToLower(char ch)
{
    if ((ch >= 'A') && (ch <= 'Z'))
    {
        return (char)(ch - 'A' + 'a');
    }
    return ch;
}

static boolean SbcCli_Equal(const char *pcLeft, const char *pcRight)
{
    boolean retVal = true;

    if ((NULL_PTR == pcLeft) || (NULL_PTR == pcRight))
    {
        return FALSE;
    }

    while (('\0' != *pcLeft) && ('\0' != *pcRight) && (TRUE == retVal))
    {
        if (SbcCli_ToLower(*pcLeft) != SbcCli_ToLower(*pcRight))
        {
            retVal = FALSE;
        }
        pcLeft++;
        pcRight++;
    }

    if (('\0' != *pcLeft) || ('\0' != *pcRight))
    {
        retVal = FALSE;
    }

    return retVal;
}

static boolean SbcCli_ArgGet(const char *pcArgs, uint8 argIdx, char *pcOut, uint16 outMax)
{
    const char *pcCur = pcArgs;
    uint16 outLen = 0U;
    uint8 idx = 0U;

    if ((NULL_PTR == pcArgs) || (NULL_PTR == pcOut) || (outMax < 2U))
    {
        return FALSE;
    }

    while (idx < argIdx)
    {
        while (' ' == *pcCur)
        {
            pcCur++;
        }
        if ('\0' == *pcCur)
        {
            return FALSE;
        }
        while (('\0' != *pcCur) && (' ' != *pcCur))
        {
            pcCur++;
        }
        idx++;
    }

    while (' ' == *pcCur)
    {
        pcCur++;
    }

    while (('\0' != *pcCur) && (' ' != *pcCur) && (outLen < (uint16)(outMax - 1U)))
    {
        pcOut[outLen] = *pcCur;
        outLen++;
        pcCur++;
    }
    pcOut[outLen] = '\0';

    return (outLen > 0U) ? TRUE : FALSE;
}

static boolean SbcCli_ParseHex(const char *pcText, uint32 *pValue)
{
    const char *pcCur = pcText;
    uint32 value = 0U;
    uint8 digits = 0U;
    char ch;

    if ((NULL_PTR == pcText) || (NULL_PTR == pValue))
    {
        return FALSE;
    }

    if (('0' == pcCur[0]) && (('x' == pcCur[1]) || ('X' == pcCur[1])))
    {
        pcCur += 2;
    }

    while ('\0' != *pcCur)
    {
        ch = *pcCur;
        if ((ch >= '0') && (ch <= '9'))
        {
            value = (value << 4U) | (uint32)(ch - '0');
        }
        else if ((ch >= 'a') && (ch <= 'f'))
        {
            value = (value << 4U) | (uint32)(ch - 'a' + 10);
        }
        else if ((ch >= 'A') && (ch <= 'F'))
        {
            value = (value << 4U) | (uint32)(ch - 'A' + 10);
        }
        else
        {
            return FALSE;
        }

        if (value > 0xFFFFU)
        {
            return FALSE;
        }
        digits++;
        pcCur++;
    }

    if (0U == digits)
    {
        return FALSE;
    }

    *pValue = value;
    return TRUE;
}

static boolean SbcCli_ParseBank(const char *pcText, boolean *pIsFailSafe)
{
    if ((TRUE == SbcCli_Equal(pcText, "m")) || (TRUE == SbcCli_Equal(pcText, "main")))
    {
        *pIsFailSafe = FALSE;
        return TRUE;
    }
    if ((TRUE == SbcCli_Equal(pcText, "f")) || (TRUE == SbcCli_Equal(pcText, "fs")) ||
        (TRUE == SbcCli_Equal(pcText, "failsafe")))
    {
        *pIsFailSafe = TRUE;
        return TRUE;
    }
    return FALSE;
}

static const char * SbcCli_ModuleName(SBC_StateType state)
{
    switch (state)
    {
        case SBC_STATE_UNINIT:      return "UNINIT";
        case SBC_STATE_INIT:        return "INIT";
        case SBC_STATE_RUN:         return "RUN";
        case SBC_STATE_SAFE_STATE:  return "SAFE_STATE";
        default:                    return "?";
    }
}

static const char * SbcCli_FsStateName(uint16 state)
{
    switch (state & (uint16)SBC_FS26_FS_FS_STATES_MASK)
    {
        case SBC_FS26_FS_FS_STATES_DEBUG_ENTRY:  return "DEBUG_ENTRY";
        case SBC_FS26_FS_FS_STATES_MONITORING:   return "MONITORING";
        case SBC_FS26_FS_FS_STATES_RSTB_RELEASE: return "RSTB_RELEASE";
        case SBC_FS26_FS_FS_STATES_INIT_FS:      return "INIT_FS";
        case SBC_FS26_FS_FS_STATES_FS0B_ASSERT:  return "FS0B_ASSERT";
        case SBC_FS26_FS_FS_STATES_NORMAL_FS:    return "NORMAL_FS";
        default:                                 return "UNKNOWN";
    }
}

static const char * SbcCli_LbistName(uint16 status)
{
    switch (status & (uint16)SBC_FS26_FS_LBIST_STATUS_MASK)
    {
        case SBC_FS26_FS_LBIST_STATUS_OK:       return "OK";
        case SBC_FS26_FS_LBIST_STATUS_FAIL:     return "FAIL";
        case SBC_FS26_FS_LBIST_STATUS_BYPASSED: return "BYPASSED";
        default:                                return "RESERVED";
    }
}

static const char * SbcCli_Abist2Name(uint16 diag1)
{
    if (0U == (diag1 & SBC_FS26_FS_ABIST2_DONE_MASK))
    {
        return "not-run";
    }
    return ((0U != (diag1 & SBC_FS26_FS_ABIST2_PASS_MASK)) ? "done/pass" : "done/FAIL");
}

static const char * SbcCli_Ok(boolean isOk)
{
    return (TRUE == isOk) ? "ok" : "FAULT";
}

static const char * SbcCli_Level(uint16 value)
{
    return (0U != value) ? "high" : "low";
}

static const char * SbcCli_FccuCfgName(uint16 cfg)
{
    switch (cfg)
    {
        case 0U: return "none";
        case 1U: return "pair(bi-stable)";
        case 2U: return "single";
        case 3U: return "FCCU1";
        case 4U: return "FCCU2";
        default: return "reserved";
    }
}

static const char * SbcCli_FccuPolName(uint16 pol)
{
    return (0U != pol) ? "fault=1/0" : "fault=0/1";
}

static const char * SbcCli_FccuFilterName(uint16 filter)
{
    switch (filter & (uint16)SBC_FS26_FS_FCCU12_FILT_MASK)
    {
        case 0U: return "3us";
        case 1U: return "6us";
        case 2U: return "10us";
        default: return "20us";
    }
}

static void SbcCli_Usage(void)
{
    /* One CLI_Printf per line: one formatted output is limited to CLI_PRINT_MAX (128) bytes. */
    (void)CLI_Printf("SBC (FS26) debug commands:\r\n");
    (void)CLI_Printf("  sbc                        show this help\r\n");
    (void)CLI_Printf("  sbc status                 module and FS26 status summary\r\n");
    (void)CLI_Printf("  sbc diag                   decode DIAG_SAFETY1/2, GRL, SAFE_IOS_1\r\n");
    (void)CLI_Printf("  sbc fccu                   FCCU pair/polarity configuration\r\n");
    (void)CLI_Printf("  sbc dump                   dump the key FS26 registers\r\n");
    (void)CLI_Printf("  sbc reg <m|f> <adr>        read one register (hex address)\r\n");
    (void)CLI_Printf("  sbc write <m|f> <adr> <val> now write one register (needs 'now')\r\n");
    (void)CLI_Printf("  sbc wd                     watchdog token, answer and timing\r\n");
    (void)CLI_Printf("  sbc rails                  voltage monitor flags\r\n");
    (void)CLI_Printf("  sbc temp                   thermal shutdown flags\r\n");
}

static void SbcCli_Status(void)
{
    SBC_StatusType status;
    uint16 deviceId = 0U;
    uint16 progId = 0U;
    uint16 fsStates = 0U;
    uint16 grlFlags = 0U;
    uint16 safeIos1 = 0U;
    uint16 ovuvStatus = 0U;
    uint16 tsdFlags = 0U;
    boolean spiOk = TRUE;

    (void)SBC_GetStatus(&status);

    if (E_OK != SBC_ReadRegister(FALSE, SBC_FS26_M_DEVICE_ID_ADDR, &deviceId)) { spiOk = FALSE; }
    if (E_OK != SBC_ReadRegister(FALSE, SBC_FS26_M_PROG_ID_ADDR, &progId))     { spiOk = FALSE; }
    if (E_OK != SBC_ReadRegister(TRUE, SBC_FS26_FS_STATES_ADDR, &fsStates))    { spiOk = FALSE; }
    if (E_OK != SBC_ReadRegister(TRUE, SBC_FS26_FS_GRL_FLAGS_ADDR, &grlFlags)) { spiOk = FALSE; }
    if (E_OK != SBC_ReadRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &safeIos1)) { spiOk = FALSE; }
    if (E_OK != SBC_ReadRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, &ovuvStatus)) { spiOk = FALSE; }
    if (E_OK != SBC_ReadRegister(FALSE, SBC_FS26_M_TSD_FLG_ADDR, &tsdFlags))   { spiOk = FALSE; }

    (void)CLI_Printf("SBC module: %s, init=%s, RSTB reset=%s, events=%lu\r\n",
                     SbcCli_ModuleName(status.state),
                     (TRUE == status.initComplete) ? "done" : "no",
                     (TRUE == status.resetCauseRstb) ? "yes" : "no",
                     (unsigned long)status.eventCount);

    (void)CLI_Printf("Last event: %s (0x%04X)\r\n",
                     SBC_GetEventName(status.lastEvent),
                     (unsigned int)status.lastDetail);

    (void)CLI_Printf("FS26      : dev=0x%04X prog=0x%04X state=%s(0x%02X)\r\n",
                     (unsigned int)deviceId, (unsigned int)progId,
                     SbcCli_FsStateName(fsStates),
                     (unsigned int)(fsStates & (uint16)SBC_FS26_FS_FS_STATES_MASK));

    (void)CLI_Printf("Counters  : FLT_ERR_CNT=%u SPI_ERR=%lu token=0x%04X\r\n",
                     (unsigned int)status.faultErrCounter,
                     (unsigned long)status.spiErrorCount,
                     (unsigned int)SbcFs26_GetWatchdogToken());

    (void)CLI_Printf("GRL flags : 0x%04X BIST=%s OVUV=%s IO=%s WD=%s COM=%s\r\n",
                     (unsigned int)grlFlags,
                     SbcCli_Ok(0U == (grlFlags & SBC_FS26_FS_FS_BIST_G_MASK)),
                     SbcCli_Ok(0U == (grlFlags & SBC_FS26_FS_FS_REG_OVUV_G_MASK)),
                     SbcCli_Ok(0U == (grlFlags & SBC_FS26_FS_FS_IO_G_MASK)),
                     SbcCli_Ok(0U == (grlFlags & SBC_FS26_FS_FS_WD_G_MASK)),
                     SbcCli_Ok(0U == (grlFlags & SBC_FS26_FS_FS_COM_G_MASK)));

    (void)CLI_Printf("Safe IO   : RSTB req=%u diag=%u event=%u | FS0B req=%u sns=%s diag=%u\r\n",
                     (unsigned int)((safeIos1 & SBC_FS26_FS_RSTB_REQ_MASK) ? 1U : 0U),
                     (unsigned int)((safeIos1 & SBC_FS26_FS_RSTB_DIAG_MASK) ? 1U : 0U),
                     (unsigned int)((safeIos1 & SBC_FS26_FS_RSTB_EVENT_MASK) ? 1U : 0U),
                     (unsigned int)((safeIos1 & SBC_FS26_FS_FS0B_REQ_MASK) ? 1U : 0U),
                     SbcCli_Level((uint16)(safeIos1 & SBC_FS26_FS_FS0B_SNS_MASK)),
                     (unsigned int)((safeIos1 & SBC_FS26_FS_FS0B_DIAG_MASK) ? 1U : 0U));

    (void)CLI_Printf("Rails/temp: OVUV=0x%04X TSD=0x%02X\r\n",
                     (unsigned int)ovuvStatus, (unsigned int)(tsdFlags & SBC_FS26_M_TSD_ALL_MASK));

    if (TRUE != spiOk)
    {
        (void)CLI_Printf("Note      : one or more SPI reads failed (CRC/timeout).\r\n");
    }
}

static void SbcCli_Diag(void)
{
    uint16 diag1 = 0U;
    uint16 diag2 = 0U;
    uint16 grlFlags = 0U;
    uint16 safeIos1 = 0U;

    if ((E_OK != SBC_ReadRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, &diag1)) ||
        (E_OK != SBC_ReadRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY2_ADDR, &diag2)) ||
        (E_OK != SBC_ReadRegister(TRUE, SBC_FS26_FS_GRL_FLAGS_ADDR, &grlFlags)) ||
        (E_OK != SBC_ReadRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &safeIos1)))
    {
        (void)CLI_Printf("SBC diag read failed (CRC/timeout).\r\n");
        return;
    }

    (void)CLI_Printf("DIAG1 0x%04X: LBIST=%s ABIST1=%s ABIST2=%s\r\n",
                     (unsigned int)diag1,
                     SbcCli_LbistName(diag1),
                     SbcCli_Ok(0U != (diag1 & SBC_FS26_FS_ABIST1_PASS_MASK)),
                     SbcCli_Abist2Name(diag1));

    (void)CLI_Printf("  SPI CRC=%s REQ=%s CLK=%s | OSC drift=%s\r\n",
                     SbcCli_Ok(0U == (diag1 & SBC_FS26_FS_SPI_FS_CRC_MASK)),
                     SbcCli_Ok(0U == (diag1 & SBC_FS26_FS_SPI_FS_REQ_MASK)),
                     SbcCli_Ok(0U == (diag1 & SBC_FS26_FS_SPI_FS_CLK_MASK)),
                     SbcCli_Ok(0U == (diag1 & SBC_FS26_FS_FS_OSC_DRIFT_MASK)));

    (void)CLI_Printf("  WD timing=%s data=%s\r\n",
                     SbcCli_Ok(0U == (diag1 & SBC_FS26_FS_BAD_WD_TIMING_MASK)),
                     SbcCli_Ok(0U == (diag1 & SBC_FS26_FS_BAD_WD_DATA_MASK)));

    (void)CLI_Printf("DIAG2 0x%04X: FCCU12=%s FCCU1=%s FCCU2=%s ERRMON=%s\r\n",
                     (unsigned int)diag2,
                     SbcCli_Ok(0U == (diag2 & SBC_FS26_FS_FCCU12_MASK)),
                     SbcCli_Ok(0U == (diag2 & SBC_FS26_FS_FCCU1_MASK)),
                     SbcCli_Ok(0U == (diag2 & SBC_FS26_FS_FCCU2_MASK)),
                     SbcCli_Ok(0U == (diag2 & SBC_FS26_FS_ERRMON_MASK)));

    (void)CLI_Printf("  FCCU1_RT=%u FCCU2_RT=%u ERRMON pin=%u ack=%s\r\n",
                     (unsigned int)((diag2 & SBC_FS26_FS_FCCU1_RT_MASK) ? 1U : 0U),
                     (unsigned int)((diag2 & SBC_FS26_FS_FCCU2_RT_MASK) ? 1U : 0U),
                     (unsigned int)((diag2 & SBC_FS26_FS_ERRMON_PIN_STATUS_MASK) ? 1U : 0U),
                     SbcCli_Ok(0U == (diag2 & SBC_FS26_FS_ERRMON_ACK_MASK)));

    (void)CLI_Printf("GRL   0x%04X: BIST=%s OVUV=%s IO=%s WD=%s COM=%s\r\n",
                     (unsigned int)grlFlags,
                     SbcCli_Ok(0U == (grlFlags & SBC_FS26_FS_FS_BIST_G_MASK)),
                     SbcCli_Ok(0U == (grlFlags & SBC_FS26_FS_FS_REG_OVUV_G_MASK)),
                     SbcCli_Ok(0U == (grlFlags & SBC_FS26_FS_FS_IO_G_MASK)),
                     SbcCli_Ok(0U == (grlFlags & SBC_FS26_FS_FS_WD_G_MASK)),
                     SbcCli_Ok(0U == (grlFlags & SBC_FS26_FS_FS_COM_G_MASK)));

    (void)CLI_Printf("SAFE  0x%04X: RSTB req=%u diag=%u event=%u | FS0B req=%u sns=%s diag=%u\r\n",
                     (unsigned int)safeIos1,
                     (unsigned int)((safeIos1 & SBC_FS26_FS_RSTB_REQ_MASK) ? 1U : 0U),
                     (unsigned int)((safeIos1 & SBC_FS26_FS_RSTB_DIAG_MASK) ? 1U : 0U),
                     (unsigned int)((safeIos1 & SBC_FS26_FS_RSTB_EVENT_MASK) ? 1U : 0U),
                     (unsigned int)((safeIos1 & SBC_FS26_FS_FS0B_REQ_MASK) ? 1U : 0U),
                     SbcCli_Level((uint16)(safeIos1 & SBC_FS26_FS_FS0B_SNS_MASK)),
                     (unsigned int)((safeIos1 & SBC_FS26_FS_FS0B_DIAG_MASK) ? 1U : 0U));
}

static void SbcCli_Fccu(void)
{
    uint16 safeInputs = 0U;
    uint16 diag2 = 0U;
    uint16 cfg;
    uint16 pol;
    uint16 filter;

    if ((E_OK != SBC_ReadRegister(TRUE, SBC_FS26_FS_I_SAFE_INPUTS_ADDR, &safeInputs)) ||
        (E_OK != SBC_ReadRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY2_ADDR, &diag2)))
    {
        (void)CLI_Printf("SBC FCCU read failed (CRC/timeout).\r\n");
        return;
    }

    cfg = (uint16)((safeInputs & SBC_FS26_FS_FCCU_CFG_MASK) >> SBC_FS26_FS_FCCU_CFG_SHIFT);
    pol = (uint16)((safeInputs & SBC_FS26_FS_FCCU12_FLT_POL_MASK) >> SBC_FS26_FS_FCCU12_FLT_POL_SHIFT);
    filter = (uint16)(safeInputs & SBC_FS26_FS_FCCU12_FILT_MASK);

    (void)CLI_Printf("MCU side : %s, config check=%s\r\n",
                     (STD_ON == SBC_CFG_FCCU_ENABLE) ? "enabled" : "disabled (SBC_CFG_FCCU_ENABLE)",
                     SbcCli_Ok(E_OK == SBC_Fccu_CheckConfig()));

    (void)CLI_Printf("FS26 CFG : I_SAFE_INPUTS=0x%04X FCCU_CFG=%s\r\n",
                     (unsigned int)safeInputs, SbcCli_FccuCfgName(cfg));

    (void)CLI_Printf("  FCCU12 %s, reaction=%s, filter=%s\r\n",
                     SbcCli_FccuPolName(pol),
                     (0U != (safeInputs & SBC_FS26_FS_FCCU12_FS_REACTION_MASK)) ? "RSTB+FS0B" : "FS0B",
                     SbcCli_FccuFilterName(filter));

    (void)CLI_Printf("FS26 DIAG: 0x%04X FCCU12=%s FCCU1=%s FCCU2=%s\r\n",
                     (unsigned int)diag2,
                     SbcCli_Ok(0U == (diag2 & SBC_FS26_FS_FCCU12_MASK)),
                     SbcCli_Ok(0U == (diag2 & SBC_FS26_FS_FCCU1_MASK)),
                     SbcCli_Ok(0U == (diag2 & SBC_FS26_FS_FCCU2_MASK)));
}

static void SbcCli_Dump(void)
{
    uint16 value = 0U;
    uint16 idx;
    uint16 count = (uint16)(sizeof(SbcCli_DumpList) / sizeof(SbcCli_DumpList[0]));

    for (idx = 0U; idx < count; idx++)
    {
        if (E_OK == SBC_ReadRegister(SbcCli_DumpList[idx].isFailSafe,
                                     SbcCli_DumpList[idx].address, &value))
        {
            (void)CLI_Printf("  %c[%02X] %-18s 0x%04X\r\n",
                             (TRUE == SbcCli_DumpList[idx].isFailSafe) ? 'F' : 'M',
                             (unsigned int)SbcCli_DumpList[idx].address,
                             SbcCli_DumpList[idx].name,
                             (unsigned int)value);
        }
        else
        {
            (void)CLI_Printf("  %c[%02X] %-18s read failed\r\n",
                             (TRUE == SbcCli_DumpList[idx].isFailSafe) ? 'F' : 'M',
                             (unsigned int)SbcCli_DumpList[idx].address,
                             SbcCli_DumpList[idx].name);
        }
    }
}

static void SbcCli_Reg(const char *argStr)
{
    char acBank[SBC_CLI_ARG_MAX];
    char acAddr[SBC_CLI_ARG_MAX];
    boolean isFailSafe = FALSE;
    uint32 address = 0U;
    uint16 value = 0U;

    if ((FALSE == SbcCli_ArgGet(argStr, 1U, acBank, (uint16)SBC_CLI_ARG_MAX)) ||
        (FALSE == SbcCli_ArgGet(argStr, 2U, acAddr, (uint16)SBC_CLI_ARG_MAX)) ||
        (FALSE == SbcCli_ParseBank(acBank, &isFailSafe)) ||
        (FALSE == SbcCli_ParseHex(acAddr, &address)) ||
        (address > 0x1FU))
    {
        (void)CLI_Printf("Usage: sbc reg <m|f> <adr>   (hex address)\r\n");
        return;
    }

    if (E_OK == SBC_ReadRegister(isFailSafe, (uint8)address, &value))
    {
        (void)CLI_Printf("%c[0x%02X] = 0x%04X  (raw frame 0x%08lX)\r\n",
                         (TRUE == isFailSafe) ? 'F' : 'M',
                         (unsigned int)address,
                         (unsigned int)value,
                         (unsigned long)SbcFs26_GetLastResponse());
    }
    else
    {
        (void)CLI_Printf("%c[0x%02X] read failed (CRC/timeout)\r\n",
                         (TRUE == isFailSafe) ? 'F' : 'M', (unsigned int)address);
    }
}

static void SbcCli_Write(const char *argStr)
{
    char acBank[SBC_CLI_ARG_MAX];
    char acAddr[SBC_CLI_ARG_MAX];
    char acValue[SBC_CLI_ARG_MAX];
    char acConfirm[SBC_CLI_ARG_MAX];
    boolean isFailSafe = FALSE;
    uint32 address = 0U;
    uint32 value = 0U;

    if ((FALSE == SbcCli_ArgGet(argStr, 1U, acBank, (uint16)SBC_CLI_ARG_MAX)) ||
        (FALSE == SbcCli_ArgGet(argStr, 2U, acAddr, (uint16)SBC_CLI_ARG_MAX)) ||
        (FALSE == SbcCli_ArgGet(argStr, 3U, acValue, (uint16)SBC_CLI_ARG_MAX)) ||
        (FALSE == SbcCli_ParseBank(acBank, &isFailSafe)) ||
        (FALSE == SbcCli_ParseHex(acAddr, &address)) ||
        (FALSE == SbcCli_ParseHex(acValue, &value)) ||
        (address > 0x1FU))
    {
        (void)CLI_Printf("Usage: sbc write <m|f> <adr> <val> now   (hex, 0x optional)\r\n");
        return;
    }

    /* Two step action: the first call only explains the risk, the second one writes. */
    if ((FALSE == SbcCli_ArgGet(argStr, 4U, acConfirm, (uint16)SBC_CLI_ARG_MAX)) ||
        (FALSE == SbcCli_Equal(acConfirm, "now")))
    {
        (void)CLI_Printf("Caution: a direct write can assert FS0B/RSTB or break the watchdog.\r\n");
        (void)CLI_Printf("Append 'now' to execute: sbc write <m|f> <adr> <val> now\r\n");
        return;
    }

    (void)CLI_Printf("Writing %c[0x%02X] = 0x%04X ... ",
                     (TRUE == isFailSafe) ? 'F' : 'M',
                     (unsigned int)address, (unsigned int)value);

    if (E_OK == SBC_WriteRegister(isFailSafe, (uint8)address, (uint16)value))
    {
        (void)CLI_Printf("OK\r\n");
    }
    else
    {
        (void)CLI_Printf("rejected by the FS26 (INIT_FS only or CRC error)\r\n");
    }
}

static void SbcCli_Wd(void)
{
    (void)CLI_Printf("Watchdog : challenger, refresh every %u ms, window %u ms, recovery %u ms\r\n",
                     (unsigned int)SBC_CFG_WD_REFRESH_MS,
                     (unsigned int)SBC_CFG_WD_PERIOD_MS,
                     (unsigned int)SBC_CFG_WD_RECOVERY_MS);

    (void)CLI_Printf("Token    : 0x%04X -> next answer 0x%04X\r\n",
                     (unsigned int)SbcFs26_GetWatchdogToken(),
                     (unsigned int)SbcFs26_GetWatchdogAnswer());

    (void)CLI_Printf("Note     : the 10 ms task refreshes automatically; a manual FS_WD_ANSWER\r\n");
    (void)CLI_Printf("           write outside the open window is counted as a bad refresh.\r\n");
}

static void SbcCli_Rails(void)
{
    uint16 status = 0U;

    if (E_OK != SBC_ReadRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, &status))
    {
        (void)CLI_Printf("Voltage monitor read failed (CRC/timeout).\r\n");
        return;
    }

    (void)CLI_Printf("OVUV status: 0x%04X (%s)\r\n",
                     (unsigned int)status,
                     (0U == status) ? "no rail flag" : "rail flag latched, see SSR-SbcMon-014");
}

static void SbcCli_Temp(void)
{
    uint16 tsdFlags = 0U;

    if (E_OK != SBC_ReadRegister(FALSE, SBC_FS26_M_TSD_FLG_ADDR, &tsdFlags))
    {
        (void)CLI_Printf("SBC temperature read failed (CRC/timeout).\r\n");
        return;
    }

    tsdFlags = (uint16)(tsdFlags & SBC_FS26_M_TSD_ALL_MASK);

    (void)CLI_Printf("TSD flags  : 0x%02X", (unsigned int)tsdFlags);

    if (0U == tsdFlags)
    {
        (void)CLI_Printf(" (ok)");
    }
    else
    {
        if (0U != (tsdFlags & SBC_FS26_M_LDO1TSD_I_MASK))  { (void)CLI_Printf(" LDO1");  }
        if (0U != (tsdFlags & SBC_FS26_M_LDO2TSD_I_MASK))  { (void)CLI_Printf(" LDO2");  }
        if (0U != (tsdFlags & SBC_FS26_M_CORETSD_I_MASK))  { (void)CLI_Printf(" CORE");  }
        if (0U != (tsdFlags & SBC_FS26_M_TRK1TSD_I_MASK))  { (void)CLI_Printf(" TRK1");  }
        if (0U != (tsdFlags & SBC_FS26_M_TRK2TSD_I_MASK))  { (void)CLI_Printf(" TRK2");  }
        if (0U != (tsdFlags & SBC_FS26_M_VPRETSD_I_MASK))  { (void)CLI_Printf(" VPRE");  }
        if (0U != (tsdFlags & SBC_FS26_M_GPIO1TSD_I_MASK)) { (void)CLI_Printf(" GPIO1"); }
        (void)CLI_Printf(" over-temperature");
    }
    (void)CLI_Printf("\r\n");
}

/*==================================================================================================
*                                        GLOBAL FUNCTIONS
==================================================================================================*/
void SBC_CliHandler(const char *argStr)
{
    char acCmd[SBC_CLI_ARG_MAX];

    if (FALSE == SbcCli_ArgGet(argStr, 0U, acCmd, (uint16)SBC_CLI_ARG_MAX))
    {
        SbcCli_Usage();
        return;
    }

    if (TRUE == SbcCli_Equal(acCmd, "status"))
    {
        SbcCli_Status();
    }
    else if (TRUE == SbcCli_Equal(acCmd, "diag"))
    {
        SbcCli_Diag();
    }
    else if (TRUE == SbcCli_Equal(acCmd, "fccu"))
    {
        SbcCli_Fccu();
    }
    else if (TRUE == SbcCli_Equal(acCmd, "dump"))
    {
        SbcCli_Dump();
    }
    else if ((TRUE == SbcCli_Equal(acCmd, "reg")) || (TRUE == SbcCli_Equal(acCmd, "read")))
    {
        SbcCli_Reg(argStr);
    }
    else if ((TRUE == SbcCli_Equal(acCmd, "write")) || (TRUE == SbcCli_Equal(acCmd, "wr")))
    {
        SbcCli_Write(argStr);
    }
    else if (TRUE == SbcCli_Equal(acCmd, "wd"))
    {
        SbcCli_Wd();
    }
    else if (TRUE == SbcCli_Equal(acCmd, "rails"))
    {
        SbcCli_Rails();
    }
    else if (TRUE == SbcCli_Equal(acCmd, "temp"))
    {
        SbcCli_Temp();
    }
    else if ((TRUE == SbcCli_Equal(acCmd, "help")) || (TRUE == SbcCli_Equal(acCmd, "?")))
    {
        SbcCli_Usage();
    }
    else
    {
        (void)CLI_Printf("Unknown sbc command: %s\r\n", acCmd);
        SbcCli_Usage();
    }
}

#ifdef __cplusplus
}
#endif

/** @} */
