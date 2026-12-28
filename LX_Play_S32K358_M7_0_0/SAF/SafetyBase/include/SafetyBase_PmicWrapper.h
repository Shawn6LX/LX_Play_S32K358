/**
*   @file    SafetyBase_PmicWrapper.h
*   @version 1.0.6
*
*   @brief   Safety SDK SafetyBase - PMIC wrapper.
*   @details This file provides wrapper functions to access PMIC driver.
*
*   @addtogroup SAFETY_BASE_COMPONENT
*   @{
*/
/*==================================================================================================
*   Project              : S32_SPD
*   Platform             : CORTEXM
*
*   SW Version           : 1.0.6
*   Build Version        : S32_SAF_1_0_6_20250818
*
*   Copyright 2017-2019 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be used strictly
*   in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef SBASE_PMIC_WRAPPER_H
#define SBASE_PMIC_WRAPPER_H

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @page misra_violations MISRA-C:2012 violations
 *
 * @section safetybase_pmic_wrapper_h_REF0410
 * Violates MISRA 2012 Required Rule 4.10, Inclusion of "sBase_MemMap.h" is required here because
 * of its functionality.
 */


/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "S32_SAF_Version.h"
#include "SafetyBase_Cfg.h"
#include "Std_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define SBASE_PMIC_SW_MAJOR_VERSION             1
#define SBASE_PMIC_SW_MINOR_VERSION             0
#define SBASE_PMIC_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((SBASE_PMIC_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (SBASE_PMIC_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (SBASE_PMIC_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
#error "Software Version Numbers of SafetyBase_PmicWrapper.h and S32_SPD version are different"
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
/**
 * @brief    Interface destination selection.
 * @details  The enum with interface destination possibilities.
 */
typedef enum
{
    SBASE_PMIC_MAIN_UNIT       = 0x0U,   /**< @brief Interface with the Main Unit.      */
    SBASE_PMIC_FAIL_SAFE_UNIT  = 0x1U    /**< @brief Interface with the Fail-Safe Unit. */

} sBase_Pmic_InterfaceDstType;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define SBASE_START_SEC_CODE
/* @violates @ref safetybase_pmic_wrapper_h_REF0410 */
#include "sBase_MemMap.h"

Std_ReturnType sBase_Pmic_ReadRegister(const sBase_Pmic_InterfaceDstType eDestination, const uint32 u32RegAddr, uint16 * pu16ValueOut);

#define SBASE_STOP_SEC_CODE
/* @violates @ref safetybase_pmic_wrapper_h_REF0410 */
#include "sBase_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /*SBASE_PMIC_WRAPPER_H*/

/** @} */
