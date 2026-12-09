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
*   @file       cli.h
*   @brief      Command Line Interface built on the asynchronous UART.
*   @author     Shawn.Liu
*   @version    V1.0
*   @date       2026-12-03
*
*   @{
*/

#ifndef  __CLI_H
#define  __CLI_H

#ifdef __cplusplus
extern "C" {
#endif
/*==================================================================================================
*                                         INCLUDE FILES
==================================================================================================*/
#include "Global_Cfg.h"
/*==================================================================================================
*                              TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
/*!
 * @brief   One entry of the CLI command table.
 */
typedef struct
{
    const char *name;                           /* Command name typed by the user. */
    const char *help;                           /* One line help shown by "help". */
    void (*handler)(const char *argStr);        /* Command body, argStr is the raw argument string. */
} Cli_CmdType;

enum
{
    CLI_LINE_MAX            = 64U,      /* Max characters kept for one command line. */
    CLI_ARG_MAX             = 16U,      /* Max characters kept for one command argument. */
    CLI_PRINT_MAX           = 128U,     /* Max characters of one formatted output. */
    CLI_TX_BUF_MAX          = 256U,     /* Size of the output queue, keeps one page of text. */
    CLI_TX_CHUNK_MAX        = 32U,      /* Max bytes pushed to the UART Tx-FIFO in one cycle. */
    CLI_ESC_SKIP_NUM        = 2U,       /* ESC sequence "ESC [ x": the two bytes after ESC are dropped. */
    CLI_REBOOT_DELAY_CYCLES = 20U       /* Cycles waited before reset, so the queued text is flushed. */
};

/*==================================================================================================
*                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
extern boolean Cli_IsRebootPending;
extern uint16 Cli_RebootCycles;
extern const Cli_CmdType Cli_CmdTable[];
/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/
boolean Cli_IsPrefix(const char *pcName, const char *pcCmd);
boolean Cli_IsEqual(const char *pcName, const char *pcArg);
boolean Cli_ArgGet(const char *pcArgs, uint8 argIdx, char *pcOut, uint16 outMax);
void Cli_ListCommands(const char *pcFilter);

/*!
 * @brief       Command "sbc": FS26 debug over LPSPI0, see cli_sbc.c.
 *
 * @param[in]   argStr: Raw argument string.
 * @param[out]  void
 *
 * @return      void
 */
void Cli_Cmd_Sbc(const char *argStr);

/*!
 * @brief       Reset the CLI and print the banner.
 * @details     Called once before the scheduler starts; CLI_MainFunction()
 *              calls it automatically if the application skips it.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
void CLI_Init(void);

/*!
 * @brief       MainFunction of CLI, poll the UART Rx-FIFO and the Tx queue.
 * @details     Non-blocking, designed to be called from a cyclic task (10 ms).
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
void CLI_MainFunction(void);

/*!
 * @brief       Formatted console output, queued and sent by the UART driver.
 * @details     Task context only, never blocks on the UART hardware.
 *
 * @param[in]   fmt: printf compatible format string.
 * @param[in]   ...: Variable arguments of the format string.
 * @param[out]  void
 *
 * @return      E_OK:       String queued.
 *              E_NOT_OK:   Queue rejected the string (output queue full).
 */
Std_ReturnType CLI_Printf(const char *fmt, ...);

#ifdef __cplusplus
}
#endif

/** @} */

#endif /*  __CLI_H */
