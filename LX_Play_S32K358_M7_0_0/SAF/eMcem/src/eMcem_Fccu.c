/**
*   @file    eMcem_Fccu.c
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - FCCU IP source.
*   @details This file implements FCCU IP functions for eMcem module.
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
*   Copyright 2016-2025 NXP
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
#include "eMcem_Types_Ext.h"
#include "SafetyBase.h"
#include "eMcem_Fccu.h"
#include "eMcem_Cfg.h"
#include "Reg_eSys_Fccu.h"
#include "Mcal.h"
#include "OsIf.h"
#include "eMcem_Dcm.h"
#include "Reg_eSys_Dcm.h"
#include "eMcem_ExtDiagApi.h"
#if( STD_ON == EMCEM_SW_RECO_ENABLED )
#include "sReco.h"
#endif

#include "SchM_eMcem.h"


/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_FCCU_SW_MAJOR_VERSION_C               1
#define EMCEM_FCCU_SW_MINOR_VERSION_C               0
#define EMCEM_FCCU_SW_PATCH_VERSION_C               6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_FCCU_SW_MAJOR_VERSION_C != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_FCCU_SW_MINOR_VERSION_C != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_FCCU_SW_PATCH_VERSION_C != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_Fccu.c and S32_SPD version are different"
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
#define EMCEM_START_SEC_CONST_32
#include "eMcem_MemMap.h"

static const uint32 u32FccuNcfSnRegMask[FCCU_FAULT_REGISTER_COUNT] = { FCCU_FAULT_REGISTERS_MASKS };

#define EMCEM_STOP_SEC_CONST_32
#include "eMcem_MemMap.h"

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/
#define EMCEM_FCCU_IPSR_CONTEXT_NMI (0x00000002UL)
#define EMCEM_FCCU_IPSR_MASK        (0x000001FFUL)

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/
#define EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
#include "eMcem_MemMap.h"

/**
* @brief      FCCU Configuration Timeout expired
* @details    Specify if the timeout expired during configuration. A specific value that hardlocks the FCCU IP.
*
*/
volatile boolean Fccu_bCfgTimeoutExpired;

#define EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "eMcem_MemMap.h"

#define EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
#include "eMcem_MemMap.h"

const eMcem_Fccu_ConfigType *eMcem_Fccu_pCurrentConfigPtr;

#define EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
#include "eMcem_MemMap.h"

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
#define EMCEM_START_SEC_CODE
#include "eMcem_MemMap.h"

static Std_ReturnType eMcem_Fccu_TestAndLockFCCUAccess( void );
static void eMcem_Fccu_UnlockFCCUAccess( void );
static Std_ReturnType eMcem_Fccu_WaitToComplete( boolean bLogExtDiag );
static eMcem_Fccu_FaultStatusType eMcem_Fccu_ReadFaultStatus( eMcem_FaultType nFaultId );
static Std_ReturnType eMcem_Fccu_CheckFaultStatus( eMcem_FaultType nFaultId, uint8 u8LoopCounter );
static Std_ReturnType eMcem_Fccu_ConfigureFccu( void );
static Std_ReturnType eMcem_Fccu_CheckCfgTO( void );
static uint8 eMcem_Fccu_CheckNcfStatusNMI( uint8 u8Bank );
static uint8 eMcem_Fccu_CheckDcmStatusNMI( uint8 u8NcfFaultId );
static void eMcem_Fccu_CallNMINotificationFunction( uint8 u8FaultId );
#if (SAFETY_BASE_ARMV7_MARCH == SAFETY_BASE_PLATFORM_ARM)
static uint32 eMcem_Fccu_ReadIPSR( void );
#endif /* (SAFETY_BASE_ARMV7_MARCH == SAFETY_BASE_PLATFORM_ARM) */
static void eMcem_Fccu_WaitMinEOUTTimeInterval( void );
/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/
#if (SAFETY_BASE_ARMV7_MARCH == SAFETY_BASE_PLATFORM_ARM)
/**
* @brief   This function returns the IPSR register value (32 bits).
* @details This function returns the IPSR register value (32 bits).
*
* @param[in]     void                No input parameters
* @return        uint32 ipsr_regval  This function returns the IPSR register value (32 bits).
*
*/
static uint32 eMcem_Fccu_ReadIPSR( void )
{
    uint32 ipsr_regval = 0UL;
    /*LDRA_NOANALYSIS*/
    SBASE_ASM_KEYWORD
    (
        " mrs %0, ipsr " : "=r" ( ipsr_regval )
    );
    /*LDRA_ANALYSIS*/
    return (uint32)ipsr_regval;
}
#endif /* (SAFETY_BASE_ARMV7_MARCH == SAFETY_BASE_PLATFORM_ARM) */

/**
* @brief      Test FCCU activity status and acquire exclusive access if idle
* @details    Function tests ongoing FCCU operation and acquires exclusive access if no operation is ongoing
*
* @return     Std_ReturnType
* @retval           E_OK      Acquires exclusive access to the FCCU if no operation is ongoing
* @retval           E_NOT_OK  Fails and exits the critical section
*
*/
static Std_ReturnType eMcem_Fccu_TestAndLockFCCUAccess( void )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_OK;
    uint32 u32RegValue;

#if (SAFETY_BASE_ARMV7_MARCH == SAFETY_BASE_PLATFORM_ARM)
    /* Check, if execution context is not NMI */
    if( EMCEM_FCCU_IPSR_CONTEXT_NMI != ( eMcem_Fccu_ReadIPSR() & EMCEM_FCCU_IPSR_MASK ) )
    {
        SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_33();
    }
#else
    SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_33();
#endif /* (SAFETY_BASE_ARMV7_MARCH == SAFETY_BASE_PLATFORM_ARM) */

    u32RegValue =  SAFETYBASE_REG_READ32( FCCU_CTRL_ADDR32 );
    u32RegValue &= FCCU_OPS_MASK_U32;

    /* Fault injection testing point */
    SBASE_FAULT_INJECTION_POINT( EMCEM_FIP_FCCU_TESTANDLOCKFCCUACCESS_0 );

    if( FCCU_OPS_IN_PROGRESS_U32 == u32RegValue )
    {
#if (SAFETY_BASE_ARMV7_MARCH == SAFETY_BASE_PLATFORM_ARM)
        /* Check, if execution context is not NMI */
        if( EMCEM_FCCU_IPSR_CONTEXT_NMI != ( eMcem_Fccu_ReadIPSR() & EMCEM_FCCU_IPSR_MASK ) )
        {
            SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_33();
        }
#else
        SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_33();
#endif /* (SAFETY_BASE_ARMV7_MARCH == SAFETY_BASE_PLATFORM_ARM) */

        nReturnValue = (Std_ReturnType)E_NOT_OK;
        /* Log extended diagnostic data */
        EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_TEST_AND_LOCK, 0U );
        EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, u32RegValue );
    }

    return nReturnValue;
}

