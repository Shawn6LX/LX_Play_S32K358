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
*   @file       cli.c
*   @brief      Command Line Interface on the asynchronous UART (DMA + FreeRTOS).
*   @author     Shawn.Liu
*   @version    V1.0
*   @date       2026-12-03
*
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                          INCLUDE FILES
==================================================================================================*/
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "cli.h"
#include "Power_Ip_MC_ME.h"
/*==================================================================================================
*                      LOCAL TYPEDEFS(STRUCTURES, UNIONS, ENUMS) OR MACROS
==================================================================================================*/

/*==================================================================================================
*                                 LOCAL CONSTANTS OR VARIABLES
==================================================================================================*/
static const char Cli_BannerMsg[] =
    "\r\n"
    "========== LX-Play CLI V1.0 ==========\r\n"
    "Type 'help' to list commands.\r\n"
    "\r\n"
    "cli> ";

static const char Cli_PromptMsg[] = "cli> ";

/* Line under edition. */
static char Cli_LineBuf[CLI_LINE_MAX + 1U];
static uint16 Cli_LineLen = 0U;
static uint16 Cli_EscSkip = 0U;

/* Output queue, filled by CLI_Printf and drained by CLI_MainFunction. */
static char Cli_TxBuf[CLI_TX_BUF_MAX];
static uint16 Cli_TxHead = 0U;
static uint16 Cli_TxTail = 0U;

static boolean Cli_IsStarted = false;
/*==================================================================================================
*                            LOCAL FUNCTION DECLARATIONS
==================================================================================================*/
static char Cli_ToLower(char ch);
static boolean Cli_TxPush(const char *pcStr, uint16 len);
static void Cli_TxDrain(void);
static void Cli_ExecLine(const char *pcLine);
static void Cli_RxChar(uint8 ch);
/*==================================================================================================
*                                         LOCAL FUNCTIONS
==================================================================================================*/
/*!
 * @brief       Convert one character to lower case.
 *
 * @param[in]   ch: Character to convert.
 * @param[out]  void
 *
 * @return      Lower case character.
 */
static char Cli_ToLower(char ch)
{
    char retCh = ch;

    if((ch >= 'A') && (ch <= 'Z'))
    {
        retCh = (char)(ch - 'A' + 'a');
    }

    return retCh;
}

/*!
 * @brief       Push a string into the CLI output queue.
 *
 * @param[in]   pcStr: String to queue.
 * @param[in]   len:   Number of characters to queue.
 * @param[out]  void
 *
 * @return      true:   Whole string queued.
 *              false:  Queue is full, the tail of the string is dropped.
 */
static boolean Cli_TxPush(const char *pcStr, uint16 len)
{
    boolean retVal = true;
    uint16 idx = 0U;
    uint16 next = 0U;

    for(idx = 0U; idx < len; idx++)
    {
        next = (uint16)((Cli_TxTail + 1U) % (uint16)CLI_TX_BUF_MAX);
        if(next == Cli_TxHead)
        {
            retVal = false;
            break;
        }

        Cli_TxBuf[Cli_TxTail] = pcStr[idx];
        Cli_TxTail = next;
    }

    return retVal;
}

/*!
 * @brief       Pop out one chunk of the output queue and hand it to the UART.
 * @details     Bounded per call, so the cyclic task is never blocked by the
 *              line speed of the console.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Cli_TxDrain(void)
{
    char acChunk[CLI_TX_CHUNK_MAX];
    uint16 num = 0U;

    while((Cli_TxHead != Cli_TxTail) && (num < (uint16)CLI_TX_CHUNK_MAX))
    {
        acChunk[num] = Cli_TxBuf[Cli_TxHead];
        num++;
        Cli_TxHead = (uint16)((Cli_TxHead + 1U) % (uint16)CLI_TX_BUF_MAX);
    }

    if(num > 0U)
    {
        (void)UART_Write((const uint8 *)acChunk, num);
    }
}

/*!
 * @brief       Split the edited line into command word and arguments, then run it.
 *
 * @param[in]   pcLine: Command line, '\0' terminated, without leading blanks.
 * @param[out]  void
 *
 * @return      void
 */
static void Cli_ExecLine(const char *pcLine)
{
    char acCmd[CLI_ARG_MAX];
    const char *pcCur = pcLine;
    const char *pcArgs = NULL_PTR;
    const Cli_CmdType *pcMatch = NULL_PTR;
    uint16 cmdLen = 0U;
    uint16 matchNum = 0U;
    uint16 idx = 0U;

    while(('\0' != *pcCur) && (' ' != *pcCur))
    {
        if(cmdLen < (uint16)(CLI_ARG_MAX - 1U))
        {
            acCmd[cmdLen] = *pcCur;
            cmdLen++;
        }
        pcCur++;
    }
    acCmd[cmdLen] = '\0';

    while(' ' == *pcCur)
    {
        pcCur++;
    }
    pcArgs = pcCur;

    if(0U == cmdLen)
    {
        return;
    }

    /* Dispatch, an unique prefix is enough to select a command. */
    while(NULL_PTR != Cli_CmdTable[idx].name)
    {
        if(true == Cli_IsPrefix(Cli_CmdTable[idx].name, acCmd))
        {
            matchNum++;
            pcMatch = &Cli_CmdTable[idx];
        }
        idx++;
    }

    if(1U == matchNum)
    {
        pcMatch->handler(pcArgs);
    }
    else if(0U == matchNum)
    {
        (void)CLI_Printf("Unknown command: %s\r\n", acCmd);
        (void)CLI_Printf("Type 'help' to list commands.\r\n");
    }
    else
    {
        (void)CLI_Printf("Available commands:\r\n");
        Cli_ListCommands(acCmd);
    }
}

