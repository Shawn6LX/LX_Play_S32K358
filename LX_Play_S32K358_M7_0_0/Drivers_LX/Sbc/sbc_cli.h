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
*   @file       sbc_cli.h
*   @brief      CLI command of the SBC (FS26) module.
*   @author     Shawn.Liu
*   @version    V1.0
*   @date       2026-12-07
*
*   @details    Implements the "sbc" console command registered in cli.c. The command is a
*               small learning shell for the FS26: status, decoded diagnostics, register dump,
*               register read/write, watchdog preview and the requirement related monitors.
*
*   @{
*/

#ifndef SBC_CLI_H
#define SBC_CLI_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
*                                         INCLUDE FILES
==================================================================================================*/
#include "Global_Cfg.h"

/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/
/*!
 * @brief       Handler of the "sbc" CLI command.
 * @details     argStr is the raw argument string after the command word. Supported forms are
 *              listed by "sbc" with no argument.
 *
 * @param[in]   argStr : Raw CLI arguments.
 * @param[out]  void
 *
 * @return      void
 */
void SBC_CliHandler(const char *argStr);

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* SBC_CLI_H */
