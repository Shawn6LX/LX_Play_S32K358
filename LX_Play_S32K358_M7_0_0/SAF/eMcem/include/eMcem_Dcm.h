/**
*   @file    eMcem_Dcm.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - DCM IP header.
*   @details Contains declarations of DCM IP functions for eMcem module.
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

#ifndef EMCEM_DCM_H
#define EMCEM_DCM_H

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
#include "eMcem_Fccu_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_DCM_SW_MAJOR_VERSION             1
#define EMCEM_DCM_SW_MINOR_VERSION             0
#define EMCEM_DCM_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_DCM_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_DCM_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_DCM_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_Dcm.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/* Number of FCCU NCF registers */
#if( SAFETY_BASE_S32K3E )
#define DCM_FAULT_REGISTER_COUNT                     5U
#elif( ( SAFETY_BASE_S32K388 ) || ( SAFETY_BASE_S32K389 ) )
#define DCM_FAULT_REGISTER_COUNT                     7U
#elif( ( SAFETY_BASE_S32K328 ) || ( SAFETY_BASE_S32K338 ) || ( SAFETY_BASE_S32K348 ) || ( SAFETY_BASE_S32K356 ) || \
       ( SAFETY_BASE_S32K358 ) \
     )
#define DCM_FAULT_REGISTER_COUNT                     6U
#else /* S32K310, S32K311, S32K312, S32K314, S32K322, S32K324, S32K341, S32K342, S32K344 */
#define DCM_FAULT_REGISTER_COUNT                     3U
#endif

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/


/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/


/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
#define EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
#include "eMcem_MemMap.h"

extern uint32 au32InjectedFaults[DCM_FAULT_REGISTER_COUNT];

#define EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
#include "eMcem_MemMap.h"

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define EMCEM_START_SEC_CODE
#include "eMcem_MemMap.h"

void eMcem_Dcm_Init( const uint32 *const au32DcmEnable );

void eMcem_Dcm_GetErrors( uint32 pFaultContainer[], uint32 *pFaultAccumulator );

Std_ReturnType eMcem_Dcm_ClearFault( eMcem_FaultType nFaultId );

Std_ReturnType eMcem_Dcm_ClearNCFFaults( eMcem_FaultType nFaultId );

void eMcem_Dcm_InjectFault( eMcem_FaultType nFaultId );

void eMcem_Dcm_AssertSWFault( uint8 u8SwFaultId );

void eMcem_Dcm_DeassertSWFault( uint8 u8SwFaultId );

#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* EMCEM_DCM_H */
/** @} */