/*!
 * @brief       Feed one received character into the line editor.
 * @details     The echo of the typed character is done by the UART Rx handler,
 *              so the editor only tracks the content of the line.
 *
 * @param[in]   ch: Character received from the console.
 * @param[out]  void
 *
 * @return      void
 */
static void Cli_RxChar(uint8 ch)
{
    /* ESC sequence of the arrow / function keys: "ESC [ x". */
    if(Cli_EscSkip > 0U)
    {
        Cli_EscSkip--;
        return;
    }

    if(0x1BU == ch)
    {
        Cli_EscSkip = (uint16)CLI_ESC_SKIP_NUM;
        return;
    }

    if(('\r' == ch) || ('\n' == ch))
    {
        Cli_LineBuf[Cli_LineLen] = '\0';
        (void)Cli_TxPush("\r\n", 2U);

        if(Cli_LineLen > 0U)
        {
            Cli_ExecLine(Cli_LineBuf);
            Cli_LineLen = 0U;
        }

        (void)Cli_TxPush(Cli_PromptMsg, (uint16)(sizeof(Cli_PromptMsg) - 1U));
        return;
    }

    if((0x08U == ch) || (0x7FU == ch))      /* Backspace or DEL. */
    {
        if(Cli_LineLen > 0U)
        {
            Cli_LineLen--;
        }
        return;
    }

    if(0x03U == ch)                         /* Ctrl-C, drop the line under edition. */
    {
        Cli_LineLen = 0U;
        (void)Cli_TxPush("\r\n", 2U);
        (void)Cli_TxPush(Cli_PromptMsg, (uint16)(sizeof(Cli_PromptMsg) - 1U));
        return;
    }

    if((ch < 0x20U) || (ch > 0x7EU))        /* Other control characters are not editable. */
    {
        return;
    }

    if(Cli_LineLen < (uint16)CLI_LINE_MAX)
    {
        Cli_LineBuf[Cli_LineLen] = (char)ch;
        Cli_LineLen++;
    }
}

/*==================================================================================================
*                                        GLOBAL FUNCTIONS
==================================================================================================*/

/*!
 * @brief       Case-insensitive prefix match, used to dispatch commands.
 *
 * @param[in]   pcName: Full command name from the table.
 * @param[in]   pcCmd:  Command word typed by the user.
 * @param[out]  void
 *
 * @return      true:   pcCmd is a prefix of pcName.
 *              false:  Not matched.
 */
boolean Cli_IsPrefix(const char *pcName, const char *pcCmd)
{
    boolean retVal = true;
    const char *pcNameCur = pcName;
    const char *pcCmdCur = pcCmd;

    while(('\0' != *pcCmdCur) && (true == retVal))
    {
        if(('\0' == *pcNameCur) || (Cli_ToLower(*pcNameCur) != Cli_ToLower(*pcCmdCur)))
        {
            retVal = false;
        }
        else
        {
            pcNameCur++;
            pcCmdCur++;
        }
    }

    return retVal;
}

/*!
 * @brief       Case-insensitive full match, used to check command options.
 *
 * @param[in]   pcName: Expected option name.
 * @param[in]   pcArg:  Option typed by the user.
 * @param[out]  void
 *
 * @return      true:   Complete equality.
 *              false:  Not matched.
 */
boolean Cli_IsEqual(const char *pcName, const char *pcArg)
{
    boolean retVal = true;
    const char *pcNameCur = pcName;
    const char *pcArgCur = pcArg;

    while(('\0' != *pcNameCur) && ('\0' != *pcArgCur) && (true == retVal))
    {
        if(Cli_ToLower(*pcNameCur) != Cli_ToLower(*pcArgCur))
        {
            retVal = false;
        }
        else
        {
            pcNameCur++;
            pcArgCur++;
        }
    }

    if(('\0' != *pcNameCur) || ('\0' != *pcArgCur))
    {
        retVal = false;
    }

    return retVal;
}

/*!
 * @brief       Get the Nth blank separated argument of a command line.
 *
 * @param[in]   pcArgs: Argument string, the part after the command word.
 * @param[in]   argIdx: Index of the wanted argument, 0 for the first one.
 * @param[in]   outMax: Size of the output buffer.
 * @param[out]  pcOut:  Buffer receiving the argument, always '\0' terminated.
 *
 * @return      true:   Argument found.
 *              false:  Argument missing or buffer too small.
 */
