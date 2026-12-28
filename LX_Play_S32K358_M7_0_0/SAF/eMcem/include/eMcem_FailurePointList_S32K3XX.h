/**
*   @file    eMcem_FailurePointList_S32K3XX.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Extended diagnostics specific failure point list header.
*   @details Contains list of specific failure points within eMcem module.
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
*   Copyright 2019-2022, 2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_FAILUREPOINTLIST_S32K3XX_H
#define EMCEM_FAILUREPOINTLIST_S32K3XX_H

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
#include "Std_Types.h"
#include "eMcem_Cfg.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_FAILUREPOINTLIST_S32K3XX_SW_MAJOR_VERSION             1
#define EMCEM_FAILUREPOINTLIST_S32K3XX_SW_MINOR_VERSION             0
#define EMCEM_FAILUREPOINTLIST_S32K3XX_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_FAILUREPOINTLIST_S32K3XX_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_FAILUREPOINTLIST_S32K3XX_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_FAILUREPOINTLIST_S32K3XX_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_FailurePointList_S32K3XX.h and S32_SPD version are different"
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
* @brief          eMCEM Driver Extended Diagnostics Failure Point Enum.
* @details        List of failure points within driver where the execution can fail.
*/
typedef enum
{
    EMCEM_FP_EMPTY = 0U,
    EMCEM_FP_INIT,
    EMCEM_FP_INJECT_FAULT,
    EMCEM_FP_GET_ERRORS,
    EMCEM_FP_CLEAR_FAULTS,
    EMCEM_FP_ENTER_TEST_FOM,
    EMCEM_FP_EXIT_TEST_FOM,
    EMCEM_FP_ASSERT_SW_FAULT,
    EMCEM_FP_DEASSERT_SW_FAULT,
    EMCEM_FP_PROCESS_NMI_1,
    EMCEM_FP_PROCESS_NMI_2,
    EMCEM_FP_SET_EOUT_SIGNALING,
    EMCEM_FP_SET_EOUT_CONTROL_MODE,
    EMCEM_FP_SETUP_INJECTION_CHANNEL,
    EMCEM_FP_VALIDATE_INIT_PTR,
    EMCEM_FP_VALIDATE_ERROR_PTR,
    EMCEM_FP_VALIDATE_FAULT_ID_1,
    EMCEM_FP_VALIDATE_FAULT_ID_2,
    EMCEM_FP_CHECK_STATE,
    EMCEM_FP_SETUP_XBIC_INJECTION,
    EMCEM_FP_DISABLE_XBIC_INJECTION,
    EMCEM_FP_GET_XBIC_ERROR_STATUS,
    EMCEM_FP_FCCU_INIT_INT,
    EMCEM_FP_INJECT_FAULT_INT,
    EMCEM_FP_CLEAR_FAULTS_1_INT,
    EMCEM_FP_CLEAR_FAULTS_2_INT,
    EMCEM_FP_CHECK_FAULT_ID_INT,
    EMCEM_FP_FCCU_TEST_AND_LOCK,
    EMCEM_FP_FCCU_WAIT_TO_COMPLETE,
    EMCEM_FP_FCCU_EXECUTE_OP_1,
    EMCEM_FP_FCCU_EXECUTE_OP_2,
    EMCEM_FP_FCCU_INIT_1,
    EMCEM_FP_FCCU_INIT_3,
    EMCEM_FP_FCCU_INIT_4,
    EMCEM_FP_FCCU_INIT_5,
    EMCEM_FP_FCCU_INIT_6,
    EMCEM_FP_FCCU_INIT_7,
    EMCEM_FP_FCCU_INIT_8,
    EMCEM_FP_FCCU_INIT_9,
    EMCEM_FP_FCCU_CLEAR_FAULT_1,
    EMCEM_FP_FCCU_CLEAR_FAULT_2,
    EMCEM_FP_FCCU_CLEAR_FAULT_3,
    EMCEM_FP_FCCU_ENTER_TEST_FOM_1,
    EMCEM_FP_FCCU_ENTER_TEST_FOM_2,
    EMCEM_FP_FCCU_EXIT_TEST_FOM_1,
    EMCEM_FP_FCCU_EXIT_TEST_FOM_2,
    EMCEM_FP_FCCU_PROCESS_NMI_1,
    EMCEM_FP_FCCU_PROCESS_NMI_2,
    EMCEM_FP_FCCU_PROCESS_NMI_3,
    EMCEM_FP_FCCU_SET_EOUT_SIGNALING_1,
    EMCEM_FP_FCCU_SET_EOUT_SIGNALING_2,
    EMCEM_FP_FCCU_SET_EOUT_CONTROL_MODE_1,
    EMCEM_FP_FCCU_SET_EOUT_CONTROL_MODE_2,
    EMCEM_FP_EIM_SETUP_INJECTION_CHANNEL,
    EMCEM_FP_GET_MEM_ERR_INFO_INT,
    EMCEM_FP_GET_MEM_ERR_INFO_1,
    EMCEM_FP_GET_MEM_ERR_INFO_2
} eMcem_FailurePointType;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/


/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* EMCEM_FAILUREPOINTLIST_S32K3XX_H */

/** @} */
