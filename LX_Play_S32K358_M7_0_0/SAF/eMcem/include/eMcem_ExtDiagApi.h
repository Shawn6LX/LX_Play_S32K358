/**
*   @file    eMcem_ExtDiagApi.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Extended diagnostics API header.
*   @details Contains declarations of functions for eMcem extended diagnostics.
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
*   Copyright 2019-2020, 2022-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_EXTDIAGAPI_H
#define EMCEM_EXTDIAGAPI_H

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
#include "eMcem_FailurePointList_Ext.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_EXTDIAGAPI_SW_MAJOR_VERSION             1
#define EMCEM_EXTDIAGAPI_SW_MINOR_VERSION             0
#define EMCEM_EXTDIAGAPI_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_EXTDIAGAPI_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_EXTDIAGAPI_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_EXTDIAGAPI_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_ExtDiagApi.h and S32_SPD version are different"
#endif

#if( STD_ON == EMCEM_EXT_DIAG_ENABLED )
/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/* Log extended diagnostic data */
#define EMCEM_DIAG_STORE_FAILURE_POINT( retVal, fpId, loopId ) \
    eMcem_StoreFailurePoint( retVal, fpId, loopId );
#define EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( retVal, regVal ) \
    eMcem_StoreFailurePointRegisterData( retVal, regVal );
#define EMCEM_DIAG_CLEAR_DATA() \
    eMcem_ClearExtDiagData();

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/


/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/


/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
#define EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "eMcem_MemMap.h"

extern eMcem_ExtDiagDataType eMcem_ExtDiagData;

#define EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "eMcem_MemMap.h"

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define EMCEM_START_SEC_CODE
#include "eMcem_MemMap.h"

void eMcem_StoreFailurePoint( Std_ReturnType retVal, eMcem_FailurePointType fpId, uint8 loopId );

void eMcem_StoreFailurePointRegisterData( Std_ReturnType retVal, uint32 regVal );

void eMcem_ClearExtDiagData( void );

#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

#else
#define EMCEM_DIAG_STORE_FAILURE_POINT( retVal, fpId, loopId )
#define EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( retVal, regVal )
#define EMCEM_DIAG_CLEAR_DATA()

#endif /* ( STD_ON == EMCEM_EXT_DIAG_ENABLED ) */

#ifdef __cplusplus
}
#endif

#endif /* EMCEM_EXTDIAGAPI_H */

/** @} */