boolean Cli_ArgGet(const char *pcArgs, uint8 argIdx, char *pcOut, uint16 outMax)
{
    boolean retVal = true;
    const char *pcCur = pcArgs;
    uint8 curIdx = 0U;
    uint16 outLen = 0U;

    if((NULL_PTR == pcArgs) || (NULL_PTR == pcOut) || (outMax < 2U))
    {
        retVal = false;
    }
    else
    {
        /* Skip the leading arguments. */
        while((curIdx < argIdx) && (true == retVal))
        {
            while(' ' == *pcCur)
            {
                pcCur++;
            }

            if('\0' == *pcCur)
            {
                retVal = false;
            }
            else
            {
                while(('\0' != *pcCur) && (' ' != *pcCur))
                {
                    pcCur++;
                }

                curIdx++;
            }
        }
    }

    if(true == retVal)
    {
        while(' ' == *pcCur)
        {
            pcCur++;
        }

        while(('\0' != *pcCur) && (' ' != *pcCur) && (outLen < (uint16)(outMax - 1U)))
        {
            pcOut[outLen] = *pcCur;
            outLen++;
            pcCur++;
        }

        pcOut[outLen] = '\0';

        if(0U == outLen)
        {
            retVal = false;
        }
    }

    return retVal;
}

/*!
 * @brief       Print the command table, optionally filtered by a prefix.
 *
 * @param[in]   pcFilter: Prefix to match, NULL_PTR prints every command.
 * @param[out]  void
 *
 * @return      void
 */
void Cli_ListCommands(const char *pcFilter)
{
    uint16 idx = 0U;

    while(NULL_PTR != Cli_CmdTable[idx].name)
    {
        if((NULL_PTR == pcFilter) || (true == Cli_IsPrefix(Cli_CmdTable[idx].name, pcFilter)))
        {
            (void)CLI_Printf("  %s - %s\r\n", Cli_CmdTable[idx].name, Cli_CmdTable[idx].help);
        }
        idx++;
    }
}

/*!
 * @brief       Formatted console output, queued and sent by the UART driver.
 *
 * @param[in]   fmt: printf compatible format string.
 * @param[in]   ...: Variable arguments of the format string.
 * @param[out]  void
 *
 * @return      E_OK:       String queued.
 *              E_NOT_OK:   Queue rejected the string (output queue full).
 */
Std_ReturnType CLI_Printf(const char *fmt, ...)
{
    char acText[CLI_PRINT_MAX];
    va_list args;
    sint32 len = 0;
    Std_ReturnType retVal = E_NOT_OK;

    va_start(args, fmt);
    len = (sint32)vsnprintf(acText, sizeof(acText), fmt, args);
    va_end(args);

    if(len > 0)
    {
        if((uint32)len >= sizeof(acText))
        {
            /* Truncated by vsnprintf. */
            len = (sint32)(sizeof(acText) - 1U);
        }

        if(true == Cli_TxPush(acText, (uint16)len))
        {
            retVal = E_OK;
        }
    }

    return retVal;
}

/*!
 * @brief       Reset the CLI and print the banner.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
void CLI_Init(void)
{
    (void)memset(Cli_LineBuf, 0, sizeof(Cli_LineBuf));
    Cli_LineLen = 0U;
    Cli_EscSkip = 0U;
    Cli_TxHead = 0U;
    Cli_TxTail = 0U;
    Cli_IsRebootPending = false;
    Cli_RebootCycles = 0U;
    Cli_IsStarted = true;

    (void)Cli_TxPush(Cli_BannerMsg, (uint16)(sizeof(Cli_BannerMsg) - 1U));
}

/*!
 * @brief       MainFunction of CLI, poll the UART Rx-FIFO and the Tx queue.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
void CLI_MainFunction(void)
{
    uint8 rxData[8];
    uint16 rxLen = 0U;
    uint16 idx = 0U;

    if(false == Cli_IsStarted)
    {
        CLI_Init();
    }

    /* Deferred reset, waiting for the queued text to be sent out. */
    if(true == Cli_IsRebootPending)
    {
        if(Cli_RebootCycles > 0U)
        {
            Cli_RebootCycles--;
        }

        if(0U == Cli_RebootCycles)
        {
            /* Functional reset through the RTD power driver. */
            Power_Ip_MC_ME_SocTriggerResetEvent(POWER_IP_FUNC_RESET_MODE);
            return;
        }
    }

    /* Console output first, it keeps the echo of the input in order. */
    Cli_TxDrain();

    do
    {
        rxLen = UART_Read(rxData, (uint16)sizeof(rxData));
        for(idx = 0U; idx < rxLen; idx++)
        {
            Cli_RxChar(rxData[idx]);
        }
    } while (rxLen > 0U);
}

#ifdef __cplusplus
}
#endif

/** @} */
