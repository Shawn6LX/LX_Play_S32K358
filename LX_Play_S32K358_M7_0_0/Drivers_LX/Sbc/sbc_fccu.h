/*==================================================================================================
*   Project              : LX_Play_S32K358
*   Platform             : Cortex-M7
*   Board                : FRDM-A-S32K358
*   Peripheral           : FCCU (bi-stable EOUT to the FS26)
*
*   Toolchain            : S32 Design Studio 3.6.10
*   RTD Version          : S32K3_RTD_7_0_0_QLP03_D2512
*   SW  Version          : V1.0
==================================================================================================*/
/**
*   @file       sbc_fccu.h
*   @brief      FCCU bi-stable output configuration for the FS26 safety path.
*   @author     Shawn.Liu
*   @version    V1.0
*   @date       2026-12-06
*
*   @details    Implements SSR-SbcMon-005 / -006 / -007 / -017 on the MCU side:
*               - the S32K3 FCCU only supports the bi-stable protocol on EOUT[0:1],
*                 normal state is EOUT0 = 0 / EOUT1 = 1, fault state is 1 / 0;
*               - the FS26 is configured for pair monitoring with the matching polarity
*                 (SBC_CFG_FS26_FCCU12_FLT_POL = 1);
*               - internal fatal faults are routed to the EOUT pins so the SBC can shut the
*                 system down.
*
*   @note       This code is disabled by default (SBC_CFG_FCCU_ENABLE = STD_OFF). Enable it once
*               the FCCU pins of the target board are confirmed, otherwise the FS26 pair
*               monitor may reset the MCU continuously.
*
*   @{
*/

#ifndef SBC_FCCU_H
#define SBC_FCCU_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
*                                         INCLUDE FILES
==================================================================================================*/
#include "Global_Cfg.h"
#include "sbc_cfg.h"

/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/
/*!
 * @brief       Configure the S32K3 FCCU for the FS26 bi-stable safety path.
 * @details     Routes the FCCU_ERR0/ERR1 pads, programs FCCU_CFG with the bi-stable protocol
 *              and the EOUT normal polarity (0:1), enables EOUT signaling for the internal
 *              non-critical faults and puts the FCCU into the NORMAL state.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK     : FCCU configured and in NORMAL state.
 *              E_NOT_OK : Not enabled or configuration could not be applied.
 */
Std_ReturnType SBC_Fccu_Init(void);

/*!
 * @brief       Check that the FCCU configuration is still the expected one.
 * @param[out]  void
 *
 * @return      E_OK when FCCU_CFG matches the bi-stable/polarity configuration.
 */
Std_ReturnType SBC_Fccu_CheckConfig(void);

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* SBC_FCCU_H */
