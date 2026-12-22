/*==================================================================================================
*   Project              : RTD AUTOSAR 4.9
*   Platform             : CORTEXM
*   Peripheral           : FS26
*   Dependencies         : 
*
*   Autosar Version      : 4.9.0
*   Autosar Revision     : ASR_REL_4_9_REV_0000
*   Autosar Conf.Variant :
*   SW Version           : 7.0.0
*   Build Version        : S32K3_RTD_7_0_0_D2605_ASR_REL_4_9_REV_0000_20260529
*
*   Copyright 2020 - 2026 NXP
*
==================================================================================================*/

/**
* @file    Wdg_43_fs26_CfgExt.h
* @version 7.0.0
*
* @brief   AUTOSAR Wdg_43_fs26 - Contains the implementation of the Watchdog API
* @details It contains GLOBAL CONSTANTS for Wdg_43_fs26_CfgExt.c
*
* @addtogroup  Wdg_fs26_HLD
* @{
*/


#ifndef WDG_43_FS26_CFG_EXT_H
#define WDG_43_FS26_CFG_EXT_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Wdg_43_fs26.h"
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define WDG_43_FS26_VENDOR_ID_CFG_EXT                    43
#define WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_CFG_EXT     4
#define WDG_43_FS26_AR_RELEASE_MINOR_VERSION_CFG_EXT     9
#define WDG_43_FS26_AR_RELEASE_REVISION_VERSION_CFG_EXT  0
#define WDG_43_FS26_SW_MAJOR_VERSION_CFG_EXT             7
#define WDG_43_FS26_SW_MINOR_VERSION_CFG_EXT             0
#define WDG_43_FS26_SW_PATCH_VERSION_CFG_EXT             0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Wdg_43_fs26 header file are of the same vendor */
#if (WDG_43_FS26_VENDOR_ID_CFG_EXT != WDG_43_FS26_VENDOR_ID)
    #error "Wdg_fs26_CfgExt.h and Wdg_43_fs26.h have different vendor ids"
#endif
/* Check if current file and Wdg_43_fs26 header file are of the same Autosar version */
#if ((WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_CFG_EXT    != WDG_43_FS26_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_43_FS26_AR_RELEASE_MINOR_VERSION_CFG_EXT    != WDG_43_FS26_AR_RELEASE_MINOR_VERSION) || \
     (WDG_43_FS26_AR_RELEASE_REVISION_VERSION_CFG_EXT != WDG_43_FS26_AR_RELEASE_REVISION_VERSION))
     #error "AutoSar Version Numbers of Wdg_fs26_CfgExt.h and Wdg_43_fs26.h are different"
#endif
/* Check if current file and Wdg_43_fs26 header file are of the same Software version */
#if ((WDG_43_FS26_SW_MAJOR_VERSION_CFG_EXT != WDG_43_FS26_SW_MAJOR_VERSION) || \
     (WDG_43_FS26_SW_MINOR_VERSION_CFG_EXT != WDG_43_FS26_SW_MINOR_VERSION) || \
     (WDG_43_FS26_SW_PATCH_VERSION_CFG_EXT != WDG_43_FS26_SW_PATCH_VERSION))
    #error "Software Version Numbers of Wdg_fs26_CfgExt.h and Wdg_43_fs26.h are different"
#endif

/*==================================================================================================
*                                       GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER S
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                   FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* WDG_43_FS26_CFG_EXT_H */
/** @} */