/**
* @brief      Free the exclusive access to the FCCU
* @details    Function releases the exclusive access to the FCCU
*
* @return     void
*
*/
static void eMcem_Fccu_UnlockFCCUAccess( void )
{
#if (SAFETY_BASE_ARMV7_MARCH == SAFETY_BASE_PLATFORM_ARM)
    /* Check, if execution context is not NMI */
    if( EMCEM_FCCU_IPSR_CONTEXT_NMI != ( eMcem_Fccu_ReadIPSR() & EMCEM_FCCU_IPSR_MASK ) )
    {
        SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_33();
    }
#else
    SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_33();
#endif /* (SAFETY_BASE_ARMV7_MARCH == SAFETY_BASE_PLATFORM_ARM) */
}

/**
* @brief      Wait for a completion of the FCCU internal operation
* @details    Function waits for the internal FCCU operation completion or until a
*             guarding counter is exhausted.
*
* @param[in]  bLogExtDiag     Enable/disable extended diagnostics logging
*
* @return     Std_ReturnType
* @retval           E_OK      Operation finished properly
* @retval           E_NOT_OK  Otherwise
*
*/
static Std_ReturnType eMcem_Fccu_WaitToComplete( boolean bLogExtDiag )
{
    uint32 u32RegValue;
    uint8 u8LoopCounter           = 0U;
    Std_ReturnType nReturnValue   = (Std_ReturnType)E_NOT_OK;

    do
    {
        u32RegValue =  SAFETYBASE_REG_READ32( FCCU_CTRL_ADDR32 );
        u32RegValue &= FCCU_OPS_MASK_U32;
        u8LoopCounter++;

        /* Fault injection testing point */
        SBASE_FAULT_INJECTION_POINT( EMCEM_FIP_FCCU_WAITOCOMPLETE_0 );
    } while( ( FCCU_OPS_IN_PROGRESS_U32 == u32RegValue ) && ( FCCU_MAX_LOOP_COUNT_U8 > u8LoopCounter ) );

    if( FCCU_OPS_SUCCESSFUL_U32 == u32RegValue )
    {
        nReturnValue = (Std_ReturnType)E_OK;
    }

    if( (boolean)TRUE == bLogExtDiag )
    {
        /* Log extended diagnostic data */
        EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_WAIT_TO_COMPLETE, u8LoopCounter );
        EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, u32RegValue );
    }

    /* To prevent Misra violation and unused variable compiler warning */
    (void)bLogExtDiag;

    /* Fault injection testing point */
    SBASE_FAULT_INJECTION_POINT( EMCEM_FIP_FCCU_WAITOCOMPLETE_1 );

    return nReturnValue;
}

/**
* @brief      Read fault status function
* @details    Function check the status for a certain fault.
*
* @param[in]  nFaultId     Id of the fault
*
* @return     eMcem_Fccu_FaultStatusType
* @retval           FCCU_FAULT_ASSERTED      The fault is asserted
* @retval           FCCU_FAULT_NOT_ASSERTED  The fault is not asserted
*
*/
static eMcem_Fccu_FaultStatusType eMcem_Fccu_ReadFaultStatus( eMcem_FaultType nFaultId )
{
    eMcem_Fccu_FaultStatusType nReturnValue = FCCU_FAULT_NOT_AVAILABLE;
    uint8 u8RegisterPosition          = (uint8)( nFaultId >> FCCU_REG_SHIFT_U8 );
    uint8 u8BitPosition               = (uint8)( nFaultId &  FCCU_REG_MASK_U8 );
    uint32 u32RegisterValue           = FCCU_NO_ERRORS_U32;

    u32RegisterValue = SAFETYBASE_REG_READ32( FCCU_NCF_S_ADDR32( u8RegisterPosition ) );

    if( FCCU_NO_ERRORS_U32 < ( ( FCCU_SHIFT_BIT_U32 << u8BitPosition ) & u32RegisterValue ) )
    {
        nReturnValue = FCCU_FAULT_ASSERTED;
    }
    else
    {
        nReturnValue = FCCU_FAULT_NOT_ASSERTED;
    }

    return nReturnValue;
}

/**
* @brief      Check fault status
* @details    Function checks if fault status flag was cleared properly.
*
* @param[in]  nFaultId        ID of fault to check
* @param[in]  u8LoopCounter   Number of clearing attempts done so far
*
* @return     Std_ReturnType
* @retval           E_OK      Fault was properly cleared
* @retval           E_NOT_OK  Fault was not cleared
*
*/
static Std_ReturnType eMcem_Fccu_CheckFaultStatus( eMcem_FaultType nFaultId, uint8 u8LoopCounter )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_OK;

    /* Check if fault is still present */
    if( FCCU_FAULT_ASSERTED == eMcem_Fccu_ReadFaultStatus( nFaultId ) )
    {
        nReturnValue = (Std_ReturnType)E_NOT_OK;

        /* Check if this was the last attempt to clear fault status flag */
        if( u8LoopCounter == FCCU_MAX_FAULT_CLEAR_COUNT_U8 )
        {
            /* Log extended diagnostic data */
            EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_CLEAR_FAULT_3, u8LoopCounter );
            EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, (uint32)nFaultId );
        }
    }

    /* To prevent Misra violation and unused variable compiler warning */
    (void)u8LoopCounter;

    return nReturnValue;
}

