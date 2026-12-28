/**
*   @file    eMcem_XbicInstanceList_S32K3XX.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Specific XBIC instances header.
*   @details Contains declarations of specific XBIC instances for eMcem module.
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
*   Copyright 2020-2023, 2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_XBICINSTANCELIST_S32K3XX_H
/* @violates @ref eMcem_XbicInstanceList_S32K3XX_h_REF_0501 */
/* @violates @ref eMcem_XbicInstanceList_S32K3XX_h_REF_0502 */
/* @violates @ref eMcem_XbicInstanceList_S32K3XX_h_REF_0504 */
/* @violates @ref eMcem_XbicInstanceList_S32K3XX_h_REF_0505 */
#define EMCEM_XBICINSTANCELIST_S32K3XX_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2012 violations
*
* @section eMcem_XbicInstanceList_S32K3XX_h_REF_0501
* Violates MISRA 2012 Required Rule 5.1, Supported compilers don't enforce maximum symbol length to be less than 32 characters.
*
* @section eMcem_XbicInstanceList_S32K3XX_h_REF_0502
* Violates MISRA 2012 Required Rule 5.2, Supported compilers don't enforce maximum symbol length to be less than 32 characters.
*
* @section eMcem_XbicInstanceList_S32K3XX_h_REF_0504
* Violates MISRA 2012 Required Rule 5.4, Supported compilers don't enforce maximum symbol length to be less than 32 characters.
*
* @section eMcem_XbicInstanceList_S32K3XX_h_REF_0505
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
/* @violates @ref eMcem_XbicInstanceList_S32K3XX_h_REF_0501 */
/* @violates @ref eMcem_XbicInstanceList_S32K3XX_h_REF_0502 */
/* @violates @ref eMcem_XbicInstanceList_S32K3XX_h_REF_0504 */
/* @violates @ref eMcem_XbicInstanceList_S32K3XX_h_REF_0505 */
#define EMCEM_XBICINSTANCELIST_S32K3XX_SW_MAJOR_VERSION             1
/* @violates @ref eMcem_XbicInstanceList_S32K3XX_h_REF_0501 */
/* @violates @ref eMcem_XbicInstanceList_S32K3XX_h_REF_0502 */
/* @violates @ref eMcem_XbicInstanceList_S32K3XX_h_REF_0504 */
/* @violates @ref eMcem_XbicInstanceList_S32K3XX_h_REF_0505 */
#define EMCEM_XBICINSTANCELIST_S32K3XX_SW_MINOR_VERSION             0
/* @violates @ref eMcem_XbicInstanceList_S32K3XX_h_REF_0501 */
/* @violates @ref eMcem_XbicInstanceList_S32K3XX_h_REF_0502 */
/* @violates @ref eMcem_XbicInstanceList_S32K3XX_h_REF_0504 */
/* @violates @ref eMcem_XbicInstanceList_S32K3XX_h_REF_0505 */
#define EMCEM_XBICINSTANCELIST_S32K3XX_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_XBICINSTANCELIST_S32K3XX_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_XBICINSTANCELIST_S32K3XX_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_XBICINSTANCELIST_S32K3XX_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_XbicInstanceList_S32K3XX.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/* XBIC Instances */
typedef enum
{
#if( ( SAFETY_BASE_S32K310 == 1 ) || ( SAFETY_BASE_S32K311 == 1 ) || ( SAFETY_BASE_S32K312 == 1 ) )
    EMCEM_XBIC_MAIN = 0U
#elif( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
       ( SAFETY_BASE_S32K358 == 1 ) \
     )
    EMCEM_XBIC_MAIN = 0U,
    EMCEM_XBIC_PERIPHERAL,
    EMCEM_XBIC_EDMA,
    EMCEM_XBIC_PRAM_TCM
#elif( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
    EMCEM_XBIC_MAIN = 0U,
    EMCEM_XBIC_PERIPHERAL,
    EMCEM_XBIC_EDMA,
    EMCEM_XBIC_M7_TCM,
    EMCEM_XBIC_PRAM_TCM,
    EMCEM_XBIC_ACE_HSE_B_AXBS,
    EMCEM_XBIC_ACE_AXBS
#else /* S32K314, S32K322, S32K324, S32K341, S32K342, S32K344 */
    EMCEM_XBIC_MAIN = 0U,
    EMCEM_XBIC_PERIPHERAL,
    EMCEM_XBIC_EDMA,
    EMCEM_XBIC_M7_TCM
#endif
} eMcem_XbicInstanceType;

/* XBIC Instance count */
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
#define EMCEM_XBIC_INSTANCE_COUNT      (7U)
#elif( ( SAFETY_BASE_S32K310 == 1 ) || ( SAFETY_BASE_S32K311 == 1 ) || ( SAFETY_BASE_S32K312 == 1 ) )
#define EMCEM_XBIC_INSTANCE_COUNT      (1U)
#else /* S32K328, S32K338, S32K348, S32K356, S32K358, S32K314, S32K322, S32K324, S32K341, S32K342, S32K344 */
#define EMCEM_XBIC_INSTANCE_COUNT      (4U)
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

#endif /* EMCEM_XBICINSTANCELIST_S32K3XX_H */

/** @} */
