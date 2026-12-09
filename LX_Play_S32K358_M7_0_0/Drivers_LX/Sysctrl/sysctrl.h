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

#ifndef  __SYSCTRL_H
#define  __SYSCTRL_H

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
#define SYSCTRL_STATE_OFF               (uint8_t)(0U)
#define SYSCTRL_STATE_ON                (uint8_t)(1U)
/*==================================================================================================
*                              TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/
boolean Sysctrl_Is_SW2_Triggered(void);
void Sysctrl_DelayMs(uint32 delayMs);
void Sysctrl_Init(void);

/*!
 * @brief       Result of the SBC initialization done in Sysctrl_Init.
 * @details     E_OK when Sbc_fs26_Init (and the optional Sbc_fs26_InitDevice)
 *              succeeded, E_NOT_OK otherwise. The detailed supervision snapshot
 *              is available from Sbc_GetInfo().
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      Std_ReturnType.
 */
Std_ReturnType Sysctrl_GetSbcInitResult(void);

#ifdef __cplusplus
}
#endif

/** @} */

#endif /*  __SYSCTRL_H */