/**
* @brief      Configure FCCU
* @details    Function configures FCCU registers using user generated config file.
*
* @return     Std_ReturnType
* @retval           E_OK      Configuration of FCCU was successful
* @retval           E_NOT_OK  Configuration of FCCU was not successful
*
*/
static Std_ReturnType eMcem_Fccu_ConfigureFccu( void )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_OK;
    uint32 u32RegisterValue;
    uint8 u8Bank;

    eMcem_Fccu_UnlockTrans();
    /* Write configuration timeout - Time protection on Init */
    SAFETYBASE_REG_WRITE32( FCCU_CFG_TO_ADDR32, eMcem_Fccu_pCurrentConfigPtr->Fault_Cfg_TO );

    /* Fault injection testing point */
    SBASE_FAULT_INJECTION_POINT( EMCEM_FIP_FCCU_CONFIGUREFCCU_0 );

    /* Enter CONFIG State */
    nReturnValue = eMcem_Fccu_ExecuteOperationAndConfigureCtrlReg( FCCU_ENTER_CONFIG_STATE );

    /* Fault injection testing point */
    SBASE_FAULT_INJECTION_POINT( EMCEM_FIP_FCCU_CONFIGUREFCCU_1 );

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_INIT_3, 0U );

    if( (Std_ReturnType)E_OK == nReturnValue )
    {
        u32RegisterValue = SAFETYBASE_REG_READ32( FCCU_STAT_ADDR32 );
        u32RegisterValue &= FCCU_STATUS_MASK_U32;
        if( FCCU_CONFIG_STATE_U32 == u32RegisterValue )
        {
            /* Write configuration register - state after reset and output pin config */
            SAFETYBASE_REG_WRITE32( FCCU_CFG_ADDR32, eMcem_Fccu_pCurrentConfigPtr->Fault_Config );

            /* Write the value of configuration timer */
            SAFETYBASE_REG_WRITE32( FCCU_NCF_TO_ADDR32, eMcem_Fccu_pCurrentConfigPtr->Fault_Ncf_TO );

            /* Enable Configuration Timeout Interrupt */
            SAFETYBASE_REG_WRITE32( FCCU_IRQ_EN_ADDR32, eMcem_Fccu_pCurrentConfigPtr->Fault_Irq_EN );

            /* Set Delta_T timer value for output pin signaling */
            SAFETYBASE_REG_WRITE32( FCCU_DELTA_T_ADDR32, eMcem_Fccu_pCurrentConfigPtr->Fault_DeltaT & FCCU_DELTA_T_RESERVED_MASK_U32 );

            for( u8Bank = 0U; u8Bank < FCCU_FAULT_REGISTER_COUNT; u8Bank++ )
            {
                /* Enable faults */
                SAFETYBASE_REG_WRITE32( FCCU_NCF_E_ADDR32( u8Bank ), eMcem_Fccu_pCurrentConfigPtr->Fault_Ncf_E[u8Bank] );

                /* Set recovery type for each fault */
                SAFETYBASE_REG_WRITE32( FCCU_NCF_CFG_ADDR32( u8Bank ), eMcem_Fccu_pCurrentConfigPtr->Fault_Ncf_Cfg[u8Bank] );

                /* Enable recovery timeout for each fault */
                SAFETYBASE_REG_WRITE32( FCCU_NCF_TOE_ADDR32( u8Bank ), eMcem_Fccu_pCurrentConfigPtr->Fault_Ncf_TOE[u8Bank] );

                /* Enable Alarm Interrupt for each fault */
                SAFETYBASE_REG_WRITE32( FCCU_IRQ_ALARM_EN_ADDR32( u8Bank ), eMcem_Fccu_pCurrentConfigPtr->Fault_Alarm_EN[u8Bank] );

                /* Enable NMI Interrupt for each fault */
                SAFETYBASE_REG_WRITE32( FCCU_NMI_EN_ADDR32( u8Bank ), eMcem_Fccu_pCurrentConfigPtr->Fault_Nmi_EN[u8Bank] );

                /* Enable Output signaling for each fault */
                SAFETYBASE_REG_WRITE32( FCCU_EOUT_SIG_EN_ADDR32( u8Bank ), eMcem_Fccu_pCurrentConfigPtr->Fault_EoutSig_EN[u8Bank] );
            }

            for( u8Bank = 0U; u8Bank < FCCU_FAULT_STATE_REGISTER_COUNT; u8Bank++ )
            {
                /* Set reaction type for each fault */
                SAFETYBASE_REG_WRITE32( FCCU_NCFS_CFG_ADDR32( u8Bank ), eMcem_Fccu_pCurrentConfigPtr->Fault_Ncfs_Cfg[u8Bank] );
            }

            /* Enter NORMAL State */
            nReturnValue = eMcem_Fccu_ExecuteOperationAndConfigureCtrlReg( FCCU_ENTER_NORMAL_STATE );
            /* Log extended diagnostic data */
            EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_INIT_5, 0U );
        }
        else
        {
            nReturnValue = (Std_ReturnType)E_NOT_OK;
            /* Log extended diagnostic data */
            EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_INIT_4, 0U );
            EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, u32RegisterValue );
        }
    }

    return nReturnValue;
}

