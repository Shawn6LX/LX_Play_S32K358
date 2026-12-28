/**
*   @file    eMcem_ErmChannels_S32K3E.c
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Specific ERM channels source.
*   @details Contains specific ERM error channels data for eMcem module.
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
*   Copyright 2018-2022, 2024 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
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
#include "eMcem_ErmChannels_Ext.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_ERMCHANNELS_S32K3E_SW_MAJOR_VERSION_C               1
#define EMCEM_ERMCHANNELS_S32K3E_SW_MINOR_VERSION_C               0
#define EMCEM_ERMCHANNELS_S32K3E_SW_PATCH_VERSION_C               6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_ERMCHANNELS_S32K3E_SW_MAJOR_VERSION_C != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_ERMCHANNELS_S32K3E_SW_MINOR_VERSION_C != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_ERMCHANNELS_S32K3E_SW_PATCH_VERSION_C != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_ErmChannels_S32K3E.c and S32_SPD version are different"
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
*                                      GLOBAL CONSTANTS
==================================================================================================*/
#if( ( SAFETY_BASE_S32K364 == 1 ) || ( SAFETY_BASE_S32K366 == 1 ) || ( SAFETY_BASE_S32K374 == 1 ) || ( SAFETY_BASE_S32K376 == 1 ) || \
     ( SAFETY_BASE_S32K394 == 1 ) || ( SAFETY_BASE_S32K396 == 1 ) \
   )

#define EMCEM_START_SEC_CONST_8
#include "eMcem_MemMap.h"

/* Channel count per each instance */
const uint8 au8ChannelsPerInstance[EMCEM_ERM_INSTANCE_COUNT] = { 24U, 24U };

#define EMCEM_STOP_SEC_CONST_8
#include "eMcem_MemMap.h"

#define EMCEM_START_SEC_CONST_32
#include "eMcem_MemMap.h"

/* Array of ERM instance base addresses */
const uint32 au32InstanceBaseAddr[EMCEM_ERM_INSTANCE_COUNT] =
{
    0x4025C000UL, /* ACP_ERM_0 */
    0x4000C000UL  /* ACP_ERM_1 */
};

/* Arrays of provided info per channel */
const uint32 au32SCStatusProvidedMask[EMCEM_ERM_MASK_SIZE] =
{
    0x3C0FFFFFUL, 0x0000FF1CUL
};
const uint32 au32NCStatusProvidedMask[EMCEM_ERM_MASK_SIZE] =
{
    0x3C0FFFFFUL, 0x0000FF1CUL
};
const uint32 au32AddrProvidedMask[EMCEM_ERM_MASK_SIZE]     =
{
    0x000FFC03UL, 0x0000FF1CUL
};
const uint32 au32SynProvidedMask[EMCEM_ERM_MASK_SIZE]      =
{
    0x0001FC03UL, 0x0000FD1CUL
};

#define EMCEM_STOP_SEC_CONST_32
#include "eMcem_MemMap.h"

#endif /* S32K364, S32K366, S32K374, S32K376, S32K394, S32K396 */

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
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
