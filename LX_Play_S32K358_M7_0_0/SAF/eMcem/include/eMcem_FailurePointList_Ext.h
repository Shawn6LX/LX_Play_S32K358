/**
*   @file    eMcem_FailurePointList_Ext.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Extended diagnostics types.
*   @details Contains declarations of types for eMcem extended diagnostics.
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
*   Copyright 2019-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_FAILUREPOINTLIST_EXT_H
#define EMCEM_FAILUREPOINTLIST_EXT_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "S32_SAF_Version.h"
#include "eMcem_FailurePointList_S32K3XX.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_FAILUREPOINTLIST_EXT_SW_MAJOR_VERSION             1
#define EMCEM_FAILUREPOINTLIST_EXT_SW_MINOR_VERSION             0
#define EMCEM_FAILUREPOINTLIST_EXT_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_FAILUREPOINTLIST_EXT_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_FAILUREPOINTLIST_EXT_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_FAILUREPOINTLIST_EXT_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_FailurePointList_Ext.h and S32_SPD version are different"
#endif

#if( STD_ON == EMCEM_EXT_DIAG_ENABLED )
/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/* Extended diagnostic data (logged call tree) length */
#define EMCEM_EXT_DIAG_DATA_MAX_LENGTH    4U

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/


/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/**
* @brief          Extended diagnostics struct type.
* @details        Container for storing diagnostic data of last called API function.
*/
typedef struct
{
    eMcem_FailurePointType aFpId[EMCEM_EXT_DIAG_DATA_MAX_LENGTH]; /* Failure point ID */
    uint8 au8FailingLoopId[EMCEM_EXT_DIAG_DATA_MAX_LENGTH];   /* ID of failing iteration */
    uint32 u32RegisterValue;        /* Register value clarifying the failure point */
    uint8 u8ItemsCount;             /* Logged failure points count (length of the call tree) */
} eMcem_ExtDiagDataType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#endif /* ( STD_ON == EMCEM_EXT_DIAG_ENABLED ) */

#ifdef __cplusplus
}
#endif

#endif /* EMCEM_FAILUREPOINTLIST_EXT_H */
/** @} */