/**
* @brief      Check configuration timeout
* @details    Function checks if configuration timeout has not occurred during initialization of FCCU.
*
* @return     Std_ReturnType
* @retval           E_OK      Configuration timeout has not occurred
* @retval           E_NOT_OK  Configuration timeout has occurred
*
*/
static Std_ReturnType eMcem_Fccu_CheckCfgTO( void )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_OK;
    uint32 u32RegisterValue;
    uint32 u32ReadBack;

    u32RegisterValue = SAFETYBASE_REG_READ32( FCCU_STAT_ADDR32 );
    u32RegisterValue &= FCCU_STATUS_MASK_U32;
    if( FCCU_CFG_TO_IRQ_U32 == ( eMcem_Fccu_pCurrentConfigPtr->Fault_Irq_EN & FCCU_CFG_TO_IRQ_U32 ) )
    { /* Config timeout is enabled */

        /* Fault injection testing point */
        SBASE_FAULT_INJECTION_POINT( EMCEM_FIP_FCCU_CHECKCFGTO_0 );

        if( ( (boolean)FALSE == Fccu_bCfgTimeoutExpired ) && ( FCCU_NORMAL_STATE_U32 == u32RegisterValue ) )
        {
            nReturnValue = (Std_ReturnType)E_OK;
        }
        else
        {
            nReturnValue = (Std_ReturnType)E_NOT_OK;
            if( FCCU_NORMAL_STATE_U32 == u32RegisterValue )
            { /* Config state timeout expired */
                /* Log extended diagnostic data */
                EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_INIT_6, 0U );
                EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, (uint32)Fccu_bCfgTimeoutExpired );
            }
            else
            { /* FCCU not in NORMAL state */
                /* Log extended diagnostic data */
                EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_INIT_7, 0U );
                EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, u32RegisterValue );
            }

            /* FCCU not configured */
            Fccu_bCfgTimeoutExpired = (boolean)FALSE;
        }
    }
    else
    { /* Config timeout is disabled */
        u32ReadBack = (uint32)( SAFETYBASE_REG_READ32( FCCU_IRQ_STAT_ADDR32 ) & FCCU_CFG_TO_IRQ_U32 );
        if( ( FCCU_CFG_TO_IRQ_U32 != u32ReadBack ) && ( FCCU_NORMAL_STATE_U32 == u32RegisterValue ) )
        {
            nReturnValue = (Std_ReturnType)E_OK;
        }
        else
        {
            nReturnValue = (Std_ReturnType)E_NOT_OK;
            /* Log extended diagnostic data */
            if( FCCU_NORMAL_STATE_U32 == u32RegisterValue )
            { /* Config state timeout error */
                EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_INIT_8, 0U );
                EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, u32ReadBack );
            }
            else
            { /* FCCU not in NORMAL state */
                EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_INIT_9, 0U );
                EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, u32RegisterValue );
            }
        }
    }

    return nReturnValue;
}

/**
* @brief      Check NCF_S register bits and call NMI handler
* @details    Function goes through NCF_S register bits and checks which fault is active. Then calls NMI notification function for that fault.
*
* @param[in]  u8Bank     NCF_S register ID
*
* @return     uint8      ID of NCF fault which is active (status flag is set)
*
*/
static uint8 eMcem_Fccu_CheckNcfStatusNMI( uint8 u8Bank )
{
    uint8 u8FaultId = 0xFFU;
    uint8 u8BitPosition;
    uint32 u32FaultRegStatus;
    uint32 u32BitPositionMask;

    /* Read FCCU Fault Status register (Mask-Out register reserved bits) */
    u32FaultRegStatus = SAFETYBASE_REG_READ32( FCCU_NCF_S_ADDR32( u8Bank ) ) & u32FccuNcfSnRegMask[u8Bank];

    /* Check if the register contains a fault */
    if( FCCU_FAULT_NONE_U8 < u32FaultRegStatus )
    { /* At least one fault is pending */

        /* Go through fault status register bits */
        for( u8BitPosition = 0U; ( u8BitPosition < FCCU_NCF_COUNT ); u8BitPosition++ )
        {
            /* Get IE bit position mask */
            u32BitPositionMask = (uint32)FCCU_SHIFT_BIT_U32 << u8BitPosition;

            /* Check if specific Fault Status flag is set and if NMI is enabled for the fault */
            if( ( FCCU_FAULT_NONE_U8 < ( u32FaultRegStatus & u32BitPositionMask ) ) &&
                ( FCCU_FAULT_NONE_U8 < ( eMcem_Fccu_pCurrentConfigPtr->Fault_Nmi_EN[u8Bank] & u32BitPositionMask ) ) )
            { /* Unrecovered fault at specific bit position detected */
                /* Go through DCMROD registers. Check which fault is active and call NMI routine for that fault */
                u8FaultId = eMcem_Fccu_CheckDcmStatusNMI( u8BitPosition );
#if( STD_ON == EMCEM_SW_RECO_ENABLED )
                sReco_RunRecovery();
#endif

                /* Break out of the loop if fault was found */
                break;
            }
        }
    }
    return u8FaultId;
}
/**
* @brief      Check DCMROD registers bits and call NMI handler
* @details    Function goes through DCMROD registers bits and checks which fault is active. Then calls NMI notification function for that fault.
*
* @param[in]  u8NcfFaultId   NCF fault ID to calculate mask for DCM register
*
* @return     uint8      ID of DCM fault which is active (status flag is set)
*
*/
static uint8 eMcem_Fccu_CheckDcmStatusNMI( uint8 u8NcfFaultId )
{
    uint8 u8FaultId = 0xFFU;
    uint32 u32RegisterValue;
    uint8 u8DCMBitPosition;
    uint8 u8DCMRegIndex;

    for( u8DCMRegIndex = 0U; u8DCMRegIndex < DCM_FAULT_REGISTER_COUNT; u8DCMRegIndex++ )
    {
        /* Read DCMROD status register AND mask out all disabled bits,
            OR it with inject fault helper value,
            AND mask out not-applicable bits */
        u32RegisterValue  = (uint32)( SAFETYBASE_REG_READ32( DCM_DCMROD_ADDR32( u8DCMRegIndex ) ) & eMcem_pConfigPtr->DcmConfig->Fault_Dcm_E[u8DCMRegIndex] );
        u32RegisterValue |= au32InjectedFaults[u8DCMRegIndex];
        u32RegisterValue &= au32NCFDCMMask[( u8NcfFaultId * DCM_FAULT_REGISTER_COUNT ) + u8DCMRegIndex];

        /* Check if any DCM flag related to current NCF is set */
        if( (uint32)0UL < u32RegisterValue )
        {
            /* Go through DCMROD register bits */
            for( u8DCMBitPosition = 0U; u8DCMBitPosition < FCCU_REG_SIZE_U8; u8DCMBitPosition++ )
            {
                /* Check if DCM status bit is set */
                if( (uint32)0UL < ( u32RegisterValue & ( (uint32)1UL << u8DCMBitPosition ) ) )
                {
                    /* Calculate DCM FaultID */
                    u8FaultId = ( FCCU_REG_SIZE_U8 * u8DCMRegIndex ) + u8DCMBitPosition;

                    eMcem_Fccu_CallNMINotificationFunction( u8FaultId );
                }
            }
        }
    }

    return u8FaultId;
}

