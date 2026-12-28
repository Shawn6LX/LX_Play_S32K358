/**
*   @file    eMcem_EimChannels_S32K3XX.h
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
*   Copyright 2018-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_EIMCHANNELS_S32K3XX_H
#define EMCEM_EIMCHANNELS_S32K3XX_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2012 violations
*
* @section eMcem_EimChannels_S32K3XX_h_REF_0501
* Violates MISRA 2012 Required Rule 5.1, Supported compilers don't enforce maximum symbol length to be less than 32 characters.
*
* @section eMcem_EimChannels_S32K3XX_h_REF_0502
* Violates MISRA 2012 Required Rule 5.2, Supported compilers don't enforce maximum symbol length to be less than 32 characters.
*
* @section eMcem_EimChannels_S32K3XX_h_REF_0504
* Violates MISRA 2012 Required Rule 5.4, Supported compilers don't enforce maximum symbol length to be less than 32 characters.
*
* @section eMcem_EimChannels_S32K3XX_h_REF_0505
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
/* @violates @ref eMcem_EimChannels_S32K3XX_h_REF_0501 */
/* @violates @ref eMcem_EimChannels_S32K3XX_h_REF_0502 */
/* @violates @ref eMcem_EimChannels_S32K3XX_h_REF_0504 */
/* @violates @ref eMcem_EimChannels_S32K3XX_h_REF_0505 */
#define EMCEM_EIMCHANNELS_S32K3XX_SW_MAJOR_VERSION             1
/* @violates @ref eMcem_EimChannels_S32K3XX_h_REF_0501 */
/* @violates @ref eMcem_EimChannels_S32K3XX_h_REF_0502 */
/* @violates @ref eMcem_EimChannels_S32K3XX_h_REF_0504 */
/* @violates @ref eMcem_EimChannels_S32K3XX_h_REF_0505 */
#define EMCEM_EIMCHANNELS_S32K3XX_SW_MINOR_VERSION             0
/* @violates @ref eMcem_EimChannels_S32K3XX_h_REF_0501 */
/* @violates @ref eMcem_EimChannels_S32K3XX_h_REF_0502 */
/* @violates @ref eMcem_EimChannels_S32K3XX_h_REF_0504 */
/* @violates @ref eMcem_EimChannels_S32K3XX_h_REF_0505 */
#define EMCEM_EIMCHANNELS_S32K3XX_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_EIMCHANNELS_S32K3XX_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_EIMCHANNELS_S32K3XX_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_EIMCHANNELS_S32K3XX_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_EimChannels_S32K3XX.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/* EIM channels base offset. Channels are aligned after FCCU faults */
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) \
   )
#define EMCEM_EIM_BASE_OFFSET          (192U)
#elif( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
#define EMCEM_EIM_BASE_OFFSET          (224U)
#else /* S32K310, S32K311, S32K312, S32K314, S32K322, S32K324, S32K341, S32K342, S32K344 */
#define EMCEM_EIM_BASE_OFFSET          (96U)
#endif

/* EIM Channels */
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* EIM */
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
#define EMCEM_EIM_CH_10                (10U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_11                (11U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_12                (12U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_13                (13U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_14                (14U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_15                (15U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_16                (16U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_17          (17U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_18          (18U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_19          (19U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_20          (20U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_21          (21U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_22          (22U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_23          (23U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_24          (24U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_25          (25U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_26          (26U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_27          (27U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_28          (28U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_29          (29U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_30          (30U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_31          (31U + EMCEM_EIM_BASE_OFFSET)

/* EIM_1 */
#define EMCEM_EIM_1_CH_0               (32U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_1               (33U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_2               (34U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_3               (35U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_4               (36U + EMCEM_EIM_BASE_OFFSET)
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
#define EMCEM_EIM_1_CH_5               (37U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_6               (38U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_7               (39U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_8               (40U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_9               (41U + EMCEM_EIM_BASE_OFFSET)
#else /* S32K328, S32K338, S32K348, S32K358 */
#define EMCEM_EIM_1_RESERVED_5         (37U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_6         (38U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_7         (39U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_8         (40U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_9         (41U + EMCEM_EIM_BASE_OFFSET)
#endif
#define EMCEM_EIM_1_CH_10              (42U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_11              (43U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_12              (44U + EMCEM_EIM_BASE_OFFSET)
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
#define EMCEM_EIM_1_CH_13              (45U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_14              (46U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_15              (47U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_CH_16              (48U + EMCEM_EIM_BASE_OFFSET)
#else /* S32K328, S32K338, S32K348, S32K358 */
#define EMCEM_EIM_1_RESERVED_13        (45U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_14        (46U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_15        (47U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_16        (48U + EMCEM_EIM_BASE_OFFSET)
#endif
#define EMCEM_EIM_1_RESERVED_17        (49U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_18        (50U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_19        (51U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_20        (52U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_21        (53U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_22        (54U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_23        (55U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_24        (56U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_25        (57U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_26        (58U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_27        (59U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_28        (60U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_29        (61U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_30        (62U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_1_RESERVED_31        (63U + EMCEM_EIM_BASE_OFFSET)

