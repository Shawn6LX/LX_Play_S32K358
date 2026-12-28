/**
*   @file    SchM_sCheck.c
*   @version 1.0.6
*
*   @brief   S32_SPD Rte - module implementation
*   @details This module implements stubs for the S32_SPD Rte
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

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                         INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"
#include "SchM_sReco.h"
#ifdef S32_SAF_TESTING_ENVIRONMENT
#include "EUnit.h" /* EUnit Test Suite */
#endif

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                      FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL VARIABLES
==================================================================================================*/
static volatile uint32 reentry_guard_00 = 0; /**< @brief guard for the msr variable against overwrite*/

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
#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"


/*================================================================================================*/
/**
* @brief   This function is called to allow SRECO to enter the specific critical region.
* @details This is a local function stub only.
*
* @param[in]     void     No input parameters
* @return        Operation status:
*                E_OK        Critical region was entered
*                E_NOT_OK    Failed to enter critical region
*
* @pre  None
* @post None
*
*/
void SchM_Enter_sReco_SRECO_EXCLUSIVE_AREA_00(void)
{
    reentry_guard_00++;
}


/*================================================================================================*/
/**
* @brief   This function is called to allow SRECO to exit the specific critical region.
* @details This is a local function stub only.
*
* @param[in]     void     No input parameters
* @return        void     This function does not return anything
*
* @pre  None
* @post None
*
*/
void SchM_Exit_sReco_SRECO_EXCLUSIVE_AREA_00(void)
{
    reentry_guard_00--;
}


#ifdef S32_SAF_TESTING_ENVIRONMENT
/**
@brief   This function checks that all entered exclusive areas were also exited.
@details This function checks that all entered exclusive areas were also exited. The check
         is done by verifying that all reentry_guard_* static variables are back to the
         zero value.

@param[in]     void       No input parameters
@return        void       This function does not return a value. Test asserts are used instead.

@pre  None
@post None

@remarks Covers
@remarks Implements
*/
void SchM_Check_sReco(void)
{
    EU_ASSERT(0UL == reentry_guard_00);

    reentry_guard_00 = 0UL; /*reset reentry_guard_00 for the next test in the suite*/
}
#endif /*S32_SAF_TESTING_ENVIRONMENT*/

#define RTE_STOP_SEC_CODE
#include "Rte_MemMap.h"

#ifdef __cplusplus
}
#endif

/** @} */
