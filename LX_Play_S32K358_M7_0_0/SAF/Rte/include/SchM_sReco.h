/**
*   @file    SchM_sCheck.h
*   @version 1.0.6
*
*   @brief   S32_SPD Rte - module interface
*   @details This file contains the functions prototypes and data types of the S32_SPD Rte.
*            This file contains sample code only. It is not part of the production code deliverables.
*
*   @addtogroup RTE_MODULE
*   @{
*/
/*==================================================================================================
*   Project              : S32_SPD
*   Platform             : CORTEXM
*
*   SW Version           : 1.0.6
*   Build Version        : S32_SAF_1_0_6_20250818
*
*   Copyright 2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by
*   NXP and may only be used strictly in accordance with the applicable license terms.
*   By expressly accepting such terms or by downloading, installing, activating and/or
*   otherwise using the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef SCHM_SRECO_H
#define SCHM_SRECO_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
*                                         INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"

/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/


/*==================================================================================================
*                                      FILE VERSION CHECKS
==================================================================================================*/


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
*                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/
#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"

#ifdef S32_SAF_TESTING_ENVIRONMENT
/**
@brief   This function checks that all entered exclusive areas were also exited.
@details This function checks that all entered exclusive areas were also exited. The check
         is done by verifying that all reentry_guard_* static variables are back to the
         zero value.

@param[in]     void             No input parameters
@return        Std_ReturnType   This function uses standard return type.
@retval        E_OK             Access to exclusive area was granted
@retval        E_NOT_OK         Access to exclusive area was not granted

@pre  None
@post None

@remarks Covers
@remarks Implements
*/
void SchM_Check_sReco(void);
#endif /*S32_SAF_TESTING_ENVIRONMENT*/

extern void SchM_Enter_sReco_SRECO_EXCLUSIVE_AREA_00(void);

extern void SchM_Exit_sReco_SRECO_EXCLUSIVE_AREA_00(void);

#define RTE_STOP_SEC_CODE
#include "Rte_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* SCHM_SRECO_H */

/** @} */
