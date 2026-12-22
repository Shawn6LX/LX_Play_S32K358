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
*   @file    Wdg_fs26_Ip_Types.h
*   @version 7.0.0
*
*   @brief   AUTOSAR Wdg_43_fs26 - Wdg_fs26_Ip Types.
*   @details Contains the Wdg Fs26 Types that are exported
*
*   @addtogroup Wdg_fs26_IP
*   @{
*/

#ifndef WDG_FS26_IP_TYPES_H
#define WDG_FS26_IP_TYPES_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define WDG_FS26_IP_TYPES_VENDOR_ID                    43
#define WDG_FS26_IP_TYPES_AR_RELEASE_MAJOR_VERSION     4
#define WDG_FS26_IP_TYPES_AR_RELEASE_MINOR_VERSION     9
#define WDG_FS26_IP_TYPES_AR_RELEASE_REVISION_VERSION  0
#define WDG_FS26_IP_TYPES_SW_MAJOR_VERSION             7
#define WDG_FS26_IP_TYPES_SW_MINOR_VERSION             0
#define WDG_FS26_IP_TYPES_SW_PATCH_VERSION             0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Std_Types header file are of the same Autosar version */
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    #if ((WDG_FS26_IP_TYPES_AR_RELEASE_MAJOR_VERSION != STD_AR_RELEASE_MAJOR_VERSION) || \
         (WDG_FS26_IP_TYPES_AR_RELEASE_MINOR_VERSION != STD_AR_RELEASE_MINOR_VERSION))
        #error "AutoSar Version Numbers of Wdg_fs26_Ip_Types.h and Std_Types.h are different"
    #endif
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
*                                          STRUCTURES
==================================================================================================*/
/**
* @brief  This enumerated type will contain the FS26 device states.
*
* @pre To define WDG_GETVERSION_ID, WDG_VERSION_INFO_API has to be equal to STD_ON
*/
typedef enum
{
    WDG_FS26_FS_STATES_DEBUG_ENTRY  = 0x00U, /**< Sbc is currently in DEBUG ENTRY phase */
    WDG_FS26_FS_STATES_MONITORING   = 0x01U, /**< Sbc is currently in ENABLE MONITORING phase */
    WDG_FS26_FS_STATES_RSTB_RELEASE = 0x02U, /**< Sbc is currently in RSTB RELEASE phase */
    WDG_FS26_FS_STATES_INIT_FS      = 0x03U, /**< Sbc is currently in FS_INIT phase */
    WDG_FS26_FS_STATES_FS0B_ASSERT  = 0x04U, /**< Sbc is currently in FS0B NOT RELEASED phase */
    WDG_FS26_FS_STATES_NORMAL_FS    = 0x05U, /**< Sbc is currently in NORMAL_FS phase */
    WDG_FS26_FS_STATES_INVALID      = 0x06U  /**< Sbc did not respond or an error occured */
} Wdg_fs26_Ip_SbcStateType;
/**
* @brief          Watchdog configuration.
* @details        Contains the information related to the hardware setup for Wdg external device.
*/
typedef struct
{
    /** @brief FS_I_WD_CFG register. */
    uint16 u16WatchdogConfigReg;
    /** @brief FS_WDW_DURATION register. */
    uint16 u16WatchdogDurationReg;
    /** @brief FS_WD_TOKEN register. */
    uint16 u16WatchdogSeedReg;
    /** @brief Timer value. */
    uint32 u32TimerValue;
} Wdg_fs26_Ip_ConfigType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* WDG_FS26_IP_TYPES_H */

/** @} */
