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

/*==================================================================================================
*                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/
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
