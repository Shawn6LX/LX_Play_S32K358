/**
*   @file    eMcem_TestApi.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Test API header.
*   @details Contains declarations of functions for eMcem testing.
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
*   Copyright 2018-2020, 2022-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_TESTAPI_H
#define EMCEM_TESTAPI_H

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
#include "Std_Types.h"
#include "eMcem_Cfg.h"
#include "eMcem_Dcm.h"
#include "SafetyBase.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_TESTAPI_SW_MAJOR_VERSION             1
#define EMCEM_TESTAPI_SW_MINOR_VERSION             0
#define EMCEM_TESTAPI_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_TESTAPI_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_TESTAPI_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_TESTAPI_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_TestApi.h and S32_SPD version are different"
#endif


/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/


/*==================================================================================================
*                                             ENUMS
==================================================================================================*/


/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
typedef struct
{
    uint32 Fault_Ncf_E;        /**< @brief NCF Enable bit */

} eMcem_FaultConfigType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
#define EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "eMcem_MemMap.h"

extern eMcem_FccuHandlerType eMcem_TestHandlers[DCM_FAULT_REGISTER_COUNT * FCCU_REG_SIZE_U8];

#define EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "eMcem_MemMap.h"

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define EMCEM_START_SEC_CODE
#include "eMcem_MemMap.h"

void eMcem_GetFaultConfig( eMcem_FaultType nFaultId, eMcem_FaultConfigType *faultConfig );

Std_ReturnType eMcem_InstallTestHandler( eMcem_FaultType nFaultId, eMcem_FccuHandlerType handler );

Std_ReturnType eMcem_UninstallTestHandler( eMcem_FaultType nFaultId );

#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* EMCEM_TESTAPI_H */
/** @} */