#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* EIM_2 */
#define EMCEM_EIM_2_CH_0               (64U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_1               (65U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_2               (66U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_3               (67U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_4               (68U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_5               (69U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_RESERVED_6         (70U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_7               (71U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_8               (72U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_9               (73U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_10              (74U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_11              (75U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_12              (76U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_13              (77U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_14              (78U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_15              (79U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_16              (80U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_17              (81U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_18              (82U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_19              (83U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_20              (84U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_21              (85U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_22              (86U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_23              (87U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_24              (88U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_25              (89U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_26              (90U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_27              (91U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_28              (92U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_29              (93U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_30              (94U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_31              (95U + EMCEM_EIM_BASE_OFFSET)

/* EIM_3 */
#define EMCEM_EIM_3_CH_0               (96U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_CH_1               (97U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_CH_2               (98U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_CH_3               (99U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_CH_4               (100U + EMCEM_EIM_BASE_OFFSET)
#if( SAFETY_BASE_S32K389 == 1 )
#define EMCEM_EIM_3_CH_5               (101U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_CH_6               (102U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_CH_7               (103U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_CH_8               (104U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_CH_9               (105U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_CH_10              (106U + EMCEM_EIM_BASE_OFFSET)
#else /* S32K388 */
#define EMCEM_EIM_3_RESERVED_5         (101U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_6         (102U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_7         (103U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_8         (104U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_9         (105U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_10        (106U + EMCEM_EIM_BASE_OFFSET)
#endif
#define EMCEM_EIM_3_RESERVED_11        (107U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_12        (108U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_13        (109U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_14        (110U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_15        (111U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_16        (112U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_17        (113U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_18        (114U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_19        (115U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_20        (116U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_21        (117U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_22        (118U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_23        (119U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_24        (120U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_25        (121U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_26        (122U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_27        (123U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_28        (124U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_29        (125U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_30        (126U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_3_RESERVED_31        (127U + EMCEM_EIM_BASE_OFFSET)

#else /* S32K328, S32K338, S32K348, S32K358 */
/* EIM_2 */
#define EMCEM_EIM_2_CH_0               (64U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_1               (65U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_2               (66U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_3               (67U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_RESERVED_4         (68U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_5               (69U + EMCEM_EIM_BASE_OFFSET)
#if( ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) )
#define EMCEM_EIM_2_RESERVED_6         (70U + EMCEM_EIM_BASE_OFFSET)
#else
#define EMCEM_EIM_2_CH_6               (70U + EMCEM_EIM_BASE_OFFSET)
#endif
#define EMCEM_EIM_2_CH_7               (71U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_8               (72U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_9               (73U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_10              (74U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_11              (75U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_12              (76U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_13              (77U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_14              (78U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_15              (79U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_RESERVED_16        (80U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_17              (81U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_18              (82U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_19              (83U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_20              (84U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_21              (85U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_RESERVED_22        (86U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_23              (87U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_RESERVED_24        (88U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_RESERVED_25        (89U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_26              (90U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_27              (91U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_28              (92U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_29              (93U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_30              (94U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_2_CH_31              (95U + EMCEM_EIM_BASE_OFFSET)
#endif /* ( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) ) */


#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* EIM Channels count */
#define EMCEM_EIM_CHANNEL_COUNT        (128U)
/* EIM Instance count */
#define EMCEM_EIM_INSTANCE_COUNT       (4U)
#else /* S32K328, S32K338, S32K348, S32K356, S32K358 */
/* EIM Channels count */
#define EMCEM_EIM_CHANNEL_COUNT        (96U)
/* EIM Instance count */
#define EMCEM_EIM_INSTANCE_COUNT       (3U)
#endif /* ( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) ) */

