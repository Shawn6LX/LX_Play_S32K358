/**
*   @file    SafetyBase_HseWrapper.h
*   @version 1.0.6
*
*   @brief   S32_SPD SafetyBase - HSE wrapper.
*   @details This file provides wrapper functions to access HSE driver.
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
*   Copyright 2020, 2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be used strictly
*   in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef SBASE_HSE_WRAPPER_H
#define SBASE_HSE_WRAPPER_H

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @page misra_violations MISRA-C:2012 violations
 *
 * @section safetybase_hse_wrapper_h_REF0410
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
#if (STD_ON == SAFETY_BASE_HSE_WRAPPER_SUPPORT)
 #include "hse_interface.h"
#endif /* ((STD_ON == SAFETY_BASE_HSE_WRAPPER_SUPPORT) */
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define SBASE_HSE_SW_MAJOR_VERSION             1
#define SBASE_HSE_SW_MINOR_VERSION             0
#define SBASE_HSE_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((SBASE_HSE_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (SBASE_HSE_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (SBASE_HSE_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
#error "Software Version Numbers of SafetyBase_HseWrapper.h and S32_SPD version are different"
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
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define SBASE_START_SEC_CODE
/* @violates @ref safetybase_hse_wrapper_h_REF0410 */
#include "sBase_MemMap.h"

#if (STD_ON == SAFETY_BASE_HSE_WRAPPER_SUPPORT)

/**
 * @brief Send synchronous request to the HSE over the specified MU
 *
 * @param[out]  u8MuId      Messaging Unit ID
 * @param[out]  pHseMsg     Pointer to the HSE service request structure to be forwarded to the HSE
 *
 * @return HSE service response status
 */
hseSrvResponse_t sBase_HseSrv_Request(uint8 u8MuId, hseSrvDescriptor_t * pHseMsg);

#endif /* (STD_ON == SAFETY_BASE_HSE_WRAPPER_SUPPORT) */

/**
 * @brief This function helps the host application sending to the Hse Firmware one or more of the events defined in hse_status_and_errors.h header file.
 *
 * @param[in]   HseHostEvent    Bit map of events that can be sent to Hse (see definition of hseHostEvent_t in hse_status_and_errors.h header file).
 *
 * @return  E_OK        Operation finished successfully
 *          E_NOT_OK    Operation failed
 */
Std_ReturnType sBase_SendHseEvent(uint32 HseHostEvent);

#define SBASE_STOP_SEC_CODE
/* @violates @ref safetybase_hse_wrapper_h_REF0410 */
#include "sBase_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /*SBASE_HSE_WRAPPER_H*/

/** @} */
