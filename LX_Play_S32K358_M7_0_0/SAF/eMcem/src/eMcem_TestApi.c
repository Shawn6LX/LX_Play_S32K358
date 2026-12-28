/**
*   @file    eMcem_TestApi.c
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Test API source.
*   @details This file implements functions for eMcem testing.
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
*   Copyright 2018-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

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
#include "Platform_Types.h"
#include "eMcem_TestApi.h"
#include "eMcem_Fccu.h"
#include "Reg_eSys_Fccu.h"
#include "SafetyBase.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_TESTAPI_SW_MAJOR_VERSION_C           1
#define EMCEM_TESTAPI_SW_MINOR_VERSION_C           0
#define EMCEM_TESTAPI_SW_PATCH_VERSION_C           6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_TESTAPI_SW_MAJOR_VERSION_C != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_TESTAPI_SW_MINOR_VERSION_C != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_TESTAPI_SW_PATCH_VERSION_C != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_TestApi.c and S32_SPD version are different"
#endif

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/
#define EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "eMcem_MemMap.h"

/**
* @brief      eMCEM Test handlers array.
*/
eMcem_FccuHandlerType eMcem_TestHandlers[DCM_FAULT_REGISTER_COUNT * FCCU_REG_SIZE_U8];

#define EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "eMcem_MemMap.h"

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
#define EMCEM_START_SEC_CODE
#include "eMcem_MemMap.h"

static Std_ReturnType eMcem_EnableFccuRegs( uint32 u32RegisterPosition, uint32 u32BitPosition );
static Std_ReturnType eMcem_ReconfigureFccuRegs( uint32 u32RegisterPosition, uint32 u32BitPosition );

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/
/**
* @brief      Enable specific bit (fault) in FCCU interrupt enable and recovery timeout registers
*
* @param[in]  u32RegisterPosition   Register index to configure
* @param[in]  u32BitPosition        Bit position to enable
*
* @return     Std_ReturnType
*                   E_OK      Fault related bits were enabled successfully
*                   E_NOT_OK  Fault related bits were not enabled
*
*/
static Std_ReturnType eMcem_EnableFccuRegs( uint32 u32RegisterPosition, uint32 u32BitPosition )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;
    uint32 u32RegisterValue;

    /* If the configuration is not permanently locked, enter CONFIG state */
    if( EMCEM_HARD_LOCK != eMcem_pConfigPtr->CfgLockType )
    {
        /* If the FCCU is configured to be transiently locked, unlock it */
        if( EMCEM_SOFT_LOCK == eMcem_pConfigPtr->CfgLockType )
        {
            eMcem_Fccu_UnlockTrans();
        }

        /* Enter CONFIG State */
        nReturnValue = eMcem_Fccu_ExecuteOperationAndConfigureCtrlReg( FCCU_ENTER_CONFIG_STATE );

        if( (Std_ReturnType)E_OK == nReturnValue )
        {
            u32RegisterValue = SAFETYBASE_REG_READ32( FCCU_STAT_ADDR32 );
            u32RegisterValue &= FCCU_STATUS_MASK_U32;

            if( FCCU_CONFIG_STATE_U32 == u32RegisterValue )
            {
                /* Get alarm interrupt enable register value and enable specified fault */
                u32RegisterValue = SAFETYBASE_REG_READ32( FCCU_IRQ_ALARM_EN_ADDR32( u32RegisterPosition ) ) | ( (uint32)1UL << u32BitPosition );

                /* Set alarm interrupt enable register value with enabled interrupt for specified fault */
                SAFETYBASE_REG_WRITE32( FCCU_IRQ_ALARM_EN_ADDR32( u32RegisterPosition ), u32RegisterValue );

                /* Get recovery timeout enable register value and enable specified timeout */
                u32RegisterValue = SAFETYBASE_REG_READ32( FCCU_NCF_TOE_ADDR32( u32RegisterPosition ) ) | ( (uint32)1UL << u32BitPosition );

                /* Set recovery timeout enable register value with enabled timeout for specified fault */
                SAFETYBASE_REG_WRITE32( FCCU_NCF_TOE_ADDR32( u32RegisterPosition ), u32RegisterValue );

                /* Enter NORMAL State */
                nReturnValue = eMcem_Fccu_ExecuteOperationAndConfigureCtrlReg( FCCU_ENTER_NORMAL_STATE );
            }
        }

        /* If the FCCU is configured to be transiently locked, lock it */
        if( EMCEM_SOFT_LOCK == eMcem_pConfigPtr->CfgLockType )
        {
            eMcem_Fccu_TransientlyLockConfiguration();
        }
    }

    return nReturnValue;
}

