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
* @file       Wdg_43_fs26_Cfg.h
* @implements Wdg_43_fs26_Cfg.h_Artifact
* @version    7.0.0
*
* @brief      AUTOSAR Wdg_43_fs26 - Contains the implementation of the Watchdog API
* @details    It contains the layer requested by autosar. The functions are independent of
*               hardware settings.
*
* @addtogroup  Wdg_fs26_HLD
* @{
*/


#ifndef WDG_43_FS26_CFG_H
#define WDG_43_FS26_CFG_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Mcal.h"
#include "Wdg_43_fs26_PBcfg.h"
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define WDG_43_FS26_VENDOR_ID_CFG_H                    43
#define WDG_43_FS26_MODULE_ID_CFG_H                    102
#define WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_CFG_H     4
#define WDG_43_FS26_AR_RELEASE_MINOR_VERSION_CFG_H     9
#define WDG_43_FS26_AR_RELEASE_REVISION_VERSION_CFG_H  0
#define WDG_43_FS26_SW_MAJOR_VERSION_CFG_H             7
#define WDG_43_FS26_SW_MINOR_VERSION_CFG_H             0
#define WDG_43_FS26_SW_PATCH_VERSION_CFG_H             0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
/* Check if Wdg_43_fs26 configuration header file and Mcal header file are of the same Autosar version */
#if ((WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_CFG_H != MCAL_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_43_FS26_AR_RELEASE_MINOR_VERSION_CFG_H != MCAL_AR_RELEASE_MINOR_VERSION))
    #error "AutoSar Version Numbers of Wdg_43_fs26_Cfg.h and Mcal.h are different"
#endif
#endif

/* Check if Wdg_43_fs26_PBcfg header file and Wdg_43_fs26 configuration header file are of the same vendor */
#if (WDG_43_FS26_VENDOR_ID_PBCFG_H != WDG_43_FS26_VENDOR_ID_CFG_H)
    #error "Wdg_43_fs26_PBcfg.h and Wdg_43_fs26_Cfg.h have different vendor IDs"
#endif
/* Check if Wdg_43_fs26_PBcfg header file and Wdg_43_fs26 configuration header file are of the same module */
#if (WDG_43_FS26_MODULE_ID_PBCFG_H != WDG_43_FS26_MODULE_ID_CFG_H)
    #error "Wdg_43_fs26_PBcfg.h and Wdg_43_fs26_Cfg.h have different module IDs"
#endif
/* Check if Wdg_43_fs26_PBcfg header file and Wdg_43_fs26 configuration header file are of the same Autosar version */
#if ((WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_PBCFG_H != WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_CFG_H) || \
     (WDG_43_FS26_AR_RELEASE_MINOR_VERSION_PBCFG_H != WDG_43_FS26_AR_RELEASE_MINOR_VERSION_CFG_H) || \
     (WDG_43_FS26_AR_RELEASE_REVISION_VERSION_PBCFG_H != WDG_43_FS26_AR_RELEASE_REVISION_VERSION_CFG_H))
    #error "AutoSar Version Numbers of Wdg_43_fs26_PBcfg.h and Wdg_43_fs26_Cfg.h are different"
#endif
/* Check if Wdg_43_fs26_PBcfg header file and Wdg_43_fs26 configuration header file are of the same software version */
#if ((WDG_43_FS26_SW_MAJOR_VERSION_PBCFG_H != WDG_43_FS26_SW_MAJOR_VERSION_CFG_H) || \
     (WDG_43_FS26_SW_MINOR_VERSION_PBCFG_H != WDG_43_FS26_SW_MINOR_VERSION_CFG_H) || \
     (WDG_43_FS26_SW_PATCH_VERSION_PBCFG_H != WDG_43_FS26_SW_PATCH_VERSION_CFG_H))
    #error "Software Version Numbers of Wdg_43_fs26_PBcfg.h and Wdg_43_fs26_Cfg.h are different"
#endif

/*==================================================================================================
*                                       GLOBAL CONSTANTS
==================================================================================================*/
#define WDG_43_FS26_CONFIG_EXT \
    WDG_43_FS26_CONFIG_PB
/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/**
* @brief This define indicate the number of HW IPs available on the Platform
*/
#define WDG_43_FS26_NO_OF_INSTANCES                   (1U)

/**
* @brief Compile switch to enable/disable development error detection for this module
*/
#define WDG_43_FS26_DEV_ERROR_DETECT                  (STD_ON)

/**
* @brief Compile switch to allow/forbid disabling the watchdog during runtime
*/
#define WDG_43_FS26_DISABLE_ALLOWED                   (STD_ON)

/**
* @brief Switch to globaly enable/disable the production error reporting.
*/
#define WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS   (STD_ON)

/**
* @brief This variable will indicate the Wdg Initial Timeout parameter in miliseconds
*/
#define WDG_43_FS26_INITIAL_TIMEOUT_U16               ((uint16)5000)

/**
* @brief This variable will indicate the Wdg Max Timeout parameter in miliseconds
*/
#define WDG_43_FS26_MAX_TIMEOUT_U16                   ((uint16)60000)

/**
* @@brief This define indicates if servicing the Wdg hardware directly, without an external trigger, is allowed.
*/
#define WDG_43_FS26_DIRECT_SERVICE                    (STD_OFF)

/**
* @brief Adds or removes the service Wdg_43_fs26_GetVersionInfo() from the code.
*/
#define WDG_43_FS26_VERSION_INFO_API                  (STD_ON)

#define WDG_43_FS26_RAM                               (0U)
/**
* @brief Pre-compile Support.
*/
#define WDG_43_FS26_PRECOMPILE_SUPPORT                (STD_ON)

#define WDG_43_FS26_ENABLE_USER_MODE_SUPPORT                (STD_OFF)
/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHERS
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

#endif /* WDG_43_FS26_CFG_H */
/** @} */

