/**
*   @file    eMcem_XbicInstanceList_S32K3E.h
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
*   Copyright 2020-2022 NXP
*   NXP Confidential. This software is owned or controlled by NXP and may only be used strictly
*   in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_XBICINSTANCELIST_S32K3E_H
/* @violates @ref eMcem_XbicInstanceList_S32K3E_h_REF_0501 */
/* @violates @ref eMcem_XbicInstanceList_S32K3E_h_REF_0502 */
/* @violates @ref eMcem_XbicInstanceList_S32K3E_h_REF_0504 */
/* @violates @ref eMcem_XbicInstanceList_S32K3E_h_REF_0505 */
#define EMCEM_XBICINSTANCELIST_S32K3E_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2012 violations
*
* @section eMcem_XbicInstanceList_S32K3E_h_REF_0501
* Violates MISRA 2012 Required Rule 5.1, Supported compilers don't enforce maximum symbol length to be less than 32 characters.
*
* @section eMcem_XbicInstanceList_S32K3E_h_REF_0502
* Violates MISRA 2012 Required Rule 5.2, Supported compilers don't enforce maximum symbol length to be less than 32 characters.
*
* @section eMcem_XbicInstanceList_S32K3E_h_REF_0504
* Violates MISRA 2012 Required Rule 5.4, Supported compilers don't enforce maximum symbol length to be less than 32 characters.
*
* @section eMcem_XbicInstanceList_S32K3E_h_REF_0505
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
/* @violates @ref eMcem_XbicInstanceList_S32K3E_h_REF_0501 */
/* @violates @ref eMcem_XbicInstanceList_S32K3E_h_REF_0502 */
/* @violates @ref eMcem_XbicInstanceList_S32K3E_h_REF_0504 */
/* @violates @ref eMcem_XbicInstanceList_S32K3E_h_REF_0505 */
#define EMCEM_XBICINSTANCELIST_S32K3E_SW_MAJOR_VERSION             1
/* @violates @ref eMcem_XbicInstanceList_S32K3E_h_REF_0501 */
/* @violates @ref eMcem_XbicInstanceList_S32K3E_h_REF_0502 */
/* @violates @ref eMcem_XbicInstanceList_S32K3E_h_REF_0504 */
/* @violates @ref eMcem_XbicInstanceList_S32K3E_h_REF_0505 */
#define EMCEM_XBICINSTANCELIST_S32K3E_SW_MINOR_VERSION             0
/* @violates @ref eMcem_XbicInstanceList_S32K3E_h_REF_0501 */
/* @violates @ref eMcem_XbicInstanceList_S32K3E_h_REF_0502 */
/* @violates @ref eMcem_XbicInstanceList_S32K3E_h_REF_0504 */
/* @violates @ref eMcem_XbicInstanceList_S32K3E_h_REF_0505 */
#define EMCEM_XBICINSTANCELIST_S32K3E_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_XBICINSTANCELIST_S32K3E_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_XBICINSTANCELIST_S32K3E_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_XBICINSTANCELIST_S32K3E_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_XbicInstanceList_S32K3E.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/* XBIC Instances */
typedef enum
{
    EMCEM_XBIC_SYSTEM = 0U,
    EMCEM_XBIC_PERIPHERAL,
    EMCEM_XBIC_EDMA,
    EMCEM_XBIC_M7_TCM,
    EMCEM_XBIC_EDMA1,
    EMCEM_XBIC_ZIPWIRE
} eMcem_XbicInstanceType;

/* XBIC Instance count */
#define EMCEM_XBIC_INSTANCE_COUNT        6U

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

#endif /* EMCEM_XBICINSTANCELIST_S32K3E_H */

/** @} */