/**
* @brief      Reconfigure specific bit (fault) in FCCU interrupt enable and recovery timeout registers
*
* @param[in]  u32RegisterPosition   Register index to configure
* @param[in]  u32BitPosition        Bit position to reconfigure
*
* @return     Std_ReturnType
*                   E_OK      Fault related bits were reconfigured successfully
*                   E_NOT_OK  Fault related bits were not reconfigured
*
*/
static Std_ReturnType eMcem_ReconfigureFccuRegs( uint32 u32RegisterPosition, uint32 u32BitPosition )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;
    uint32 u32RegisterValue;

    /* If the configuration is not permanently locked, enter CONFIG state */
    if( EMCEM_HARD_LOCK != eMcem_pConfigPtr->CfgLockType )
    {
        /* If the FCCU is configured to be transiently locked, unlock it */
        if( EMCEM_SOFT_LOCK == eMcem_pConfigPtr->CfgLockType )
        {
            eMcem_Fccu_UnlockTrans();
        }

        /* Enter CONFIG State */
        nReturnValue = eMcem_Fccu_ExecuteOperationAndConfigureCtrlReg( FCCU_ENTER_CONFIG_STATE );

        if( (Std_ReturnType)E_OK == nReturnValue )
        {
            u32RegisterValue = SAFETYBASE_REG_READ32( FCCU_STAT_ADDR32 );
            u32RegisterValue &= FCCU_STATUS_MASK_U32;

            if( FCCU_CONFIG_STATE_U32 == u32RegisterValue )
            {
                /* Get alarm interrupt enable register value */
                u32RegisterValue = SAFETYBASE_REG_READ32( FCCU_IRQ_ALARM_EN_ADDR32( u32RegisterPosition ) );

                /* Clear specific fault bit */
                u32RegisterValue &= ~( (uint32)1UL << u32BitPosition );

                /* Set specific fault bit from configuration */
                u32RegisterValue |= eMcem_pConfigPtr->FccuConfig->Fault_Alarm_EN[u32RegisterPosition] & ( (uint32)1UL << u32BitPosition );

                /* Set alarm interrupt enable register value */
                SAFETYBASE_REG_WRITE32( FCCU_IRQ_ALARM_EN_ADDR32( u32RegisterPosition ), u32RegisterValue );

                /* Get recovery timeout enable register value */
                u32RegisterValue = SAFETYBASE_REG_READ32( FCCU_NCF_TOE_ADDR32( u32RegisterPosition ) );

                /* Clear specific fault bit */
                u32RegisterValue &= ~( (uint32)1UL << u32BitPosition );

                /* Set specific fault bit from configuration */
                u32RegisterValue |= eMcem_pConfigPtr->FccuConfig->Fault_Ncf_TOE[u32RegisterPosition] & ( (uint32)1UL << u32BitPosition );

                /* Set recovery timeout enable register value with enabled timeout for specified fault */
                SAFETYBASE_REG_WRITE32( FCCU_NCF_TOE_ADDR32( u32RegisterPosition ), u32RegisterValue );

                /* Enter NORMAL State */
                nReturnValue = eMcem_Fccu_ExecuteOperationAndConfigureCtrlReg( FCCU_ENTER_NORMAL_STATE );
            }
        }

        /* If the FCCU is configured to be transiently locked, lock it */
        if( EMCEM_SOFT_LOCK == eMcem_pConfigPtr->CfgLockType )
        {
            eMcem_Fccu_TransientlyLockConfiguration();
        }
    }

    return nReturnValue;
}


