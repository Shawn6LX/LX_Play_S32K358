/**
 *   @file    SafetyBase_Cfg.c
 *   @version 1.0.6
 *
 *   @brief   S32_SPD SafetyBase - Configuration Source.
 *   @details This file implements SafetyBase configuration.
 *
 *   @addtogroup SAFETY_BASE_COMPONENT
 *   @{
 */
/*==================================================================================================
*   Project              : S32_SPD
*   Platform             : CORTEXM
*
*   SW Version           : 1.0.6
*   Build Version        : S32_SAF_1_0_6_20250818
*
*   Copyright 2019-2020, 2024 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be used strictly
*   in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifdef __cplusplus
extern "C"{
#endif


/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "SafetyBase.h"
#include "S32_SAF_Version.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define SAFETY_BASE_CFG_SW_MAJOR_VERSION_C             1
#define SAFETY_BASE_CFG_SW_MINOR_VERSION_C             0
#define SAFETY_BASE_CFG_SW_PATCH_VERSION_C             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SAF version header file are of the same software version */
#if ((SAFETY_BASE_CFG_SW_MAJOR_VERSION_C != S32_SAF_SW_MAJOR_VERSION) || \
     (SAFETY_BASE_CFG_SW_MINOR_VERSION_C != S32_SAF_SW_MINOR_VERSION) || \
     (SAFETY_BASE_CFG_SW_PATCH_VERSION_C != S32_SAF_SW_PATCH_VERSION))
#error "Software Version Numbers of SafetyBase_Cfg.c and S32_SAF version are different"
#endif

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                   GLOBAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

#ifdef __cplusplus
}
#endif

/** @} */