/**
* @brief      Call NMI user notification function
* @details    Function checks if user NMI notification function is set and calls it if so.
*
* @param[in]  u8FaultId   Fault ID for passing to the NMI user notification function
*
* @return     void
*
*/
static void eMcem_Fccu_CallNMINotificationFunction( uint8 u8FaultId )
{
    /* Check if user NMI notification function is not null */
    if( NULL_PTR != eMcem_Fccu_pCurrentConfigPtr->Fault_NMINotification )
    {
        /* Call user NMI notification function with fault ID parameter */
        eMcem_Fccu_pCurrentConfigPtr->Fault_NMINotification( u8FaultId );
    }
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
/**
* @brief      Execute FCCU operation and configures other bitfields in CTRL register.
* @details    Execute a specific FCCU internal operation - change the state to CONFIG or NORMAL, read
*             frozen registers, clear fault flags, etc. Function waits for the operation completion
*             (or until a timeout occurs).
*
* @param[in]  nOpType       Operation type
*
* @return     Std_ReturnType
* @retval           E_OK      Operation finished properly
* @retval           E_NOT_OK  Otherwise
*
*/
Std_ReturnType eMcem_Fccu_ExecuteOperationAndConfigureCtrlReg( eMcem_Fccu_OpType nOpType )
{
    volatile Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;
    uint32 u32CtrlReg = SAFETYBASE_REG_READ32( FCCU_CTRL_ADDR32 ) & FCCU_CTRL_CFG_VALUES_MASK;
    boolean bOpPerformed = (boolean)TRUE;

    /* Test operation is not in progress and enter exclusive area */
    if( (Std_ReturnType)E_OK == eMcem_Fccu_TestAndLockFCCUAccess() )
    {
        switch( nOpType )
        {
            case FCCU_ENTER_CONFIG_STATE:
            {
                SAFETYBASE_REG_WRITE32( FCCU_CTRLK_ADDR32, FCCU_OP1_KEY_U32 );
                SAFETYBASE_REG_WRITE32( FCCU_CTRL_ADDR32, (uint32)nOpType | u32CtrlReg );
                break;
            }
            case FCCU_ENTER_NORMAL_STATE:
            {
                SAFETYBASE_REG_WRITE32( FCCU_CTRLK_ADDR32, FCCU_OP2_KEY_U32 );
                SAFETYBASE_REG_WRITE32( FCCU_CTRL_ADDR32, (uint32)nOpType | u32CtrlReg );
                break;
            }
            case FCCU_CLEAR_FREEZE_STATUS_REGS:
            case FCCU_CLEAR_OPERATION_STATUS:
            {
                SAFETYBASE_REG_WRITE32( FCCU_CTRL_ADDR32, (uint32)nOpType | u32CtrlReg );
                break;
            }
            default:
            {
                bOpPerformed = (boolean)FALSE;
                break;
            }
        }
        /* Free the exclusive access */
        eMcem_Fccu_UnlockFCCUAccess();

        /* Wait to complete the operation if operation was performed */
        if( (boolean)TRUE == bOpPerformed ){
            nReturnValue = eMcem_Fccu_WaitToComplete( (boolean)TRUE );
        }

        /* Log extended diagnostic data */
        EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_EXECUTE_OP_2, 0U );
    }
    else
    {
        nReturnValue = (Std_ReturnType)E_NOT_OK;

        /* Log extended diagnostic data */
        EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_EXECUTE_OP_1, 0U );
    }

    return nReturnValue;
}

/**
* @brief      FCCU Init function
* @details    Initialization function for the FCCU IP
*
* @param[in]  pConfigPtr  Configuration pointer used for initialization
*
* @return     Std_ReturnType
* @retval           E_OK          Initialization was executed correctly
* @retval           E_NOT_OK      Initialization was not executed correctly
*
* @note       Additionally, all pending (asserted) faults are cleared (FCCU_NCF_Sn)
*
*/
Std_ReturnType eMcem_Fccu_Init( const eMcem_Fccu_ConfigType *pConfigPtr )
{
    uint32 u32ReadBack;
    uint8 u8Bank;
    volatile Std_ReturnType nReturnValue = (Std_ReturnType)E_OK;

    eMcem_Fccu_pCurrentConfigPtr = pConfigPtr;

    /* Set to FALSE to eliminate unwanted TIMEOUT_ISR */
    Fccu_bCfgTimeoutExpired = (boolean)FALSE;

    /* Clear Configuration Timeout Interrupt Flag.
     * Flag shall be cleared at the beginning of eMcem_Fccu_Init to avoid false generation of CFG_TO interrupt.
     * Also CFG_TO flag set with disabled CFG_TO interrupt leads to this function returning E_NOT_OK. */
    SAFETYBASE_REG_WRITE32( FCCU_IRQ_STAT_ADDR32, FCCU_CFG_TO_IRQ_U32 );

#if( STD_ON == EMCEM_FCCU_DEBUG_MODE_ENABLED )
    /* Enable FCCU debug mode if configured */
    SAFETYBASE_REG_WRITE32( FCCU_CTRL_ADDR32, ( (uint32)1UL << EMCEM_FCCU_CTRL_DEBUG_MODE ) );
#endif

    /* Read NCF_S0 status register */
    u32ReadBack = SAFETYBASE_REG_READ32( FCCU_NCF_S_ADDR32( 0U ) );

    /* Check if any NCF flag is set */
    if( (uint32)0UL < u32ReadBack )
    {
        /* Go through all NCF flags */
        for( u8Bank = 0U; EMCEM_FCCU_NCF_TOTAL_NUMBER > u8Bank; u8Bank++ )
        {
            /* Check if specific NCF flag is set */
            if( (uint32)0UL < ( u32ReadBack & ( (uint32)1UL << (uint32)u8Bank ) ) )
            {
                /* Clear NCF flag */
                nReturnValue = eMcem_Fccu_ClearFault( u8Bank );

                /* Clear DCM flags related to current NCF */
                if( (Std_ReturnType)E_OK == nReturnValue )
                {
                    nReturnValue = eMcem_Dcm_ClearNCFFaults( u8Bank );
                }

                /* Log extended diagnostic data */
                EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_INIT_1, u8Bank );
            }
            if( (Std_ReturnType)E_OK != nReturnValue )
            {
                break;
            }
        }
    }

    if( (Std_ReturnType)E_OK == nReturnValue )
    {
        /* Configure FCCU. Enters CONFIG state, configures FCCU, and enters NORMAL state */
        nReturnValue = eMcem_Fccu_ConfigureFccu();
    }
    /* Wait the minimum amount of time (Tmin) after config->normal state transition*/
    eMcem_Fccu_WaitMinEOUTTimeInterval();
    if( (Std_ReturnType)E_OK == nReturnValue )
    {
        /* Check if configuration timeout occurred */
        nReturnValue = eMcem_Fccu_CheckCfgTO();
    }

    if( (Std_ReturnType)E_OK == nReturnValue )
    {
        /* Release EOUT pins */
        DCM_GPR.DCMRWD2.B.EOUT_STAT_DUR_STEST = 0U;
    }

    return nReturnValue;
}

