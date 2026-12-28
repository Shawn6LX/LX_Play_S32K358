/**
*   @file    eMcem_ErmChannels_Ext.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - ERM channels header.
*   @details Contains declarations of ERM channels arrays for eMcem module.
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

#ifndef EMCEM_ERMCHANNELS_EXT_H
#define EMCEM_ERMCHANNELS_EXT_H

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
#include "SafetyBase_Cfg.h"
#if (SAFETY_BASE_S32K3E)
#include "eMcem_ErmChannels_S32K3E.h"
#else
#include "eMcem_ErmChannels_S32K3XX.h"
#endif

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_ERMCHANNELS_EXT_SW_MAJOR_VERSION             1
#define EMCEM_ERMCHANNELS_EXT_SW_MINOR_VERSION             0
#define EMCEM_ERMCHANNELS_EXT_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_ERMCHANNELS_EXT_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_ERMCHANNELS_EXT_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_ERMCHANNELS_EXT_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_ErmChannels_Ext.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/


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
#define EMCEM_START_SEC_CONST_8
#include "eMcem_MemMap.h"

extern const uint8 au8ChannelsPerInstance[EMCEM_ERM_INSTANCE_COUNT];


#define EMCEM_STOP_SEC_CONST_8
#include "eMcem_MemMap.h"

#define EMCEM_START_SEC_CONST_32
#include "eMcem_MemMap.h"

/* Array of ERM instance base addresses */
extern const uint32 au32InstanceBaseAddr[EMCEM_ERM_INSTANCE_COUNT];

/* Arrays of provided info per channel */
extern const uint32 au32SCStatusProvidedMask[EMCEM_ERM_MASK_SIZE];
extern const uint32 au32NCStatusProvidedMask[EMCEM_ERM_MASK_SIZE];
extern const uint32 au32AddrProvidedMask[EMCEM_ERM_MASK_SIZE];
extern const uint32 au32SynProvidedMask[EMCEM_ERM_MASK_SIZE];
#if( SAFETY_BASE_S32K389 == 1 )
/** @brief Variable for address translation for S32K389 ERM_0 channels 17-20 */
extern const uint32 au32AddrTransOffsetPfc0[16U];
extern const uint32 au32AddrTransOffsetPfc1[16U];
#endif

#define EMCEM_STOP_SEC_CONST_32
#include "eMcem_MemMap.h"

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* EMCEM_ERMCHANNELS_EXT_H */
/** @} */
