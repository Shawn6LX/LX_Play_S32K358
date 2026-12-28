/**
*   @file    eMcem_Fccu.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - FCCU IP header.
*   @details Contains declarations of FCCU IP functions for eMcem module.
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
*   Copyright 2016-2022, 2024-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by
*   NXP and may only be used strictly in accordance with the applicable license terms.
*   By expressly accepting such terms or by downloading, installing, activating and/or
*   otherwise using the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/
#ifndef EMCEM_FCCU_H
#define EMCEM_FCCU_H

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
#include "eMcem_Fccu_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_FCCU_SW_MAJOR_VERSION             1
#define EMCEM_FCCU_SW_MINOR_VERSION             0
#define EMCEM_FCCU_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_FCCU_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_FCCU_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_FCCU_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_Fccu.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/* 1 bit in 32-bit wide register */
#define FCCU_SHIFT_BIT_U32              (0x00000001UL)

/* Value of register with no pending errors */
#define FCCU_NO_ERRORS_U32              (0x00000000UL)

/* Maximal loop repetition while waiting for FCCU operation to finish */
#define FCCU_MAX_LOOP_COUNT_U8          (20U)

/* Maximum fault status clear attempts */
#define FCCU_MAX_FAULT_CLEAR_COUNT_U8   (2U)


/* 1 bit in 32-bit wide register */
#define FCCU_CFG_TO_IRQ_U32             (0x00000001UL)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/


/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/


/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
#define EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
#include "eMcem_MemMap.h"

extern volatile boolean Fccu_bCfgTimeoutExpired;

#define EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "eMcem_MemMap.h"

#define EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
#include "eMcem_MemMap.h"

extern const eMcem_Fccu_ConfigType *eMcem_Fccu_pCurrentConfigPtr;

#define EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
#include "eMcem_MemMap.h"

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define EMCEM_START_SEC_CODE
#include "eMcem_MemMap.h"

Std_ReturnType eMcem_Fccu_Init( const eMcem_Fccu_ConfigType *pConfigPtr );

void eMcem_Fccu_GetErrors( uint32 pFaultContainer[], uint32 *pFaultAccumulator );

Std_ReturnType eMcem_Fccu_ClearFault( eMcem_FaultType nFaultId );

void eMcem_Fccu_InjectFault( eMcem_FaultType nFaultId );

Std_ReturnType eMcem_Fccu_ExecuteOperationAndConfigureCtrlReg( eMcem_Fccu_OpType nOpType );

Std_ReturnType eMcem_Fccu_EnterTestFOM( eMcem_TestModeType testModeId );

Std_ReturnType eMcem_Fccu_ExitTestFOM( void );

uint8 eMcem_Fccu_ReadErrorOutput( eMcem_ErrorOutputType errorOutput );

void eMcem_Fccu_WriteErrorOutput( eMcem_ErrorOutputType errorOutput, uint8 u8Value );

Std_ReturnType eMcem_Fccu_ProcessNMI( void );

Std_ReturnType eMcem_Fccu_SetEOUTSignaling( eMcem_EOUTStateType state );

Std_ReturnType eMcem_Fccu_SetEOUTControlMode( eMcem_EOUTModeType mode );

void eMcem_Fccu_TransientlyLockConfiguration( void );

void eMcem_Fccu_PermanentlyLockConfiguration( void );

void eMcem_Fccu_UnlockTrans( void );

#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* EMCEM_FCCU_H */

/** @} */
