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
* @file    Wdg_fs26_CfgExt.c
* @version 7.0.0
* @brief   AUTOSAR Wdg_43_fs26 - contains the data exported by the watchodg module
* @details Contains the information that will be exported by the module, as requested by Autosar.
*
* @addtogroup  Wdg_fs26_HLD
* @{
*/


#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Wdg_43_fs26_Cfg.h"
#include "Wdg_43_fs26_CfgExt.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define WDG_43_FS26_VENDOR_ID_CFG_EXT_C                    43
#define WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_CFG_EXT_C     4
#define WDG_43_FS26_AR_RELEASE_MINOR_VERSION_CFG_EXT_C     9
#define WDG_43_FS26_AR_RELEASE_REVISION_VERSION_CFG_EXT_C  0
#define WDG_43_FS26_SW_MAJOR_VERSION_CFG_EXT_C             7
#define WDG_43_FS26_SW_MINOR_VERSION_CFG_EXT_C             0
#define WDG_43_FS26_SW_PATCH_VERSION_CFG_EXT_C             0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Wdg_fs26_CfgExt header file are of the same vendor */
#if (WDG_43_FS26_VENDOR_ID_CFG_EXT_C != WDG_43_FS26_VENDOR_ID_CFG_EXT)
    #error "Wdg_fs26_CfgExt.c and Wdg_fs26_CfgExt.h have different vendor ids"
#endif

/* Check if source file Wdg_fs26_CfgExt Wdg header file are of the same Autosar version */
#if ((WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_CFG_EXT_C != WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_CFG_EXT) || \
     (WDG_43_FS26_AR_RELEASE_MINOR_VERSION_CFG_EXT_C != WDG_43_FS26_AR_RELEASE_MINOR_VERSION_CFG_EXT) || \
     (WDG_43_FS26_AR_RELEASE_REVISION_VERSION_CFG_EXT_C != WDG_43_FS26_AR_RELEASE_REVISION_VERSION_CFG_EXT))
    #error "AutoSar Version Numbers of Wdg_fs26_CfgExt.c and Wdg_fs26_CfgExt.h are different"
#endif
/* Check if source file Wdg_fs26_CfgExt Wdg header file are of the same Software version */
#if ((WDG_43_FS26_SW_MAJOR_VERSION_CFG_EXT_C != WDG_43_FS26_SW_MAJOR_VERSION_CFG_EXT) || \
     (WDG_43_FS26_SW_MINOR_VERSION_CFG_EXT_C != WDG_43_FS26_SW_MINOR_VERSION_CFG_EXT) || \
     (WDG_43_FS26_SW_PATCH_VERSION_CFG_EXT_C != WDG_43_FS26_SW_PATCH_VERSION_CFG_EXT))
    #error "Software Version Numbers of Wdg_fs26_CfgExt.c and Wdg_fs26_CfgExt.h are different"
#endif

/* Check if current file and Wdg_fs26_Cfg header file are of the same vendor */
#if (WDG_43_FS26_VENDOR_ID_CFG_EXT_C != WDG_43_FS26_VENDOR_ID_CFG_H)
    #error "Wdg_fs26_CfgExt.c and Wdg_fs26_CfgExt.h have different vendor ids"
#endif

/* Check if source file Wdg_fs26_Cfg header file are of the same Autosar version */
#if ((WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_CFG_EXT_C != WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_CFG_H) || \
     (WDG_43_FS26_AR_RELEASE_MINOR_VERSION_CFG_EXT_C != WDG_43_FS26_AR_RELEASE_MINOR_VERSION_CFG_H) || \
     (WDG_43_FS26_AR_RELEASE_REVISION_VERSION_CFG_EXT_C != WDG_43_FS26_AR_RELEASE_REVISION_VERSION_CFG_H))
    #error "AutoSar Version Numbers of Wdg_fs26_CfgExt.c and Wdg_fs26_CfgExt.h are different"
#endif
/* Check if source file Wdg_fs26_Cfg header file are of the same Software version */
#if ((WDG_43_FS26_SW_MAJOR_VERSION_CFG_EXT_C != WDG_43_FS26_SW_MAJOR_VERSION_CFG_H) || \
     (WDG_43_FS26_SW_MINOR_VERSION_CFG_EXT_C != WDG_43_FS26_SW_MINOR_VERSION_CFG_H) || \
     (WDG_43_FS26_SW_PATCH_VERSION_CFG_EXT_C != WDG_43_FS26_SW_PATCH_VERSION_CFG_H))
    #error "Software Version Numbers of Wdg_fs26_CfgExt.c and Wdg_fs26_CfgExt.h are different"
#endif
/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                       GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                       GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*                                     GLOBAL FUNCTIONS
==================================================================================================*/

#ifdef __cplusplus
}
#endif

/** @} */

