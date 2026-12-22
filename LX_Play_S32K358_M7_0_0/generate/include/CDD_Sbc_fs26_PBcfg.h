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
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly
*   accepting such terms or by downloading, installing, activating and/or otherwise
*   using the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to be
*   bound by the applicable license terms, then you may not retain, install,
*   activate or otherwise use the software.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/
#ifndef CDD_SBC_FS26_PBCFG_H
#define CDD_SBC_FS26_PBCFG_H

/**
*   @file    CDD_Sbc_fs26_PBcfg.h
*   @version 7.0.0
*
*   @brief   CDD Sbc_fs26 - Sbc_fs26 configuration header file.
*   @details This file is the header containing all the extern declaration for Sbc_fs26
*            module configuration(s).
*   @addtogroup CDD_SBC_FS26_DRIVER
*   @{
*/
#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
* 4) user callback header files
==================================================================================================*/

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define SBC_FS26_VENDOR_ID_PBCFG_H                    43
#define SBC_FS26_MODULE_ID_PBCFG_H                    255
#define SBC_FS26_AR_RELEASE_MAJOR_VERSION_PBCFG_H     4
#define SBC_FS26_AR_RELEASE_MINOR_VERSION_PBCFG_H     9
#define SBC_FS26_AR_RELEASE_REVISION_VERSION_PBCFG_H  0
#define SBC_FS26_SW_MAJOR_VERSION_PBCFG_H             7
#define SBC_FS26_SW_MINOR_VERSION_PBCFG_H             0
#define SBC_FS26_SW_PATCH_VERSION_PBCFG_H             0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                            ENUMS
==================================================================================================*/

/*==================================================================================================
*                               STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
#define SBC_FS26_CONFIG_PB \
    extern const Sbc_fs26_ConfigType Sbc_fs26_xConfigPredefined;

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
/**
* @brief            Export the watchdog refresh checking callout function configured by the user.
*/
extern void Sbc_WdgRefresh_ErrorNotification(const uint16 u16RegValue);

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* CDD_SBC_FS26_PBCFG_H */