/**
* @brief      Get Errors function
* @details    Function gets logged errors from the FCCU IP, and stores them in the Error container
*
* @param[out] pFaultContainer    Error container where the errors will be stored
* @param[out] pFaultAccumulator  Accumulator where all fault bits are aggregated
*
* @return     void
*
* @violates @ref eMcem_Fccu_c_REF_0807
*
*/
void eMcem_Fccu_GetErrors( uint32 pFaultContainer[], uint32 *pFaultAccumulator )
{
    uint8 u8Bank;

    for( u8Bank = 0U; u8Bank < FCCU_FAULT_REGISTER_COUNT; u8Bank++ )
    {
        /* Read and store FCCU Fault Status register (Mask-Out register reserved bits) */
        /* Mask unused register bit-fields not to return out of range faults */
        pFaultContainer[u8Bank] = SAFETYBASE_REG_READ32( FCCU_NCF_S_ADDR32( u8Bank ) ) & u32FccuNcfSnRegMask[u8Bank];
        /* Accumulate all faults */
        *pFaultAccumulator |= pFaultContainer[u8Bank];
    }
}

/**
* @brief      Clear fault function
* @details    Function shall clear error flag for a specified fault (if SW recoverable).
*
* @param[in]  nFaultId   The ID of the fault that shall be cleared
*
* @return     Std_ReturnType
* @retval           E_OK      Fault was cleared successfully
* @retval           E_NOT_OK  Fault was not cleared.
*
* @implements DD_eMcem_ClearFaults_seq
*
*/
Std_ReturnType eMcem_Fccu_ClearFault( eMcem_FaultType nFaultId )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;
    uint8 u8RegisterPosition    = (uint8)( nFaultId >> FCCU_REG_SHIFT_U8 );
    uint8 u8BitPosition         = (uint8)( nFaultId &  FCCU_REG_MASK_U8 );
    uint8 u8LoopCounter         = 0U;
    uint32 u32RegisterValue;

    /* Do nothing if the fault is marked as HW recoverable */
    if( (uint32)0UL == ( ( eMcem_Fccu_pCurrentConfigPtr->Fault_Ncf_Cfg[u8RegisterPosition] ) & ( (uint32)1UL << u8BitPosition ) ) )
    {
        nReturnValue = (Std_ReturnType)E_OK;
    }
    /* Fault is SW recoverable */
    else
    {
        /* Test operation is not in progress and enter exclusive area */
        if( (Std_ReturnType)E_OK == eMcem_Fccu_TestAndLockFCCUAccess() )
        {
            /* Calculate bit mask */
            u32RegisterValue = ( (uint32)FCCU_SHIFT_BIT_U32 << u8BitPosition );

            /* Try to clear fault status until the return value is E_OK or the number of attempts hits the threshold */
            do
            {
                /* Increase loop counter */
                u8LoopCounter++;

                /* Unlock fault clearing */
                SAFETYBASE_REG_WRITE32( FCCU_NCFK_ADDR32, FCCU_NCF_CLR_KEY_U32 );
                /* Clear the fault */
                SAFETYBASE_REG_WRITE32( FCCU_NCF_S_ADDR32( u8RegisterPosition ), u32RegisterValue );

                /* Wait for clearing to complete */
                nReturnValue = eMcem_Fccu_WaitToComplete( (boolean)FALSE );

                /* Log faults only in the last loop iteration */
                if( u8LoopCounter == FCCU_MAX_FAULT_CLEAR_COUNT_U8 )
                {
                    /* Log extended diagnostic data */
                    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_CLEAR_FAULT_2, u8LoopCounter );
                    EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, (uint32)nFaultId );
                }

                /* Fault clearing finished properly */
                if( (Std_ReturnType)E_OK == nReturnValue )
                {
                    /* Check if fault is still present */
                    nReturnValue = eMcem_Fccu_CheckFaultStatus( nFaultId, u8LoopCounter );
                }
            } while( ( (Std_ReturnType)E_NOT_OK == nReturnValue ) && ( FCCU_MAX_FAULT_CLEAR_COUNT_U8 > u8LoopCounter ) );

            /* Free the exclusive access */
            eMcem_Fccu_UnlockFCCUAccess();
        }
        else
        {
            /* Log extended diagnostic data */
            EMCEM_DIAG_STORE_FAILURE_POINT( (Std_ReturnType)E_NOT_OK, EMCEM_FP_FCCU_CLEAR_FAULT_1, 0U );
        }
    }

    return nReturnValue;
}

/**
* @brief      Inject fault function
* @details    Inject the fault in the FCCU
*
* @param[in]  nFaultId   ID of the fault that shall be injected
*
* @return     void
*
*/
void eMcem_Fccu_InjectFault( eMcem_FaultType nFaultId )
{
    /* Inject Fake non-critical fault */
    SAFETYBASE_REG_WRITE32( FCCU_NCFF_ADDR32, nFaultId );
}

/**
* @brief      Enter FCCU Test Fault Output Mode
* @details    Puts FCCU into CONFIG state and writes to FCCU CFG register
*             to enter one of the Test Fault Output Modes. Then enters
*             FCCU NORMAL state.
*
* @param[in]  testModeId    ID of Test mode to enter.
*
* @return     Std_ReturnType
* @retval           E_OK      Test mode was entered successfully.
* @retval           E_NOT_OK  Test mode was not entered.
*
*/
Std_ReturnType eMcem_Fccu_EnterTestFOM( eMcem_TestModeType testModeId )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_OK;

    /* Enter CONFIG State */
    nReturnValue = eMcem_Fccu_ExecuteOperationAndConfigureCtrlReg( FCCU_ENTER_CONFIG_STATE );

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_ENTER_TEST_FOM_1, 0U );

    if( (Std_ReturnType)E_OK == nReturnValue )
    {
        /* Set Fault Output Mode to Test mode. Set only FOM bits */
        SAFETYBASE_REG_RMW32( FCCU_CFG_ADDR32, ( 7UL << EMCEM_FCCU_CFG_FOM ), ( (uint32)testModeId << EMCEM_FCCU_CFG_FOM ) );

        /* Enter NORMAL State */
        nReturnValue = eMcem_Fccu_ExecuteOperationAndConfigureCtrlReg( FCCU_ENTER_NORMAL_STATE );

        /* Log extended diagnostic data */
        EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_ENTER_TEST_FOM_2, 0U );
    }

    return nReturnValue;
}

