/**
*   @file    eMcem_Types_Ext.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Types header.
*   @details Contains declarations of the eMcem types.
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
*   Copyright 2012-2016 Freescale
*   Copyright 2016, 2018-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_TYPES_EXT_H
#define EMCEM_TYPES_EXT_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "S32_SAF_Version.h"
#include "eMcem_MemErr_Types_Ext.h"
#include "eMcem_Types_S32K3XX.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_TYPES_EXT_SW_MAJOR_VERSION             1
#define EMCEM_TYPES_EXT_SW_MINOR_VERSION             0
#define EMCEM_TYPES_EXT_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_TYPES_EXT_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_TYPES_EXT_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_TYPES_EXT_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_Types_Ext.h and S32_SPD version are different"
#endif


/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/* Additional value indicating pending fault when returning from eMcem_Geterrors() */
#define E_FAULT_DETECTED          ((Std_ReturnType)2)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
/**
* @brief      eMCEM Driver State Enum.
* @details    Enumeration covering possible states of the driver.
*/
typedef enum
{
    EMCEM_S_UNINIT      = 0, /**< @brief eMCEM module has not been initialized. */
    EMCEM_S_INITIALIZED = 1, /**< @brief eMCEM module has been initialized without locking. */
    EMCEM_S_LOCKED      = 2  /**< @brief eMCEM module has been initialized and locked. */
} eMcem_StateType;

/**
* @brief      eMCEM Driver Configuration Lock Enum.
* @details    Configuration parameter for eMCEM configuration locking. Used at the end
*             of eMcem_Init() function.
*/
typedef enum
{
    EMCEM_NO_LOCK   = 0, /**< @brief Do not lock registers. */
    EMCEM_SOFT_LOCK = 1, /**< @brief Lock registers transiently. */
    EMCEM_HARD_LOCK = 2  /**< @brief Lock registers permanently. */
} eMcem_ConfigurationLockType;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/**
 * @brief     Typedef of notification function which does not have input parameters.
 * @details   Used for Configuration Timeout Notification function where the user can handle
 *            the situation in which the FCCU leaves CONFIG state because of the configuration
 *            timeout.
 */
typedef void (*eMcem_NotifyVoidType)(void);

/**
* @brief      Fault container struct type.
* @details    Container for storing errors.
*/
typedef struct
{
    Std_ReturnType                nErrorStatus; /**< @brief Stored return value of eMcem_GetErrors(). */
    eMcem_FaultArrayContainerType au32Faults;   /**< @brief Aggregated fault status container. */
} eMcem_FaultContainerType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* EMCEM_TYPES_EXT_H */
/** @} */