#else /* S32K310, S32K311, S32K312, S32K314, S32K322, S32K324, S32K341, S32K342, S32K344 */

/* EIM */
#define EMCEM_EIM_CH_0                 (0U + EMCEM_EIM_BASE_OFFSET)
#if( ( SAFETY_BASE_S32K314 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K344 == 1 ) )
#define EMCEM_EIM_CH_1                 (1U + EMCEM_EIM_BASE_OFFSET)
#else /* S32K310, S32K311, S32K312, S32K322, S32K341, S32K342 */
#define EMCEM_EIM_RESERVED_1           (1U + EMCEM_EIM_BASE_OFFSET)
#endif
#define EMCEM_EIM_CH_2                 (2U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_3                 (3U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_4                 (4U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_5                 (5U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_6                 (6U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_7                 (7U + EMCEM_EIM_BASE_OFFSET)
#if( ( SAFETY_BASE_S32K310 == 1 ) || ( SAFETY_BASE_S32K311 == 1 ) || ( SAFETY_BASE_S32K312 == 1 ) )
#define EMCEM_EIM_RESERVED_8           (8U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_9           (9U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_10          (10U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_11          (11U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_12          (12U + EMCEM_EIM_BASE_OFFSET)
#else /* S32K314, S32K322, S32K324, S32K341, S32K342, S32K344 */
#define EMCEM_EIM_CH_8                 (8U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_9                 (9U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_10                (10U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_11                (11U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_12                (12U + EMCEM_EIM_BASE_OFFSET)
#endif
#define EMCEM_EIM_CH_13                (13U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_14                (14U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_15                (15U + EMCEM_EIM_BASE_OFFSET)
#if( ( SAFETY_BASE_S32K310 == 1 ) || ( SAFETY_BASE_S32K311 == 1 ) || ( SAFETY_BASE_S32K312 == 1 ) )
#define EMCEM_EIM_RESERVED_16          (16U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_17          (17U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_18          (18U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_19          (19U + EMCEM_EIM_BASE_OFFSET)
#else /* S32K314, S32K322, S32K324, S32K341, S32K342, S32K344 */
#define EMCEM_EIM_CH_16                (16U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_17                (17U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_18                (18U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_19                (19U + EMCEM_EIM_BASE_OFFSET)
#endif
#define EMCEM_EIM_CH_20                (20U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_21                (21U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_22                (22U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_23                (23U + EMCEM_EIM_BASE_OFFSET)
#if( ( SAFETY_BASE_S32K310 == 1 ) || ( SAFETY_BASE_S32K311 == 1 ) || ( SAFETY_BASE_S32K312 == 1 ) )
#define EMCEM_EIM_RESERVED_24          (24U + EMCEM_EIM_BASE_OFFSET)
#else /* S32K314, S32K322, S32K324, S32K341, S32K342, S32K344 */
#define EMCEM_EIM_CH_24                (24U + EMCEM_EIM_BASE_OFFSET)
#endif
#define EMCEM_EIM_CH_25                (25U + EMCEM_EIM_BASE_OFFSET)
#if( ( SAFETY_BASE_S32K310 == 1 ) || ( SAFETY_BASE_S32K311 == 1 ) || ( SAFETY_BASE_S32K312 == 1 ) )
#define EMCEM_EIM_RESERVED_26          (26U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_27          (27U + EMCEM_EIM_BASE_OFFSET)
#else /* S32K314, S32K322, S32K324, S32K341, S32K342, S32K344 */
#define EMCEM_EIM_CH_26                (26U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_27                (27U + EMCEM_EIM_BASE_OFFSET)
#endif
#define EMCEM_EIM_CH_28                (28U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_29                (29U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_CH_30                (30U + EMCEM_EIM_BASE_OFFSET)
#define EMCEM_EIM_RESERVED_31          (31U + EMCEM_EIM_BASE_OFFSET)

/* EIM Channels count */
#define EMCEM_EIM_CHANNEL_COUNT        (32U)

/* EIM Instance count */
#define EMCEM_EIM_INSTANCE_COUNT       (1U)

#endif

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

#endif /* EMCEM_EIMCHANNELS_S32K3XX_H */

/** @} */
