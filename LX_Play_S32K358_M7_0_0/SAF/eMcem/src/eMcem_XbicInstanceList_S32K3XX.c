/**
*   @file    eMcem_XbicInstanceList_S32K3XX.c
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Specific XBIC instances source.
*   @details Contains specific XBIC instances data for eMcem module.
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
*   Copyright 2020-2025 NXP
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
#include "eMcem_XbicInstanceList_Ext.h"
#include "eMcem_Xbic_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_XBICINSTANCELIST_S32K3XX_SW_MAJOR_VERSION_C               1
#define EMCEM_XBICINSTANCELIST_S32K3XX_SW_MINOR_VERSION_C               0
#define EMCEM_XBICINSTANCELIST_S32K3XX_SW_PATCH_VERSION_C               6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_XBICINSTANCELIST_S32K3XX_SW_MAJOR_VERSION_C != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_XBICINSTANCELIST_S32K3XX_SW_MINOR_VERSION_C != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_XBICINSTANCELIST_S32K3XX_SW_PATCH_VERSION_C != S32_SAF_SW_PATCH_VERSION))
#error "Software Version Numbers of eMcem_XbicInstanceList_S32K3XX.c and S32_SPD version are different"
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
#define EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
#include "eMcem_MemMap.h"

eMcem_Xbic_TagType *eMcem_Xbic_arrInstances[EMCEM_XBIC_INSTANCE_COUNT] =
{
#if( ( SAFETY_BASE_S32K310 == 1 ) || ( SAFETY_BASE_S32K311 == 1 ) || ( SAFETY_BASE_S32K312 == 1 ) )
    &XBIC_MAIN
#elif( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
       ( SAFETY_BASE_S32K358 == 1 ) \
     )
    &XBIC_MAIN,
    &XBIC_PERIPHERAL,
    &XBIC_EDMA,
    &XBIC_PRAM_TCM
#elif( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
    &XBIC_MAIN,
    &XBIC_PERIPHERAL,
    &XBIC_EDMA,
    &XBIC_M7_TCM,
    &XBIC_PRAM_TCM,
    &XBIC_AXBS_ACE_HSE,
    &XBIC_AXBS_ACE
#elif( ( SAFETY_BASE_S32K374 == 1 ) || ( SAFETY_BASE_S32K376 == 1 ) || ( SAFETY_BASE_S32K394 == 1 ) || ( SAFETY_BASE_S32K396 == 1 ) || \
       ( SAFETY_BASE_S32K364 == 1 ) || ( SAFETY_BASE_S32K366 == 1 ) \
     )
    &XBIC_AXBS,
    &XBIC_AXBS_PERI,
    &XBIC_AXBS_EDMA,
    &XBIC_AXBS_TCM,
    &EDMA1_XBIC,
    &ZIPWIRE_XBIC
#else /* S32K314, S32K322, S32K324, S32K341, S32K342, S32K344 */
    &XBIC_MAIN,
    &XBIC_PERIPHERAL,
    &XBIC_EDMA,
    &XBIC_M7_TCM
#endif
};

#define EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "eMcem_MemMap.h"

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
