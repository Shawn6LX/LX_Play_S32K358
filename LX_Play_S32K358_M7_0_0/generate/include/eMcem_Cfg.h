/**
*   @file    eMcem_Cfg.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Configuration Header.
*   @details Contains declarations of the eMcem configuration.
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
*   Copyright 2019-2024 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_CFG_H
#define EMCEM_CFG_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "S32_SAF_Version.h"
#include "eMcem_Types_Ext.h"
#include "eMcem_XbicApi.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_CFG_SW_MAJOR_VERSION             1
#define EMCEM_CFG_SW_MINOR_VERSION             0
#define EMCEM_CFG_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SAF version header file are of the same software version */
#if ((EMCEM_CFG_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_CFG_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_CFG_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_Cfg.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


/*=================================================================================================
*                                      DEFINES AND MACROS
=================================================================================================*/
/**
 * @brief Availability of test API for sCheck module. sCheck module needs to be present in configuration to enable this option.
 */
#define EMCEM_TEST_API_AVAILABLE        (STD_OFF)

/**
 * @brief Enable/Disable SW Reco invocation. Mode Selector module needs to be present in configuration to allow enabling of this option (sReco module is always present together with mSel module).
 */
#define EMCEM_SW_RECO_ENABLED           (STD_OFF)

/**
 * @brief Enable/Disable fault statistics. Mode Selector module needs to be present in configuration to allow enabling of this option.
 */
#define EMCEM_FAULT_STATISTICS_ENABLED  (STD_OFF)

/**
 * @brief Enable/Disable FCCU debug mode.
 */
#define EMCEM_FCCU_DEBUG_MODE_ENABLED   (STD_OFF)

/**
 * @brief Enable/Disable extended diagnostics.
 */
#define EMCEM_EXT_DIAG_ENABLED          (STD_OFF)

/**
 * @brief Enable/Disable RTD RM module invocation. RTD RM module needs to be present in configuration to allow enabling of this option.
 */
#define EMCEM_RTD_RM_ENABLED            (STD_ON)

/*=================================================================================================
*                                             ENUMS
=================================================================================================*/


/*=================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
=================================================================================================*/
/**
 * @brief    Configuration struct type.
 * @details  eMCEM Driver configuration structure type.
 */
typedef struct
{
    const eMcem_NotifyVoidType         CfgToNotification;   /**< @brief Configuration Timeout Notification function. */
    const eMcem_ConfigurationLockType  CfgLockType;         /**< @brief FCCU Configuration Lock Type . */
    const eMcem_Fccu_ConfigType        *FccuConfig;         /**< @brief FCCU Configuration. */
    const eMcem_Dcm_ConfigType         *DcmConfig;          /**< @brief DCM Configuration. */
} eMcem_ConfigType;

/*=================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
=================================================================================================*/
#define EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "eMcem_MemMap.h"

/**
* @brief      eMCEM configuration structures.
*/
extern const eMcem_ConfigType eMcem_Config_0;

#define EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "eMcem_MemMap.h"

#define EMCEM_START_SEC_CONST_32
#include "eMcem_MemMap.h"

/**
* @brief      Array for masking out FCCU reserved faults.
*/
extern const uint32 eMcem_au32StaticFaultMasks[9U];

#define EMCEM_STOP_SEC_CONST_32
#include "eMcem_MemMap.h"

#define EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
#include "eMcem_MemMap.h"

/**
* @brief      eMCEM pointer to configuration structure.
*/
extern const eMcem_ConfigType *eMcem_pConfigPtr;

#define EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
#include "eMcem_MemMap.h"

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define EMCEM_START_SEC_CODE
#include "eMcem_MemMap.h"

/* Default Alarm Handler function */
extern eMcem_ErrRecoveryType eMcemDefaultAlarmHandler( eMcem_FaultType nFaultId );

#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"


#ifdef __cplusplus
}
#endif

#endif  /* EMCEM_CFG_H */

/** @} */

