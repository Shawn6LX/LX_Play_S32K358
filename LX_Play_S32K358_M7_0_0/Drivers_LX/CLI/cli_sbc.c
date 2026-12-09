/*==================================================================================================
*   Project              : LX_Play_S32K358
*   Platform             : Cortex-M7
*   Board                : FRDM-A-S32K358
*   Peripheral           : SBC, OpenSDA, J-Tag, Buttons, LED, SD Card, Type-C USB...
*
*   Toolchain            : S32 Design Studio 3.6.10
*   RTD Version          : S32K3_RTD_7_0_0_QLP03_D2512
*   SW  Version          : V0.0.1
==================================================================================================*/
/**
*   @file       cli_sbc.c
*   @brief      CLI commands that prove the LPSPI0 path and the FS26 behaviour.
*   @author     Shawn.Liu
*   @version    V1.0
*   @date       2026-12-09
*
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                          INCLUDE FILES
==================================================================================================*/
#include "cli.h"
#include "sbc.h"
#include "CDD_Sbc_fs26.h"
#include "CDD_Sbc_fs26_PBcfg.h"
/*==================================================================================================
*                                 LOCAL CONSTANTS OR VARIABLES
==================================================================================================*/
/*==================================================================================================
*                            LOCAL FUNCTION DECLARATIONS
==================================================================================================*/
static void Cli_SbcUsage(void);
static boolean Cli_SbcHex(const char *pcStr, uint32 *pValue);
static const char *Cli_SbcErrName(Sbc_StatusType eStatus);
static const char *Cli_SbcStateName(uint8 u8States);
static void Cli_SbcShowWord(const char *pcName, uint8 u8Addr, const Sbc_FrameType *pRx, Sbc_StatusType eStatus);
/*==================================================================================================
*                                         LOCAL FUNCTIONS
==================================================================================================*/
static void Cli_SbcUsage(void)
{
    (void)CLI_Printf("Usage: sbc <cmd>\r\n");
    (void)CLI_Printf("  boot          boot time probe result\r\n");
    (void)CLI_Printf("  raw           bare 4 byte frame, line check\r\n");
    (void)CLI_Printf("  id            main 0x00 M_DEVICEID\r\n");
    (void)CLI_Printf("  st            FS 0x57 / FS 0x40 / main 0x0B\r\n");
    (void)CLI_Printf("  rd <addr>     read, addr hex, 0x40..0x7F is fail-safe\r\n");
    (void)CLI_Printf("  wr <addr> <v> write, both hex\r\n");
    (void)CLI_Printf("  stat          transfer statistics\r\n");
    (void)CLI_Printf("  cdd           run Sbc_fs26_Init (starts the watchdog)\r\n");
    (void)CLI_Printf("  wd | fec | rel watchdog refresh / fault counter / FS0B\r\n");
}

static boolean Cli_SbcHex(const char *pcStr, uint32 *pValue)
{
    uint32 u32Value = 0U;
    uint8 u8Digits = 0U;
    uint8 u8Digit = 0U;
    boolean bOk = true;

    if ((NULL_PTR == pcStr) || (NULL_PTR == pValue))
    {
        return false;
    }

    while(('\0' != *pcStr) && (true == bOk))
    {
        if((*pcStr >= '0') && (*pcStr <= '9'))
        {
            u8Digit = (uint8)(*pcStr - '0');
        }
        else if((*pcStr >= 'a') && (*pcStr <= 'f'))
        {
            u8Digit = (uint8)(*pcStr - 'a' + 10);
        }
        else if((*pcStr >= 'A') && (*pcStr <= 'F'))
        {
            u8Digit = (uint8)(*pcStr - 'A' + 10);
        }
        else
        {
            bOk = false;
        }

        if(true == bOk)
        {
            u32Value = (u32Value << 4U) | (uint32)u8Digit;
            u8Digits++;
            bOk = (u8Digits <= 8U) ? true : false;
            pcStr++;
        }
    }

    if((true == bOk) && (u8Digits > 0U))
    {
        *pValue = u32Value;
    }
    else
    {
        bOk = false;
    }

    return bOk;
}

static const char *Cli_SbcErrName(Sbc_StatusType eStatus)
{
    const char *pcName = "PARAM";

    switch(eStatus)
    {
        case SBC_OK:    pcName = "OK";       break;
        case SBC_E_SPI: pcName = "SPI_ERR";  break;
        case SBC_E_CRC: pcName = "CRC_ERR";  break;
        default:        pcName = "PARAM";    break;
    }

    return pcName;
}

static const char *Cli_SbcStateName(uint8 u8States)
{
    const char *pcName = "RESERVED";

    switch((uint8)(u8States & 0x1FU))
    {
        case 0x08U: pcName = "RSTB";        break;
        case 0x09U: pcName = "INIT_FS";     break;
        case 0x0AU: pcName = "FS0B_ASSERT"; break;
        case 0x0BU: pcName = "NORMAL";      break;
        default:    pcName = "RESERVED";    break;
    }

    return pcName;
}

