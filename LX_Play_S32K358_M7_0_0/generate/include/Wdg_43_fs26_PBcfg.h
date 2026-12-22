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
* @file       Wdg_43_fs26__PBcfg.h
* @version    7.0.0
*
* @brief      AUTOSAR Wdg_43_fs26 - Wdg_fs26 configuration header file
* @details    This file is the header containing all the extern declaration for Wdg_fs26
*             module configuration(s).
*
* @addtogroup  Wdg_fs26_HLD
* @{
*/


#ifndef WDG_43_FS26_PBCFG_H
#define WDG_43_FS26_PBCFG_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define WDG_43_FS26_VENDOR_ID_PBCFG_H                    43
#define WDG_43_FS26_MODULE_ID_PBCFG_H                    102
#define WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_PBCFG_H     4
#define WDG_43_FS26_AR_RELEASE_MINOR_VERSION_PBCFG_H     9
#define WDG_43_FS26_AR_RELEASE_REVISION_VERSION_PBCFG_H  0
#define WDG_43_FS26_SW_MAJOR_VERSION_PBCFG_H             7
#define WDG_43_FS26_SW_MINOR_VERSION_PBCFG_H             0
#define WDG_43_FS26_SW_PATCH_VERSION_PBCFG_H             0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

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
*                                STRUCTURES AND OTHERS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
/* Driver configuration
   This structure is used as a parameter for Wdg_43_fs26_Init function */
#define WDG_43_FS26_CONFIG_PB \
    extern const Wdg_43_fs26_ConfigType Wdg_fs26_xConfigPredefined;
/*==================================================================================================
*                                   FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* WDG_43_FS26_PBCFG_H */

/** @} */