/**
* @brief      Exit FCCU Test Fault Output Mode
* @details    Puts FCCU into CONFIG state and writes to FCCU CFG register
*             to restore the Fault Output Mode from configuration. Then
*             enters FCCU NORMAL state.
*
* @return     Std_ReturnType
* @retval           E_OK      Fault Output Mode was restored successfully.
* @retval           E_NOT_OK  Fault Output Mode was not restored.
*
*/
Std_ReturnType eMcem_Fccu_ExitTestFOM( void )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_OK;

    /* Enter CONFIG State */
    nReturnValue = eMcem_Fccu_ExecuteOperationAndConfigureCtrlReg( FCCU_ENTER_CONFIG_STATE );

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_EXIT_TEST_FOM_1, 0U );

    if( (Std_ReturnType)E_OK == nReturnValue )
    {
        /* Restore CFG register from configuration values */
        SAFETYBASE_REG_RMW32( FCCU_CFG_ADDR32, ( 7UL << EMCEM_FCCU_CFG_FOM ), ( eMcem_Fccu_pCurrentConfigPtr->Fault_Config & ( 7UL << EMCEM_FCCU_CFG_FOM ) ) );

        /* Enter NORMAL State */
        nReturnValue = eMcem_Fccu_ExecuteOperationAndConfigureCtrlReg( FCCU_ENTER_NORMAL_STATE );

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_EXIT_TEST_FOM_2, 0U );
    }

    return nReturnValue;
}

/**
* @brief      Read EOUT signal
* @details    A function to read one of the EOUT signals from EINOUT register. For testing.
*
* @param[in]  errorOutput    ID of EOUT signal to read.
*
* @return     EOUT signal value
*
*/
uint8 eMcem_Fccu_ReadErrorOutput( eMcem_ErrorOutputType errorOutput )
{
    /* Read EINOUT register EOUT bit value */
    return (uint8)( SAFETYBASE_REG_BIT_GET32( FCCU_EINOUT_ADDR32, ( (uint32)0x1UL << (uint32)errorOutput ) ) >> (uint32)errorOutput );
}

/**
* @brief      Write EOUT signal
* @details    A function to write one of the EOUT signals to EINOUT register. For testing.
*
* @param[in]  errorOutput    ID of EOUT signal to write.
* @param[in]  value          value to write.
*
* @return     void
*
*/
void eMcem_Fccu_WriteErrorOutput( eMcem_ErrorOutputType errorOutput, uint8 u8Value )
{
    /* Write EINOUT register EOUT bit value */
    SAFETYBASE_REG_RMW32( FCCU_EINOUT_ADDR32, ( (uint32)0x1UL << (uint32)errorOutput ), ( (uint32)u8Value << (uint32)errorOutput ) );
}

/**
* @brief      Process FCCU NMI event
* @details    A function to check if NMI originated in FCCU. If so, user NMI notification function and SW Reco is called
*
* @return     Std_ReturnType
* @retval           E_OK        NMI has originated in FCCU
* @retval           E_NOT_OK    NMI has not originated in FCCU
*
*/
Std_ReturnType eMcem_Fccu_ProcessNMI( void )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;
    uint8 u8FaultId = 0xFFU;
    uint8 u8Bank;
    uint32 u32RegisterValue;

    /* Read the FCCU_IRQ_STAT register */
    u32RegisterValue = SAFETYBASE_REG_READ32( FCCU_IRQ_STAT_ADDR32 );

    /* Check the FCCU_IRQ_STAT.NMI flag */
    if( (uint32)0UL < ( u32RegisterValue & FCCU_NMI_IRQ_MASK_U32 ) )
    {   /* NMI IRQ asserted, read the FCCU status */

        /* Check whether the FCCU is in the FAULT state */
        u32RegisterValue = SAFETYBASE_REG_READ32( FCCU_STAT_ADDR32 );
        u32RegisterValue &= FCCU_STATUS_MASK_U32;
        if( FCCU_FAULT_STATE_U32 == u32RegisterValue )
        {   /* FCCU has generated the NMI IRQ */

            /* Go through fault status registers */
            for( u8Bank = 0U; u8Bank < FCCU_FAULT_REGISTER_COUNT; u8Bank++ )
            {
                /* Go through NCF_S register bits. Check which fault is active and call NMI routine for that fault */
                u8FaultId = eMcem_Fccu_CheckNcfStatusNMI( u8Bank );

                /* Break out of the loop if fault was found */
                if( 0xFFU > u8FaultId )
                {
                    nReturnValue = (Std_ReturnType)E_OK;
                    break;
                }
            }
        }
        else /* FCCU not in FAULT state */
        {
            /* Log extended diagnostic data */
            EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_PROCESS_NMI_2, 0U );
            EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, u32RegisterValue );
        }
    }
    else /* FCCU_IRQ_STAT.NMI flag is not set */
    {
        /* Log extended diagnostic data */
        EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_PROCESS_NMI_1, 0U );
        EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, u32RegisterValue );
    }

    /* No fault was found */
    if( 0xFFU == u8FaultId )
    {
        /* Log extended diagnostic data */
        EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_PROCESS_NMI_3, 0U );
    }

    return nReturnValue;
}