/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
/**
* @brief      Get fault configuration
* @details    Get configuration of specific fault
*
* @param[in]  nFaultId        ID of fault to disable
* @param[out] faultConfig     Fault specific configuration
*
* @return     void
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_GetFaultConfig
*
* @violates @ref eMcem_TestApi_c_REF_0807
*
*/
void eMcem_GetFaultConfig( eMcem_FaultType nFaultId, eMcem_FaultConfigType *faultConfig )
{
    uint32 u32FCCURegisterPosition = 0UL;
    uint32 u32FCCUBitPosition      = (uint32)au8NCFIdList[nFaultId];
    uint32 u32DCMRegisterPosition  = (uint32)nFaultId >> FCCU_REG_SHIFT_U8;
    uint32 u32DCMBitPosition       = (uint32)nFaultId &  FCCU_REG_MASK_U8;

        /* Get DCM Fault configuration bits from FCCU config and set them into faultConfig structure */
        /* Check if NCF is enabled */
        if( (uint32)0UL < ( eMcem_pConfigPtr->FccuConfig->Fault_Ncf_E[u32FCCURegisterPosition] & ( (uint32)1UL << u32FCCUBitPosition ) ) )
        {
            /* Get DCM Enable bit */
            faultConfig->Fault_Ncf_E = eMcem_pConfigPtr->DcmConfig->Fault_Dcm_E[u32DCMRegisterPosition] & ( (uint32)1UL << u32DCMBitPosition );
        }
        else
        {
            faultConfig->Fault_Ncf_E = 0UL;
        }
}

/**
* @brief      Install test handler
* @details    Install high-priority Alarm Interrupt Handler. This will be used instead of the user alarm handler
*
* @param[in]  nFaultId        ID of handler to install
* @param[in]  handler         High-priority Alarm Interrupt Handler function to install
*
* @return     Std_ReturnType
*                   E_OK      Fault handler was installed successfully
*                   E_NOT_OK  Fault handler has not been installed
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_InstallTestHandler
*
* @violates @ref eMcem_TestApi_c_REF_0807
*
*/
Std_ReturnType eMcem_InstallTestHandler( eMcem_FaultType nFaultId, eMcem_FccuHandlerType handler )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;
    uint32 u32FCCURegisterPosition = 0UL;
    uint32 u32FCCUBitPosition      = (uint32)au8NCFIdList[nFaultId];
    uint32 u32DCMRegisterPosition  = (uint32)nFaultId >> FCCU_REG_SHIFT_U8;
    uint32 u32DCMBitPosition       = (uint32)nFaultId &  FCCU_REG_MASK_U8;

        /* Check if NCF and DCM fault channels are enabled */
        if( ( (uint32)0UL < ( eMcem_pConfigPtr->FccuConfig->Fault_Ncf_E[u32FCCURegisterPosition] & ( (uint32)1UL << u32FCCUBitPosition ) ) ) &&
            ( (uint32)0UL < ( eMcem_pConfigPtr->DcmConfig->Fault_Dcm_E[u32DCMRegisterPosition]   & ( (uint32)1UL << u32DCMBitPosition  ) ) ) )
        {
            /* Check if fault alarm interrupt and recovery timeout bits are enabled */
            if( ( ( eMcem_pConfigPtr->FccuConfig->Fault_Alarm_EN[u32FCCURegisterPosition] & ( (uint32)1UL << u32FCCUBitPosition ) ) == ( (uint32)1UL << u32FCCUBitPosition ) ) &&
                ( ( eMcem_pConfigPtr->FccuConfig->Fault_Ncf_TOE[u32FCCURegisterPosition]  & ( (uint32)1UL << u32FCCUBitPosition ) ) == ( (uint32)1UL << u32FCCUBitPosition ) ) )
            {
                /* Install handler */
                eMcem_TestHandlers[nFaultId] = handler;

                nReturnValue = (Std_ReturnType)E_OK;
            }
            /* Alarm interrupt or recovery timeout is not enabled, try to enable them */
            else
            {
                /* Enable specific bit (fault) in FCCU interrupt enable and recovery timeout registers */
                nReturnValue = eMcem_EnableFccuRegs( u32FCCURegisterPosition, u32FCCUBitPosition );

                if( (Std_ReturnType)E_OK == nReturnValue )
                {
                    /* Install handler */
                    eMcem_TestHandlers[nFaultId] = handler;
                }
            }
        }

    return nReturnValue;
}

