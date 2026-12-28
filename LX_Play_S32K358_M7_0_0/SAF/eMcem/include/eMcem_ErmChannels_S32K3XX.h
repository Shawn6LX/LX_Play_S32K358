/**
*   @file    eMcem_ErmChannels_S32K3XX.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Specific ERM channels header.
*   @details Contains declarations of specific ERM channels for eMcem module.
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
*   Copyright 2018-2023, 2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_ERMCHANNELS_S32K3XX_H
#define EMCEM_ERMCHANNELS_S32K3XX_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2012 violations
*
* @section eMcem_ErmChannels_S32K3XX_h_REF_0501
* Violates MISRA 2012 Required Rule 5.1, Supported compilers don't enforce maximum symbol length to be less than 32 characters.
*
* @section eMcem_ErmChannels_S32K3XX_h_REF_0502
* Violates MISRA 2012 Required Rule 5.2, Supported compilers don't enforce maximum symbol length to be less than 32 characters.
*
* @section eMcem_ErmChannels_S32K3XX_h_REF_0504
* Violates MISRA 2012 Required Rule 5.4, Supported compilers don't enforce maximum symbol length to be less than 32 characters.
*
* @section eMcem_ErmChannels_S32K3XX_h_REF_0505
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
/* @violates @ref eMcem_ErmChannels_S32K3XX_h_REF_0501 */
/* @violates @ref eMcem_ErmChannels_S32K3XX_h_REF_0502 */
/* @violates @ref eMcem_ErmChannels_S32K3XX_h_REF_0504 */
/* @violates @ref eMcem_ErmChannels_S32K3XX_h_REF_0505 */
#define EMCEM_ERMCHANNELS_S32K3XX_SW_MAJOR_VERSION             1
/* @violates @ref eMcem_ErmChannels_S32K3XX_h_REF_0501 */
/* @violates @ref eMcem_ErmChannels_S32K3XX_h_REF_0502 */
/* @violates @ref eMcem_ErmChannels_S32K3XX_h_REF_0504 */
/* @violates @ref eMcem_ErmChannels_S32K3XX_h_REF_0505 */
#define EMCEM_ERMCHANNELS_S32K3XX_SW_MINOR_VERSION             0
/* @violates @ref eMcem_ErmChannels_S32K3XX_h_REF_0501 */
/* @violates @ref eMcem_ErmChannels_S32K3XX_h_REF_0502 */
/* @violates @ref eMcem_ErmChannels_S32K3XX_h_REF_0504 */
/* @violates @ref eMcem_ErmChannels_S32K3XX_h_REF_0505 */
#define EMCEM_ERMCHANNELS_S32K3XX_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_ERMCHANNELS_S32K3XX_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_ERMCHANNELS_S32K3XX_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_ERMCHANNELS_S32K3XX_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_ErmChannels_S32K3XX.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/* ERM Channels */
/* ERM_0 */
#define EMCEM_ERM_SRAM0                           (0U)
#if( ( SAFETY_BASE_S32K314 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || \
     ( SAFETY_BASE_S32K344 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || \
     ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
   )
#define EMCEM_ERM_SRAM1                           (1U)
#else
#define EMCEM_ERM_RESERVED_1                      (1U)
#endif
#define EMCEM_ERM_M7_0_INSTR_CACHE_TAG            (2U)
#define EMCEM_ERM_M7_0_INSTR_CACHE_DATA           (3U)
#define EMCEM_ERM_M7_0_DATA_CACHE_TAG             (4U)
#define EMCEM_ERM_M7_0_DATA_CACHE_DATA            (5U)
#if( ( SAFETY_BASE_S32K310 == 1 ) || ( SAFETY_BASE_S32K311 == 1 ) || ( SAFETY_BASE_S32K312 == 1 ) )
#define EMCEM_ERM_RESERVED_6                      (6U)
#define EMCEM_ERM_RESERVED_7                      (7U)
#define EMCEM_ERM_RESERVED_8                      (8U)
#define EMCEM_ERM_RESERVED_9                      (9U)
#else
#define EMCEM_ERM_M7_1_INSTR_CACHE_TAG            (6U)
#define EMCEM_ERM_M7_1_INSTR_CACHE_DATA           (7U)
#define EMCEM_ERM_M7_1_DATA_CACHE_TAG             (8U)
#define EMCEM_ERM_M7_1_DATA_CACHE_DATA            (9U)
#endif
#define EMCEM_ERM_M7_0_INSTR_TCM                  (10U)
#define EMCEM_ERM_M7_0_DATA_0_TCM                 (11U)
#define EMCEM_ERM_M7_0_DATA_1_TCM                 (12U)
#if( ( SAFETY_BASE_S32K310 == 1 ) || ( SAFETY_BASE_S32K311 == 1 ) || ( SAFETY_BASE_S32K312 == 1 ) )
#define EMCEM_ERM_RESERVED_13                     (13U)
#define EMCEM_ERM_RESERVED_14                     (14U)
#define EMCEM_ERM_RESERVED_15                     (15U)
#else
#define EMCEM_ERM_M7_1_INSTR_TCM                  (13U)
#define EMCEM_ERM_M7_1_DATA_0_TCM                 (14U)
#define EMCEM_ERM_M7_1_DATA_1_TCM                 (15U)
#endif
#define EMCEM_ERM_DMA_TCD                         (16U)
#if( SAFETY_BASE_S32K389 == 1 )
#define EMCEM_ERM_FLASH_CTRL_PFC0_PORT_0          (17U)
#define EMCEM_ERM_FLASH_CTRL_PFC0_PORT_1          (18U)
#define EMCEM_ERM_FLASH_CTRL_PFC1_PORT_0          (19U)
#define EMCEM_ERM_FLASH_CTRL_PFC1_PORT_1          (20U)
#define EMCEM_ERM_SRAM3                           (21U)
#else
#define EMCEM_ERM_FLASH_PORT_0                    (17U)
#define EMCEM_ERM_FLASH_PORT_1                    (18U)
#if( ( SAFETY_BASE_S32K310 == 1 ) || ( SAFETY_BASE_S32K311 == 1 ) || ( SAFETY_BASE_S32K312 == 1 ) )
#define EMCEM_ERM_RESERVED_19                     (19U)
#else
#define EMCEM_ERM_FLASH_PORT_2                    (19U)
#endif
#endif

#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) \
   )

/* ERM_1 */
#define EMCEM_ERM_1_SRAM2                         (20U)
#define EMCEM_ERM_1_RESERVED_1                    (21U)
#define EMCEM_ERM_1_M7_2_INSTR_CACHE_TAG          (22U)
#define EMCEM_ERM_1_M7_2_INSTR_CACHE_DATA         (23U)
#define EMCEM_ERM_1_M7_2_DATA_CACHE_TAG           (24U)
#define EMCEM_ERM_1_M7_2_DATA_CACHE_DATA          (25U)
#if( SAFETY_BASE_S32K388 == 1 )
#define EMCEM_ERM_1_M7_3_INSTR_CACHE_TAG          (26U)
#define EMCEM_ERM_1_M7_3_INSTR_CACHE_DATA         (27U)
#define EMCEM_ERM_1_M7_3_DATA_CACHE_TAG           (28U)
#define EMCEM_ERM_1_M7_3_DATA_CACHE_DATA          (29U)
#else
#define EMCEM_ERM_1_RESERVED_6                    (26U)
#define EMCEM_ERM_1_RESERVED_7                    (27U)
#define EMCEM_ERM_1_RESERVED_8                    (28U)
#define EMCEM_ERM_1_RESERVED_9                    (29U)
#endif
#define EMCEM_ERM_1_M7_2_INSTR_TCM                (30U)
#define EMCEM_ERM_1_M7_2_DATA_0_TCM               (31U)
#define EMCEM_ERM_1_M7_2_DATA_1_TCM               (32U)
#define EMCEM_ERM_1_M7_3_INSTR_TCM                (33U)
#define EMCEM_ERM_1_M7_3_DATA_0_TCM               (34U)
#define EMCEM_ERM_1_M7_3_DATA_1_TCM               (35U)
#define EMCEM_ERM_1_RESERVED_16                   (36U)
#define EMCEM_ERM_1_FLASH_PORT_3                  (37U)
#define EMCEM_ERM_1_ACE_ACCEL_EDMA_TCD_32_CH      (38U)
#define EMCEM_ERM_1_ACE_ACCEL_EDMA_TCD_24_CH      (39U)

/* ERM Channels count */
#define EMCEM_ERM_CHANNEL_COUNT                   (40U)

/* ERM Instance count */
#define EMCEM_ERM_INSTANCE_COUNT                  (2U)

#elif( SAFETY_BASE_S32K389 == 1 )

/* ERM_1 */
#define EMCEM_ERM_1_SRAM2                         (22U)
#define EMCEM_ERM_1_RESERVED_1                    (23U)
#define EMCEM_ERM_1_M7_2_INSTR_CACHE_TAG          (24U)
#define EMCEM_ERM_1_M7_2_INSTR_CACHE_DATA         (25U)
#define EMCEM_ERM_1_M7_2_DATA_CACHE_TAG           (26U)
#define EMCEM_ERM_1_M7_2_DATA_CACHE_DATA          (27U)
#define EMCEM_ERM_1_M7_3_INSTR_CACHE_TAG          (28U)
#define EMCEM_ERM_1_M7_3_INSTR_CACHE_DATA         (29U)
#define EMCEM_ERM_1_M7_3_DATA_CACHE_TAG           (30U)
#define EMCEM_ERM_1_M7_3_DATA_CACHE_DATA          (31U)
#define EMCEM_ERM_1_M7_2_INSTR_TCM                (32U)
#define EMCEM_ERM_1_M7_2_DATA_0_TCM               (33U)
#define EMCEM_ERM_1_M7_2_DATA_1_TCM               (34U)
#define EMCEM_ERM_1_M7_3_INSTR_TCM                (35U)
#define EMCEM_ERM_1_M7_3_DATA_0_TCM               (36U)
#define EMCEM_ERM_1_M7_3_DATA_1_TCM               (37U)
#define EMCEM_ERM_1_RESERVED_16                   (38U)
#define EMCEM_ERM_1_RESERVED_17                   (39U)
#define EMCEM_ERM_1_ACE_ACCEL_EDMA_TCD_32_CH      (40U)
#define EMCEM_ERM_1_ACE_ACCEL_EDMA_TCD_24_CH      (41U)

/* ERM Channels count */
#define EMCEM_ERM_CHANNEL_COUNT                   (42U)

/* ERM Instance count */
#define EMCEM_ERM_INSTANCE_COUNT                  (2U)

/** Macros used for ERM Error Address translation for S32K389 */
#define EMCEM_INSTANCE_ERM_1                      (1U)
#define EMCEM_ERM_ADDR_TRANSLATION_SHIFT          (20U)
#define EMCEM_ERM_ADDR_TRANSLATION_MASK           (0x0000000FUL)

#else

/* ERM Channels count */
#define EMCEM_ERM_CHANNEL_COUNT                   (20U)

/* ERM Instance count */
#define EMCEM_ERM_INSTANCE_COUNT                  (1U)

#endif

#define EMCEM_ERM_MASK_SIZE                       ( ( ( EMCEM_ERM_CHANNEL_COUNT - 1U ) / 32U ) + 1U )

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

#endif /* EMCEM_ERMCHANNELS_S32K3XX_H */

/** @} */
