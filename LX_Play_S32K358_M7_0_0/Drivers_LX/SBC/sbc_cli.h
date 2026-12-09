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
*   @file       sbc_cli.h
*   @brief      Debug console for the FS26 SBC.
*   @details    The commands are a thin shell around the RTD CDD_Sbc_fs26 API and
*               around the supervision module in sbc.c. Nothing here shifts frames
*               or computes a CRC by hand: the driver owns the protocol.
*   @author     Shawn.Liu
*   @version    V2.0
*   @date       2026-12-14
*
*   @{
*/

#ifndef  __SBC_CLI_H
#define  __SBC_CLI_H

#ifdef __cplusplus
extern "C" {
#endif
/*==================================================================================================
*                                         INCLUDE FILES
==================================================================================================*/
#include "Global_Cfg.h"
/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/
/**
* @brief   Allow "sbc wr" to touch the FS26 registers, debug builds only.
* @details Write commands can defeat the fail-safe configuration, keep it STD_OFF
*          in a build that is given to somebody else.
*/
#define SBC_CLI_ALLOW_WRITE             (STD_ON)

/**
* @brief   Compile the SBC debug console.
* @details Roughly 4.9 KB of code and strings. Switch it off in a configuration
*          that has to fit the 128 KB Debug_RAM region (set the macro per build
*          configuration in the project properties, or simply keep it STD_ON in
*          Debug_FLASH only).
*/
#ifndef SBC_CLI_ENABLE
#define SBC_CLI_ENABLE                  (STD_ON)
#endif
/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/
/*!
 * @brief       Command "sbc": FS26 debug console, see sbc_cli.c.
 *
 * @param[in]   argStr: raw argument string typed after the command name.
 * @param[out]  void
 *
 * @return      void
 */
void Sbc_Cli_Cmd(const char *argStr);

#ifdef __cplusplus
}
#endif

/** @} */

#endif /*  __SBC_CLI_H */
