/**
*   @file    eMcem_Erm.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - ERM IP header.
*   @details Contains declarations of ERM IP functions for eMcem module.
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
*   Copyright 2018-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_ERM_H
#define EMCEM_ERM_H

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
#include "eMcem_MemErr_Types_Ext.h"
#include "eMcem_ErmChannels_Ext.h"
#include "Reg_eSys_Erm.h"
#include "eMcem_Cfg.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_ERM_SW_MAJOR_VERSION             1
#define EMCEM_ERM_SW_MINOR_VERSION             0
#define EMCEM_ERM_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_ERM_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_ERM_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_ERM_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_Erm.h and S32_SPD version are different"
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


/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
#if (SAFETY_BASE_S32K3E)
#define EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
#include "eMcem_MemMap.h"

extern const eMcem_Erm_ConfigType *eMcem_Erm_pCurrentConfigPtr;

#define EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
#include "eMcem_MemMap.h"
#endif

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define EMCEM_START_SEC_CODE
#include "eMcem_MemMap.h"

boolean eMcem_Erm_IsAddrProvided( eMcem_ChannelType nChannelId );

boolean eMcem_Erm_IsSynProvided( eMcem_ChannelType nChannelId );

void eMcem_Erm_GetInstanceAndChannel( eMcem_ChannelType nChannelId, uint32 *pu32InstanceId, uint32 *pu32InstanceChannelId );

void eMcem_Erm_Init( const eMcem_ConfigType *pConfigPtr );

Std_ReturnType eMcem_Erm_GetErrType( eMcem_ChannelType nChannelId, uint32 u32InstanceId, uint32 u32InstanceChannelId, eMcem_MemErrInfoType *pInfo );

void eMcem_Erm_ClrErrType( uint32 u32InstanceId, uint32 u32InstanceChannelId, eMcem_MemErrInfoType *pInfo );

void eMcem_Erm_GetErrAddr( uint32 u32InstanceId, uint32 u32InstanceChannelId, eMcem_MemErrInfoType *pInfo );

void eMcem_Erm_GetErrSyndrome( uint32 u32InstanceId, uint32 u32InstanceChannelId, eMcem_MemErrInfoType *pInfo );

uint8 eMcem_Erm_GetCorrErrCnt( eMcem_ChannelType nChannelId );

void eMcem_Erm_ClrCorrErrCnt( eMcem_ChannelType nChannelId );

void eMcem_Erm_LockResource(void);

void eMcem_Erm_UnlockResource(void);

void eMcem_Erm_CorrectCorrErr( uint32 u32Addr );

#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* EMCEM_ERM_H */
/** @} */