/**
* @brief      Uninstall test handler
* @details    Remove high-priority Alarm Interrupt Handler
*
* @param[in]  nFaultId        ID of handler to remove
*
* @return     Std_ReturnType
*                   E_OK      Fault handler was restored successfully
*                   E_NOT_OK  Fault handler has not been restored
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_UninstallTestHandler
*
* @violates @ref eMcem_TestApi_c_REF_0807
*
*/
Std_ReturnType eMcem_UninstallTestHandler( eMcem_FaultType nFaultId )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;
    uint32 u32FCCURegisterPosition = 0UL;
    uint32 u32FCCUBitPosition      = (uint32)au8NCFIdList[nFaultId];
    uint32 u32DCMRegisterPosition  = (uint32)nFaultId >> FCCU_REG_SHIFT_U8;
    uint32 u32DCMBitPosition       = (uint32)nFaultId &  FCCU_REG_MASK_U8;
    uint32 u32RegisterValue;
    uint32 u32Register2Value;

        /* Check if NCF and DCM fault channels are enabled */
        if( ( (uint32)0UL < ( eMcem_pConfigPtr->FccuConfig->Fault_Ncf_E[u32FCCURegisterPosition] & ( (uint32)1UL << u32FCCUBitPosition ) ) ) &&
            ( (uint32)0UL < ( eMcem_pConfigPtr->DcmConfig->Fault_Dcm_E[u32DCMRegisterPosition]   & ( (uint32)1UL << u32DCMBitPosition  ) ) ) )
        {
            /* Get alarm interrupt enable register specific bit value */
            u32RegisterValue = SAFETYBASE_REG_READ32( FCCU_IRQ_ALARM_EN_ADDR32( u32FCCURegisterPosition ) ) & ( (uint32)1UL << u32FCCUBitPosition );

            /* Get recovery timeout enable register specific bit value */
            u32Register2Value = SAFETYBASE_REG_READ32( FCCU_NCF_TOE_ADDR32( u32FCCURegisterPosition ) ) & ( (uint32)1UL << u32FCCUBitPosition );

            /* Check if alarm interrupt enable register and/or recovery timeout register needs to be reconfigured */
            if( ( u32RegisterValue  == ( eMcem_pConfigPtr->FccuConfig->Fault_Alarm_EN[u32FCCURegisterPosition] & ( (uint32)1UL << u32FCCUBitPosition ) ) ) &&
                ( u32Register2Value == ( eMcem_pConfigPtr->FccuConfig->Fault_Ncf_TOE[u32FCCURegisterPosition]  & ( (uint32)1UL << u32FCCUBitPosition ) ) ) )
            {   /* No need to reconfigure alarm interrupt register, just uninstall the handler */

                /* Uninstall handler */
                eMcem_TestHandlers[nFaultId] = NULL_PTR;

                nReturnValue = (Std_ReturnType)E_OK;
            }
            else
            {
                /* Re-configure specific bit (fault) in FCCU interrupt enable and recovery timeout registers */
                nReturnValue = eMcem_ReconfigureFccuRegs( u32FCCURegisterPosition, u32FCCUBitPosition );

                if( (Std_ReturnType)E_OK == nReturnValue )
                {
                    /* Uninstall handler */
                    eMcem_TestHandlers[nFaultId] = NULL_PTR;
                }
            }
        }

    return nReturnValue;
}


#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */
