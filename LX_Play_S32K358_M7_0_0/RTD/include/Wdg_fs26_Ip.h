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
*   @file    Wdg_fs26_Ip.h
*   @version 7.0.0
*   @brief   AUTOSAR Wdg_43_fs26 - Watchdog External (WDG_EXT) for FS26 device
*   @details Contains functions for accessing Fs26 device from the WDG driver perspective
*
*   @addtogroup  Wdg_fs26_IP
*   @{
*/

#ifndef WDG_FS26_IP_H
#define WDG_FS26_IP_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Wdg_fs26_Ip_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define WDG_FS26_IP_VENDOR_ID                       43
#define WDG_FS26_IP_AR_RELEASE_MAJOR_VERSION        4
#define WDG_FS26_IP_AR_RELEASE_MINOR_VERSION        9
#define WDG_FS26_IP_AR_RELEASE_REVISION_VERSION     0
#define WDG_FS26_IP_SW_MAJOR_VERSION                7
#define WDG_FS26_IP_SW_MINOR_VERSION                0
#define WDG_FS26_IP_SW_PATCH_VERSION                0

/*==================================================================================================
*                                    FILE VERSION CHECKS
==================================================================================================*/

/* Check if current file and Wdg_fs26_Ip_Types header file are of the same vendor */
#if (WDG_FS26_IP_VENDOR_ID != WDG_FS26_IP_TYPES_VENDOR_ID)
    #error "Wdg_fs26_Ip.h and Wdg_fs26_Ip_Types.h have different vendor ids"
#endif

/* Check if source file and Wdg_fs26_Ip_Types header file are of the same Autosar version */
#if ((WDG_FS26_IP_AR_RELEASE_MAJOR_VERSION    != WDG_FS26_IP_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_FS26_IP_AR_RELEASE_MINOR_VERSION    != WDG_FS26_IP_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (WDG_FS26_IP_AR_RELEASE_REVISION_VERSION != WDG_FS26_IP_TYPES_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Wdg_fs26_Ip.h and Wdg_fs26_Ip_Types.h are different"
#endif

/* Check if source file and Wdg_fs26_Ip_Types header file are of the same Software version */
#if ((WDG_FS26_IP_SW_MAJOR_VERSION != WDG_FS26_IP_TYPES_SW_MAJOR_VERSION) || \
     (WDG_FS26_IP_SW_MINOR_VERSION != WDG_FS26_IP_TYPES_SW_MINOR_VERSION) || \
     (WDG_FS26_IP_SW_PATCH_VERSION != WDG_FS26_IP_TYPES_SW_PATCH_VERSION))
    #error "Software Version Numbers of Wdg_fs26_Ip.h and Wdg_fs26_Ip_Types.h are different"
#endif

/* Check if current file and Wdg_43_fs26_Cfg header file are of the same vendor */
#if (WDG_FS26_IP_VENDOR_ID != WDG_43_FS26_VENDOR_ID_CFG_H)
    #error "Wdg_fs26_Ip.h and Wdg_43_fs26_Cfg.h have different vendor ids"
#endif

/* Check if source file and Wdg_43_fs26_Cfg header file are of the same Autosar version */
#if ((WDG_FS26_IP_AR_RELEASE_MAJOR_VERSION    != WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_CFG_H) || \
     (WDG_FS26_IP_AR_RELEASE_MINOR_VERSION    != WDG_43_FS26_AR_RELEASE_MINOR_VERSION_CFG_H) || \
     (WDG_FS26_IP_AR_RELEASE_REVISION_VERSION != WDG_43_FS26_AR_RELEASE_REVISION_VERSION_CFG_H))
    #error "AutoSar Version Numbers of Wdg_fs26_Ip.h and Wdg_43_fs26_Cfg.h are different"
#endif

/* Check if source file and Wdg_43_fs26_Cfg header file are of the same Software version */
#if ((WDG_FS26_IP_SW_MAJOR_VERSION != WDG_43_FS26_SW_MAJOR_VERSION_CFG_H) || \
     (WDG_FS26_IP_SW_MINOR_VERSION != WDG_43_FS26_SW_MINOR_VERSION_CFG_H) || \
     (WDG_FS26_IP_SW_PATCH_VERSION != WDG_43_FS26_SW_PATCH_VERSION_CFG_H))
    #error "Software Version Numbers of Wdg_fs26_Ip.h and Wdg_43_fs26_Cfg.h are different"
#endif

/*==================================================================================================
*                                           CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                 STRUCTURES AND OTHER S
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/
#ifdef WDG_43_FS26_ROM
    #if (WDG_43_FS26_ROM == 1U)
        #define WDG_43_FS26_START_SEC_CODE
    #endif
#else
    #if (WDG_43_FS26_RAM == 0U)
        #define WDG_43_FS26_START_SEC_RAMCODE
    #endif
#endif
/**
* @brief Include Memory mapping specification
*/
#include "Wdg_43_fs26_MemMap.h"

/**
*   @brief   This function initializes the hardware of WDG module.
*   @details Sets up the values such as timeout value
*
*   @param[in]      pConfigPtr      Pointer to configuration set.
*
*   @return              Std_ReturnType
*   @retval  E_OK        Mode switch executed completely and successfully.
*   @retval  E_NOT_OK    The mode switch encountered errors.
*/
Std_ReturnType Wdg_fs26_Ip_Init(const Wdg_fs26_Ip_ConfigType * pConfigPtr);

/**
*   @brief   This function switches the mode for Wdg_fs26 module
*   @details Sets up the values such as timeout value
*
*   @param[in]      pConfigPtr      Pointer to configuration set.
*
*   @return              Std_ReturnType
*   @retval  E_OK        Mode switch executed completely and successfully.
*   @retval  E_NOT_OK    The mode switch encountered errors.
*/
Std_ReturnType Wdg_fs26_Ip_SetMode(const Wdg_fs26_Ip_ConfigType * pConfigPtr);

/**
*   @brief   This function triggers the external watchdog hardware.
*   @details Writes the trigger sequence on the hardware
*
*   @param[in]      void
*
*
*   @return void
*
*   @pre The Wdg module's environment shall make sure that the Wdg module has
*      been initialized before the Wdg_Trigger routine is called (Req: WDG104)
*/
void Wdg_fs26_Ip_Trigger(void);

/**
*   @brief   This function indicate the current Sbc's state
*   @details Writes the trigger sequence on the hardware
*
*   @param[in]      void
*
*
*   @return void
*/
Wdg_fs26_Ip_SbcStateType Wdg_fs26_Ip_SbcState(void);

#ifdef WDG_43_FS26_ROM
    #if (WDG_43_FS26_ROM == 1U)
        #define WDG_43_FS26_STOP_SEC_CODE
    #endif
#else
    #if (WDG_43_FS26_RAM == 0U)
        #define WDG_43_FS26_STOP_SEC_RAMCODE
    #endif
#endif
/**
* @brief Include Memory mapping specification
*/
#include "Wdg_43_fs26_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* WDG_FS26_IP_H */

/** @} */