static void Cli_SbcShowWord(const char *pcName, uint8 u8Addr, const Sbc_FrameType *pRx, Sbc_StatusType eStatus)
{
    if(SBC_OK != eStatus)
    {
        (void)CLI_Printf("  %-12s [0x%02X] %s\r\n", pcName, u8Addr, Cli_SbcErrName(eStatus));
    }
    else
    {
        (void)CLI_Printf("  %-12s [0x%02X] = 0x%04X  st=0x%02X\r\n",
                         pcName, u8Addr, pRx->u16Data, pRx->u8Status);
    }
}
/*==================================================================================================
*                                        GLOBAL FUNCTIONS
==================================================================================================*/
void Cli_Cmd_Sbc(const char *argStr)
{
    char acSub[CLI_ARG_MAX];
    char acArg1[CLI_ARG_MAX];
    char acArg2[CLI_ARG_MAX];
    uint32 u32Addr = 0U;
    uint32 u32Val = 0U;
    uint8 au8Tx[SBC_FRAME_SIZE_U8];
    uint8 au8Rx[SBC_FRAME_SIZE_U8];
    uint8 u8Idx = 0U;
    Sbc_FrameType xFrame;
    Sbc_StatusType eStatus = SBC_E_PARAM;

    if(false == Cli_ArgGet(argStr, 0U, acSub, (uint16)CLI_ARG_MAX))
    {
        (void)CLI_Printf("SBC boot probe: %s\r\n", Cli_SbcErrName((Sbc_StatusType)Sysctrl_Sbc_GetProbeStatus()));
        Cli_SbcUsage();
        return;
    }

    if(true == Cli_IsPrefix("boot", acSub))
    {
        (void)CLI_Printf("SBC boot probe: %s\r\n", Cli_SbcErrName((Sbc_StatusType)Sysctrl_Sbc_GetProbeStatus()));
    }
    else if(true == Cli_IsPrefix("raw", acSub))
    {
        for(u8Idx = 0U; u8Idx < SBC_FRAME_SIZE_U8; u8Idx++)
        {
            au8Tx[u8Idx] = 0U;
            au8Rx[u8Idx] = 0U;
        }
        eStatus = Sbc_RawTransfer(au8Tx, au8Rx);
        (void)CLI_Printf("  TX %02X %02X %02X %02X -> %s\r\n",
                         au8Tx[0], au8Tx[1], au8Tx[2], au8Tx[3], Cli_SbcErrName(eStatus));
        (void)CLI_Printf("  RX %02X %02X %02X %02X\r\n",
                         au8Rx[0], au8Rx[1], au8Rx[2], au8Rx[3]);
        if(SBC_OK == eStatus)
        {
            if((0x00U == au8Rx[0]) && (0x00U == au8Rx[1]) && (0x00U == au8Rx[2]) && (0x00U == au8Rx[3]))
            {
                (void)CLI_Printf("  MISO stuck at 0: no answer, check CS / SCLK / MISO\r\n");
            }
            else if((0xFFU == au8Rx[0]) && (0xFFU == au8Rx[1]) && (0xFFU == au8Rx[2]) && (0xFFU == au8Rx[3]))
            {
                (void)CLI_Printf("  MISO stuck at 1: line floating or SBC unpowered\r\n");
            }
            else
            {
                (void)CLI_Printf("  device drives MISO, line looks alive\r\n");
            }
        }
    }
    else if(true == Cli_IsPrefix("id", acSub))
    {
        eStatus = Sbc_Read(FALSE, SBC_ADDR_REG(SBC_REG_MAIN_DEVICEID), &xFrame);
        Cli_SbcShowWord("M_DEVICEID", SBC_REG_MAIN_DEVICEID, &xFrame, eStatus);
        if(SBC_OK == eStatus)
        {
            (void)CLI_Printf("  DEV_ID=%u (expect %u) FAM_ID=%u METAL_REV=%u\r\n",
                             (unsigned)(xFrame.u16Data & 0x3FU),
                             (unsigned)SBC_DEV_ID_FS2613D,
                             (unsigned)((xFrame.u16Data >> 6U) & 0x0FU),
                             (unsigned)((xFrame.u16Data >> 10U) & 0x07U));
        }
    }
    else if(true == Cli_IsPrefix("stat", acSub))
    {
        uint32 u32Xfer = 0U;
        uint32 u32SpiErr = 0U;
        uint32 u32CrcErr = 0U;

        Sbc_GetStats(&u32Xfer, &u32SpiErr, &u32CrcErr);
        (void)CLI_Printf("  frames=%lu spi_err=%lu crc_err=%lu\r\n",
                         (unsigned long)u32Xfer, (unsigned long)u32SpiErr, (unsigned long)u32CrcErr);
    }
    else if(true == Cli_IsPrefix("st", acSub))
    {
        eStatus = Sbc_Read(TRUE, SBC_ADDR_REG(SBC_REG_FS_STATES), &xFrame);
        Cli_SbcShowWord("FS_STATES", SBC_REG_FS_STATES, &xFrame, eStatus);
        if(SBC_OK == eStatus)
        {
            (void)CLI_Printf("  state = %s\r\n", Cli_SbcStateName((uint8)xFrame.u16Data));
        }

        eStatus = Sbc_Read(TRUE, SBC_ADDR_REG(SBC_REG_FS_GRL_FLAGS), &xFrame);
        Cli_SbcShowWord("FS_GRL_FLAGS", SBC_REG_FS_GRL_FLAGS, &xFrame, eStatus);

        eStatus = Sbc_Read(FALSE, SBC_ADDR_REG(SBC_REG_MAIN_COM_FLG), &xFrame);
        Cli_SbcShowWord("M_COM_FLG", SBC_REG_MAIN_COM_FLG, &xFrame, eStatus);
        if(SBC_OK == eStatus)
        {
            (void)CLI_Printf("  CRC_I=%u CLK_I=%u REQ_I=%u\r\n",
                             (unsigned)((xFrame.u16Data >> 2U) & 0x01U),
                             (unsigned)((xFrame.u16Data >> 1U) & 0x01U),
                             (unsigned)(xFrame.u16Data & 0x01U));
        }
    }
    else if((true == Cli_IsPrefix("rd", acSub)) || (true == Cli_IsPrefix("read", acSub)))
    {
        if((false == Cli_ArgGet(argStr, 1U, acArg1, (uint16)CLI_ARG_MAX)) ||
           (false == Cli_SbcHex(acArg1, &u32Addr)) || (u32Addr > 0x7FU))
        {
            (void)CLI_Printf("Usage: sbc rd <addr>, addr hex 00..7F\r\n");
            return;
        }
        eStatus = Sbc_Read(SBC_ADDR_IS_FAILSAFE(u32Addr), SBC_ADDR_REG(u32Addr), &xFrame);
        Cli_SbcShowWord("REG", (uint8)u32Addr, &xFrame, eStatus);
    }
    else if((true == Cli_IsPrefix("wr", acSub)) || (true == Cli_IsPrefix("write", acSub)))
    {
        if((false == Cli_ArgGet(argStr, 1U, acArg1, (uint16)CLI_ARG_MAX)) ||
           (false == Cli_ArgGet(argStr, 2U, acArg2, (uint16)CLI_ARG_MAX)) ||
           (false == Cli_SbcHex(acArg1, &u32Addr)) || (false == Cli_SbcHex(acArg2, &u32Val)) ||
           (u32Addr > 0x7FU) || (u32Val > 0xFFFFU))
        {
            (void)CLI_Printf("Usage: sbc wr <addr> <data>, both hex\r\n");
            return;
        }
        eStatus = Sbc_Write(SBC_ADDR_IS_FAILSAFE(u32Addr), SBC_ADDR_REG(u32Addr), (uint16)u32Val);
        (void)CLI_Printf("  WRITE [0x%02X] = 0x%04X -> %s\r\n",
                         (unsigned)u32Addr, (unsigned)u32Val, Cli_SbcErrName(eStatus));
    }
    else if(true == Cli_IsPrefix("cdd", acSub))
    {
        Std_ReturnType eRet = (Std_ReturnType)E_NOT_OK;

        (void)CLI_Printf("  Sbc_fs26_Init ... (watchdog starts, 3 ms window)\r\n");
        eRet = Sbc_fs26_Init(&Sbc_fs26_xConfig);
        (void)CLI_Printf("  Sbc_fs26_Init -> %s\r\n",
                         ((Std_ReturnType)E_OK == eRet) ? "E_OK" : "E_NOT_OK");
        if((Std_ReturnType)E_OK == eRet)
        {
            (void)CLI_Printf("  keep it alive: 1 ms task calling sbc wd\r\n");
        }
    }
    else if(true == Cli_IsPrefix("wd", acSub))
    {
        Std_ReturnType eRet = Sbc_fs26_WdRefresh();

        (void)CLI_Printf("  Sbc_fs26_WdRefresh -> %u\r\n", (unsigned)eRet);
    }
    else if(true == Cli_IsPrefix("fec", acSub))
    {
        uint8 u8Fec = 0U;
        Std_ReturnType eRet = Sbc_fs26_GetFaultErrorCounterValue(&u8Fec);

        (void)CLI_Printf("  GetFaultErrorCounter -> %u, value=%u\r\n", (unsigned)eRet, (unsigned)u8Fec);
    }
    else if(true == Cli_IsPrefix("rel", acSub))
    {
        Std_ReturnType eRet = Sbc_fs26_FsxbRelease(SBC_FS26_FS_FS0B);

        (void)CLI_Printf("  FsxbRelease(FS0B) -> %u\r\n", (unsigned)eRet);
    }
    else
    {
        (void)CLI_Printf("Unknown sbc command: %s\r\n", acSub);
        Cli_SbcUsage();
    }
}

#ifdef __cplusplus
}
#endif

/** @} */