/**
* @brief      Activate or deactivate EOUT signaling.
* @details    A function to activate or deactivate the signaling of EOUT pins.
*
* @param[in]  state      State to set. Activate or deactivate EOUT signals.
*
* @return     Std_ReturnType
* @retval           E_OK      State has been changed
* @retval           E_NOT_OK  State has not been changed.
*
*/
Std_ReturnType eMcem_Fccu_SetEOUTSignaling( eMcem_EOUTStateType state )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    /* Enter CONFIG State */
    nReturnValue = eMcem_Fccu_ExecuteOperationAndConfigureCtrlReg( FCCU_ENTER_CONFIG_STATE );

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_SET_EOUT_SIGNALING_1, 0U );

    if( (Std_ReturnType)E_OK == nReturnValue )
    {
        /* Set state of EOUT pins. Set only FCCU_SET_AFTER_RESET bit */
        SAFETYBASE_REG_RMW32( FCCU_CFG_ADDR32, ( (uint32)1UL << EMCEM_FCCU_CFG_EOUT_AFTER_RESET ), ( (uint32)state << EMCEM_FCCU_CFG_EOUT_AFTER_RESET ) );

        /* Enter NORMAL State */
        nReturnValue = eMcem_Fccu_ExecuteOperationAndConfigureCtrlReg( FCCU_ENTER_NORMAL_STATE );

        /* Log extended diagnostic data */
        EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_SET_EOUT_SIGNALING_2, 0U );
    }

    return nReturnValue;
}

/**
* @brief      Control EOUT signaling mode.
* @details    A function to set the controlling mode of EOUT pins. Applies only to Bi-Stable and Fault-Toggle
*             fault output modes and when EOUT signaling is active.
*
* @param[in]  mode      Controlling mode to set. EOUT signals to be driven by FSM, LOW, or HIGH.
*
* @return     Std_ReturnType
* @retval           E_OK      Controlling mode has been changed
* @retval           E_NOT_OK  Controlling mode has not been changed.
*
*/
Std_ReturnType eMcem_Fccu_SetEOUTControlMode( eMcem_EOUTModeType mode )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    /* Enter CONFIG State */
    nReturnValue = eMcem_Fccu_ExecuteOperationAndConfigureCtrlReg( FCCU_ENTER_CONFIG_STATE );

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_SET_EOUT_CONTROL_MODE_1, 0U );

    if( (Std_ReturnType)E_OK == nReturnValue )
    {
        /* Set EOUT pins control mode. Set only FCCU_SET_CLEAR bits */
        SAFETYBASE_REG_RMW32( FCCU_CFG_ADDR32, ( 3UL << EMCEM_FCCU_CFG_FCCU_SET_CLEAR2 ), ( (uint32)mode << EMCEM_FCCU_CFG_FCCU_SET_CLEAR2 ) );

        /* Enter NORMAL State */
        nReturnValue = eMcem_Fccu_ExecuteOperationAndConfigureCtrlReg( FCCU_ENTER_NORMAL_STATE );

        /* Log extended diagnostic data */
        EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_SET_EOUT_CONTROL_MODE_2, 0U );
    }

    return nReturnValue;
}

/**
* @brief      FCCU transient lock configuration function
* @details    Use this function to transiently (soft) lock the configuration of FCCU
*
* @return     void
*
*/
void eMcem_Fccu_TransientlyLockConfiguration( void )
{
    /* Write transient lock key and lock FCCU configuration */
    SAFETYBASE_REG_WRITE32( FCCU_TRANS_LOCK_ADDR32, FCCU_TRANS_LOCK_KEY_U32 );
}

/**
* @brief      FCCU permanent lock configuration function
* @details    Use this function to permanently (hard) lock the configuration of FCCU
*
* @return     void
*
*/
void eMcem_Fccu_PermanentlyLockConfiguration( void )
{
    /* Write permanent lock key and lock FCCU configuration */
    SAFETYBASE_REG_WRITE32( FCCU_PERMNT_LOCK_ADDR32, FCCU_PERM_LOCK_KEY_U32 );
}

/**
* @brief      Unlock transiently locked configuration
* @details    Use this to unlock transiently locked FCCU configuration
*
* @return     void
*
*/
void eMcem_Fccu_UnlockTrans( void )
{
    /* Unlock FCCU transient lock */
    SAFETYBASE_REG_WRITE32( FCCU_TRANS_LOCK_ADDR32, FCCU_TRANS_UNLOCK_KEY_U32 );
}
/**
* @brief      Wait for Fccu EOUT Tmin time interval
* @details    Function waits for the internal FCCU operation completion for Tmin time
*
* @return     void
*
*/
static void eMcem_Fccu_WaitMinEOUTTimeInterval( void )
{
    uint32 u32OsIfTicksElapsed        = 0UL;
    uint32 u32MinEoutReqTicks         = 0UL;
    uint32 u32OsIfTicksStart;
    /* Select configured timer counter */
    OsIf_CounterType nOsifCounterType = (OsIf_CounterType)eMcem_Fccu_pCurrentConfigPtr->Fault_TminOsifCounterType;
    eMcem_EOUTCounterDivType nCounterDivider = EMCEM_FCCU_EOUT_COUNTER_DIV_1;

    if( nOsifCounterType != OSIF_COUNTER_DUMMY )
    {
        static const eMcem_EOUTCounterDivType aeFircDivSelToEoutCtrDiv[] =
        {
            EMCEM_FCCU_EOUT_COUNTER_DIV_2,
            EMCEM_FCCU_EOUT_COUNTER_DIV_2,
            EMCEM_FCCU_EOUT_COUNTER_DIV_16,
            EMCEM_FCCU_EOUT_COUNTER_DIV_1
        };
        nCounterDivider = aeFircDivSelToEoutCtrDiv[CONFIG_GPR.CONFIG_REG_GPR.B.FIRC_DIV_SEL];
        /* Use computed value using OSIF counter */
        u32MinEoutReqTicks = OsIf_MicrosToTicks( EMCEM_FCCU_MIN_EOUT_INTERVAL_US( eMcem_Fccu_pCurrentConfigPtr->Fault_DeltaT, (uint32)nCounterDivider ), nOsifCounterType);
    }
    else
    {
        /* Use empirical value set in the configuration */
        u32MinEoutReqTicks = eMcem_Fccu_pCurrentConfigPtr->Fault_TminDummyCounterMethodCount;
    }

    u32OsIfTicksStart = OsIf_GetCounter( nOsifCounterType );
    do
    {
        /* Find out the Minimum Fault-Output (EOUT) Timer Interval in MCU ticks*/
        u32OsIfTicksElapsed += OsIf_GetElapsed( &u32OsIfTicksStart, nOsifCounterType );
    } while( u32MinEoutReqTicks > u32OsIfTicksElapsed );
}
#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */
