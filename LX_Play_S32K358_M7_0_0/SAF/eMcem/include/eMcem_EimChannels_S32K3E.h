/**
*   @file    eMcem_EimChannels_S32K3E.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Specific EIM channels header.
*   @details Contains declarations of specific EIM channels for eMcem module.
*
*   @addtogroup EMCEM_COMPONENT
*   @{
*/
/*==================================================================================================
*   Project              : S32_SPD
*   Platform             : CORTEXM
*
*   SW Version           : 1.0.6
*   Build Version        : S32_SAF_1_0_6_20250818
*
*   Copyright 2020-2022 NXP
*   NXP Confidential. This software is owned or controlled by NXP and may only be used strictly
*   in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_EIMCHANNELS_S32K3E_H
#define EMCEM_EIMCHANNELS_S32K3E_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2012 violations
*
* @section eMcem_EimChannels_S32K3E_h_REF_0501
* Violates MISRA 2012 Required Rule 5.1, Supported compilers don't enforce maximum symbol length to be less than 32 characters.
*
* @section eMcem_EimChannels_S32K3E_h_REF_0502
* Violates MISRA 2012 Required Rule 5.2, Supported compilers don't enforce maximum symbol length to be less than 32 characters.
*
* @section eMcem_EimChannels_S32K3E_h_REF_0504
* Violates MISRA 2012 Required Rule 5.4, Supported compilers don't enforce maximum symbol length to be less than 32 characters.
*
* @section eMcem_EimChannels_S32K3E_h_REF_0505
* Violates MISRA 2012 Required Rule 5.5, Supported compilers don't enforce maximum symbol length to be less than 32 characters.
*
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "S32_SAF_Version.h"
#include "SafetyBase_Cfg.h"
#include "Std_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/* @violates @ref eMcem_EimChannels_S32K3E_h_REF_0501 */
/* @violates @ref eMcem_EimChannels_S32K3E_h_REF_0502 */
/* @violates @ref eMcem_EimChannels_S32K3E_h_REF_0504 */
/* @violates @ref eMcem_EimChannels_S32K3E_h_REF_0505 */
#define EMCEM_EIMCHANNELS_S32K3E_SW_MAJOR_VERSION             1
/* @violates @ref eMcem_EimChannels_S32K3E_h_REF_0501 */
/* @violates @ref eMcem_EimChannels_S32K3E_h_REF_0502 */
/* @violates @ref eMcem_EimChannels_S32K3E_h_REF_0504 */
/* @violates @ref eMcem_EimChannels_S32K3E_h_REF_0505 */
#define EMCEM_EIMCHANNELS_S32K3E_SW_MINOR_VERSION             0
/* @violates @ref eMcem_EimChannels_S32K3E_h_REF_0501 */
/* @violates @ref eMcem_EimChannels_S32K3E_h_REF_0502 */
/* @violates @ref eMcem_EimChannels_S32K3E_h_REF_0504 */
/* @violates @ref eMcem_EimChannels_S32K3E_h_REF_0505 */
#define EMCEM_EIMCHANNELS_S32K3E_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_EIMCHANNELS_S32K3E_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_EIMCHANNELS_S32K3E_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_EIMCHANNELS_S32K3E_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_EimChannels_S32K3E.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/* EIM channels base offset. Channels are aligned after FCCU faults */
#define EMCEM_EIM_BASE_OFFSET          (160U)

/* EIM Channels */
/* EIM_0 */
#define EMCEM_EIM_CH_0                 (0U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_1                 (1U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_2                 (2U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_3                 (3U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_4                 (4U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_5                 (5U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_6                 (6U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_7                 (7U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_8                 (8U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_9                 (9U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_10               (10U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_11               (11U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_12               (12U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_13               (13U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_14               (14U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_15               (15U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_16               (16U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_17               (17U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_18               (18U + EMCEM_EIM_BASE_OFFSET)

/* EIM_1 */
#define EMCEM_EIM_1_CH_0              (32U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_1              (33U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_2              (34U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_3              (35U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_4              (36U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_10             (42U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_11             (43U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_12             (44U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_16             (48U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_17             (49U + EMCEM_EIM_BASE_OFFSET)

/* EIM_2 */
#define EMCEM_EIM_2_CH_0              (64U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_1              (65U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_3              (67U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_4              (68U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_5              (69U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_6              (70U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_7              (71U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_8              (72U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_9              (73U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_10             (74U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_11             (75U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_12             (76U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_13             (77U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_14             (78U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_15             (79U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_16             (80U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_17             (81U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_18             (82U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_21             (85U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_22             (86U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_23             (87U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_24             (88U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_25             (89U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_26             (90U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_27             (91U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_28             (92U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_29             (93U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_30             (94U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_31             (95U + EMCEM_EIM_BASE_OFFSET)

/* EIM Channels count */
#define EMCEM_EIM_CHANNEL_COUNT       (96U)

/* EIM Instance count */
#define EMCEM_EIM_INSTANCE_COUNT       (3U)

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                             ENUMS
==================================================================================================*/


/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/


/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* EMCEM_EIMCHANNELS_S32K3E_H */

/** @} */
