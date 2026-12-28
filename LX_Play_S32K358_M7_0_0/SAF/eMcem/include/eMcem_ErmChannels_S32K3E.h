/**
*   @file    eMcem_ErmChannels_S32K3E.h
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
*   Copyright 2018-2023 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_ERMCHANNELS_S32K3E_H
#define EMCEM_ERMCHANNELS_S32K3E_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2012 violations
*
* @section eMcem_ErmChannels_S32K3E_h_REF_0501
* Violates MISRA 2012 Required Rule 5.1, Supported compilers don't enforce maximum symbol length to be less than 32 characters.
*
* @section eMcem_ErmChannels_S32K3E_h_REF_0502
* Violates MISRA 2012 Required Rule 5.2, Supported compilers don't enforce maximum symbol length to be less than 32 characters.
*
* @section eMcem_ErmChannels_S32K3E_h_REF_0504
* Violates MISRA 2012 Required Rule 5.4, Supported compilers don't enforce maximum symbol length to be less than 32 characters.
*
* @section eMcem_ErmChannels_S32K3E_h_REF_0505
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
/* @violates @ref eMcem_ErmChannels_S32K3E_h_REF_0501 */
/* @violates @ref eMcem_ErmChannels_S32K3E_h_REF_0502 */
/* @violates @ref eMcem_ErmChannels_S32K3E_h_REF_0504 */
/* @violates @ref eMcem_ErmChannels_S32K3E_h_REF_0505 */
#define EMCEM_ERMCHANNELS_S32K3E_SW_MAJOR_VERSION             1
/* @violates @ref eMcem_ErmChannels_S32K3E_h_REF_0501 */
/* @violates @ref eMcem_ErmChannels_S32K3E_h_REF_0502 */
/* @violates @ref eMcem_ErmChannels_S32K3E_h_REF_0504 */
/* @violates @ref eMcem_ErmChannels_S32K3E_h_REF_0505 */
#define EMCEM_ERMCHANNELS_S32K3E_SW_MINOR_VERSION             0
/* @violates @ref eMcem_ErmChannels_S32K3E_h_REF_0501 */
/* @violates @ref eMcem_ErmChannels_S32K3E_h_REF_0502 */
/* @violates @ref eMcem_ErmChannels_S32K3E_h_REF_0504 */
/* @violates @ref eMcem_ErmChannels_S32K3E_h_REF_0505 */
#define EMCEM_ERMCHANNELS_S32K3E_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_ERMCHANNELS_S32K3E_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_ERMCHANNELS_S32K3E_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_ERMCHANNELS_S32K3E_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_ErmChannels_S32K3E.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/* ERM Channels */
/* ACP_ERM_0 */
#define EMCEM_ERM_SRAM0                           (0U)
#define EMCEM_ERM_SRAM1                           (1U)
#define EMCEM_ERM_M7_0_INSTR_CACHE_TAG            (2U)
#define EMCEM_ERM_M7_0_INSTR_CACHE_DATA           (3U)
#define EMCEM_ERM_M7_0_DATA_CACHE_TAG             (4U)
#define EMCEM_ERM_M7_0_DATA_CACHE_DATA            (5U)
#define EMCEM_ERM_M7_1_INSTR_CACHE_TAG            (6U)
#define EMCEM_ERM_M7_1_INSTR_CACHE_DATA           (7U)
#define EMCEM_ERM_M7_1_DATA_CACHE_TAG             (8U)
#define EMCEM_ERM_M7_1_DATA_CACHE_DATA            (9U)
#define EMCEM_ERM_M7_0_INSTR_TCM                 (10U)
#define EMCEM_ERM_M7_0_DATA_0_TCM                (11U)
#define EMCEM_ERM_M7_0_DATA_1_TCM                (12U)
#define EMCEM_ERM_M7_1_INSTR_TCM                 (13U)
#define EMCEM_ERM_M7_1_DATA_0_TCM                (14U)
#define EMCEM_ERM_M7_1_DATA_1_TCM                (15U)
#define EMCEM_ERM_DMA_TCD                        (16U)
#define EMCEM_ERM_FLASH_PORT_0                   (17U)
#define EMCEM_ERM_FLASH_PORT_1                   (18U)
#define EMCEM_ERM_FLASH_PORT_2                   (19U)
#define EMCEM_ERM_RESERVED_20                    (20U)
#define EMCEM_ERM_RESERVED_21                    (21U)
#define EMCEM_ERM_RESERVED_22                    (22U)
#define EMCEM_ERM_RESERVED_23                    (23U)

/* ACP_ERM_1 */
#define EMCEM_ERM_1_RESERVED_0                   (24U)
#define EMCEM_ERM_1_RESERVED_1                   (25U)
#define EMCEM_ERM_M7_2_INSTR_CACHE_TAG           (26U)
#define EMCEM_ERM_M7_2_INSTR_CACHE_DATA          (27U)
#define EMCEM_ERM_M7_2_DATA_CACHE_TAG            (28U)
#define EMCEM_ERM_M7_2_DATA_CACHE_DATA           (29U)
#define EMCEM_ERM_1_RESERVED_6                   (30U)
#define EMCEM_ERM_1_RESERVED_7                   (31U)
#define EMCEM_ERM_1_RESERVED_8                   (32U)
#define EMCEM_ERM_1_RESERVED_9                   (33U)
#define EMCEM_ERM_M7_2_INSTR_TCM                 (34U)
#define EMCEM_ERM_M7_2_DATA_0_TCM                (35U)
#define EMCEM_ERM_M7_2_DATA_1_TCM                (36U)
#define EMCEM_ERM_1_RESERVED_13                  (37U)
#define EMCEM_ERM_1_RESERVED_14                  (38U)
#define EMCEM_ERM_1_RESERVED_15                  (39U)
#define EMCEM_ERM_DMA_1_TCD                      (40U)
#define EMCEM_ERM_FLASH_PORT_3                   (41U)
#define EMCEM_ERM_DSPSS_PMEM_CORE                (42U)
#define EMCEM_ERM_DSPSS_PMEM_DSP                 (43U)
#define EMCEM_ERM_DSPSS_XMEM_EVEN_CORE           (44U)
#define EMCEM_ERM_DSPSS_XMEM_EVEN_DSP            (45U)
#define EMCEM_ERM_DSPSS_XMEM_ODD_CORE            (46U)
#define EMCEM_ERM_DSPSS_XMEM_ODD_DSP             (47U)

/* ERM Channels count */
#define EMCEM_ERM_CHANNEL_COUNT                  (48U)
#define EMCEM_ERM_MASK_SIZE                      ( ( ( EMCEM_ERM_CHANNEL_COUNT - 1U ) / 32U ) + 1U )

/* ERM Instance count (ACP_0, ACP_1) */
#define EMCEM_ERM_INSTANCE_COUNT                 (2U)

/* ERM Configuration and Status Register count */
#define EMCEM_ERM_CR_REGISTER_COUNT              (3U)

/* ERM Error bit mask */
#define EMCEM_ERM_ERROR_BIT_MASK                 (0x3UL)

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

#endif /* EMCEM_ERMCHANNELS_S32K3E_H */

/** @} */
