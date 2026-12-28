/**
*   @file    eMcem_Eim.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - EIM IP header.
*   @details Contains declarations of EIM IP functions for eMcem module.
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
*   Copyright 2020-2022, 2024-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_EIM_H
#define EMCEM_EIM_H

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
#include "eMcem_Types_Ext.h"
#if (SAFETY_BASE_S32K3E)
#include "eMcem_EimChannels_S32K3E.h"
#else
#include "eMcem_EimChannels_S32K3XX.h"
#endif

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_EIM_SW_MAJOR_VERSION             1
#define EMCEM_EIM_SW_MINOR_VERSION             0
#define EMCEM_EIM_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_EIM_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_EIM_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_EIM_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
#error "Software Version Numbers of eMcem_Eim.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#define EMCEM_EIM_BIT_NOT_VALID            65535U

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
#define EMCEM_START_SEC_CODE
#include "eMcem_MemMap.h"

Std_ReturnType eMcem_Eim_SetupInjectionChannel( eMcem_FaultType nChannelId, uint16 u16BitPos1, uint16 u16BitPos2 );

void eMcem_Eim_InjectFault( eMcem_FaultType nChannelId );

void eMcem_Eim_ClearFault( eMcem_FaultType nChannelId );

void eMcem_Eim_LockResource( uint16 u16EimId );

void eMcem_Eim_UnlockResource( uint16 u16EimId );

#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* EMCEM_EIM_H */

/** @} */
