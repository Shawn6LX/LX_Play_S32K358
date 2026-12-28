/**
*   @file    eMcem.c
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - API source.
*   @details This file implements eMcem API.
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
#include "Platform_Types.h"
#include "eMcem.h"
#include "eMcem_IrqHandler.h"
#include "eMcem_Lib_Ext.h"
#include "SafetyBase.h"
#include "eMcem_ExtDiagApi.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_SW_MAJOR_VERSION_C           1
#define EMCEM_SW_MINOR_VERSION_C           0
#define EMCEM_SW_PATCH_VERSION_C           6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_SW_MAJOR_VERSION_C != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_SW_MINOR_VERSION_C != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_SW_PATCH_VERSION_C != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem.c and S32_SPD version are different"
#endif

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
/**
* @brief Service ID for eMcem_Init function.
* @details Used when checking the driver state.
* */
#define EMCEM_INIT_ID                   0U
/**
* @brief Service ID for eMcem_InjectFault function.
* @details Used when checking the driver state.
* */
#define EMCEM_INJECT_FAULT_ID           1U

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
* @brief          Driver state.
* @details        The eMCEM driver changes state during start-up or runtime from EMCEM_S_UINIT to EMCEM_S_INITIALIZED.
*                 If the configuration lock type is set to HARD_LOCK, driver locks its configuration
*                 and changes its state to EMCEM_S_LOCKED.
*/
eMcem_StateType eMcem_DriverState;

#define EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "eMcem_MemMap.h"

#define EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
#include "eMcem_MemMap.h"

/**
* @brief          Latest Configuration pointer.
* @details        When the eMCEM driver is initialized, the initialization pointer is stored to be used later.
*/
const eMcem_ConfigType *eMcem_pConfigPtr;

#define EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
#include "eMcem_MemMap.h"

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
#define EMCEM_START_SEC_CODE
#include "eMcem_MemMap.h"

static Std_ReturnType eMcem_ValidateInitPtr( const eMcem_ConfigType *pConfigPtr );
static Std_ReturnType eMcem_ValidateErrorPtr( const eMcem_FaultContainerType *pFaultsContainer );
static Std_ReturnType eMcem_ValidateFaultId( eMcem_FaultType nFaultId );
static Std_ReturnType eMcem_CheckState( uint8 u8FuncId );
static void eMcem_LockFccu( void );

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/
/**
* @brief      Validate Init Pointer
* @details    When initializing, a pointer to the init structure is used.
*
* @param[in]  pConfigPtr      Configuration pointer to be validated.
*
* @return     Std_ReturnType
* @retval           E_OK for valid pointer
* @retval           E_NOT_OK otherwise
*
*/
static Std_ReturnType eMcem_ValidateInitPtr( const eMcem_ConfigType *pConfigPtr )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    if( NULL_PTR != pConfigPtr )
    {
        nReturnValue = (Std_ReturnType)E_OK;
    }

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_VALIDATE_INIT_PTR, 0U )

    return nReturnValue;
}

/**
* @brief      Faults Container pointer validator.
* @details    When getting the errors, application provides a pointer to a structure where the driver
*             shall store the errors. This function checks that the pointer is not NULL.
*
* @param[in]  pFaultsContainer Pointer to be validated.
*
* @return     Std_ReturnType
* @retval           E_OK      Pointer is valid
* @retval           E_NOT_OK  Otherwise
*
*/
static Std_ReturnType eMcem_ValidateErrorPtr( const eMcem_FaultContainerType *pFaultsContainer )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    if( NULL_PTR != pFaultsContainer )
    {
        nReturnValue = (Std_ReturnType)E_OK;
    }

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_VALIDATE_ERROR_PTR, 0U )

    return nReturnValue;
}

/**
* @brief      Function to validate if fault is in acceptable range and enabled.
* @details    Before a parameter is used, it shall be checked for plausibility.
*
* @param[in]  nFaultId        Fault ID to be validated.
*
* @return     Std_ReturnType
* @retval           E_OK      for valid fault ID
* @retval           E_NOT_OK  otherwise
*
*/
static Std_ReturnType eMcem_ValidateFaultId( eMcem_FaultType nFaultId )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;
    uint8 u8RegisterPosition    = (uint8)( nFaultId >> EMCEM_FAULT_CONTAINER_SHIFT );
    uint8 u8BitPosition         = (uint8)( nFaultId &  EMCEM_FAULT_CONTAINER_MASK );
    boolean bValidFault;

    bValidFault = eMcem_CheckValidFault_Int( nFaultId );

    /* Check if nFaultId is valid */
    if( (boolean)TRUE == bValidFault )
    {
        /* Check if nFaultId is not a reserved signal */
        if( 0UL < ( eMcem_au32StaticFaultMasks[u8RegisterPosition] & ( 1UL << u8BitPosition ) ) )
        {
            nReturnValue = (Std_ReturnType)E_OK;
        }
        else
        {
            /* Log extended diagnostic data */
            EMCEM_DIAG_STORE_FAILURE_POINT( (Std_ReturnType)E_NOT_OK, EMCEM_FP_VALIDATE_FAULT_ID_2, 0U )
            EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( (Std_ReturnType)E_NOT_OK, (uint32)nFaultId )
        }
    }
    else
    {
        /* Log extended diagnostic data */
        EMCEM_DIAG_STORE_FAILURE_POINT( (Std_ReturnType)E_NOT_OK, EMCEM_FP_VALIDATE_FAULT_ID_1, 0U )
    }

    return nReturnValue;
}

/**
* @brief      Check State Mechanism.
* @details    Function preventing 2 cases from happening:
*                   1. Initialization of locked eMCEM
*                   2. Injecting a fault into uninitialized eMCEM
*
* @param[in]  u8FuncId        Function ID.
*
* @return     Std_ReturnType
* @retval           E_OK for  Valid state
* @retval           E_NOT_OK  Otherwise
*
*/
static Std_ReturnType eMcem_CheckState( uint8 u8FuncId )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_OK;

    if( EMCEM_INIT_ID == u8FuncId )
    {
        if( EMCEM_S_LOCKED == eMcem_DriverState )
        {
            nReturnValue = (Std_ReturnType)E_NOT_OK;
        }
    }
    else if( EMCEM_INJECT_FAULT_ID == u8FuncId )
    {
        if( EMCEM_S_UNINIT == eMcem_DriverState )
        {
            nReturnValue = (Std_ReturnType)E_NOT_OK;
        }
    }
    else
    {
        nReturnValue = (Std_ReturnType)E_OK;
    }

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_CHECK_STATE, 0U )
    EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, (uint32)eMcem_DriverState )

    return nReturnValue;
}

/**
* @brief      Lock FCCU after init
* @details    Function locks FCCU with configured lock type (transient, permanent, no lock).
*
* @return     void
*
*/
static void eMcem_LockFccu( void )
{
    if( EMCEM_SOFT_LOCK == eMcem_pConfigPtr->CfgLockType )
    {
        /* Lock the configuration transiently */
        eMcem_TransientlyLockConfiguration_Int();
    }
    else if( EMCEM_HARD_LOCK == eMcem_pConfigPtr->CfgLockType )
    {
        /* Lock the configuration permanently */
        eMcem_PermanentlyLockConfiguration_Int();
        eMcem_DriverState = EMCEM_S_LOCKED;
    }
    else
    {
       /* No action needed */
    }
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
/**
* @brief      Default alarm handler
* @details    Function used for handling of FCCU faults where user haven@@t specified own handler.
*
* @param[in]  nFaultId Fault to be handled. Not used in this handler.
*
* @return     eMcem_ErrRecoveryType
* @retval           EMCEM_ERR_NOT_RECOVERED - FCCU error has not been recovered (default handler)
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_AlarmHandler
*
*/
eMcem_ErrRecoveryType eMcemDefaultAlarmHandler( eMcem_FaultType nFaultId )
{
    /* Solution to suppress the unused parameter warning */
    (void)nFaultId;
    return EMCEM_ERR_NOT_RECOVERED;
}

/**
* @brief      Initialize the eMCEM driver.
* @details    The function initializes the eMCEM driver according to the configuration passed
*             as parameter (post-build) or according to the static one (pre-compile).
*
* @param[in]  pConfigPtr      Configuration pointer referring to the configuration structure.
*
* @return     Std_ReturnType
* @retval           E_OK      Initialization of the driver succeeded. The driver is functional and
*                             its state is EMCEM_S_LOCKED or EMCEM_S_INITIALIZED, depending whether the
*                             configuration uses hard-locking or not.
* @retval           E_NOT_OK  Initialization of the driver did not succeed. Configuration timeout expired, or the
*                             register configuration failed. Driver state is EMCEM_S_UNINIT.
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_Init, DD_eMcem_Init_seq
*
*/
Std_ReturnType eMcem_Init( const eMcem_ConfigType *pConfigPtr )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    /* Clear extended diagnostic data */
    EMCEM_DIAG_CLEAR_DATA()

    /* Validate pointer to configuration structure */
    if( (Std_ReturnType)E_OK == eMcem_ValidateInitPtr( pConfigPtr ) )
    {
        /* Validate state */
        if( (Std_ReturnType)E_OK == eMcem_CheckState( EMCEM_INIT_ID ) )
        {
            /* Set the driver state to INITIALIZED to prevent spurious interrupt in ConfigTimeoutISR */
            eMcem_DriverState = EMCEM_S_INITIALIZED;

            /* Save the cfg address */
            eMcem_pConfigPtr = pConfigPtr;

            /* Initialize the FCCU */
            nReturnValue = eMcem_Fccu_Init_Int( pConfigPtr );

            if( (Std_ReturnType)E_OK == nReturnValue )
            {
                /* Lock FCCU with configured lock type (transient, permanent, no lock) */
                eMcem_LockFccu();

                /* Initialization of IPs */
                nReturnValue = eMcem_Init_Int( pConfigPtr );

                /* Check if Initialization of IPs went OK */
                if( (Std_ReturnType)E_NOT_OK == nReturnValue )
                {
                    /* Initialization was not successful. Change driver state back to UNINIT to prevent executing other functions */
                    eMcem_DriverState = EMCEM_S_UNINIT;
                }
            }
            else /* (Std_ReturnType)E_OK != nReturnValue */
            {
                /* Initialization was not successful. Change driver state back to UNINIT to prevent executing other functions */
                eMcem_DriverState = EMCEM_S_UNINIT;
            }
        }
    }

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_INIT, 0U )

    return nReturnValue;
}

/**
* @brief      Inject a fault.
* @details    Implements mechanism of the eMCEM driver to inject faults into the hardware and test the reaction.
*
* @param[in]  nFaultId        ID of the fault that shall be injected.

* @return     Std_ReturnType
* @retval           E_OK      Fault has been injected.
* @retval           E_NOT_OK  Fault has not been injected.
*
* @pre        Driver shall be initialized.
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_InjectFault
*
*/
Std_ReturnType eMcem_InjectFault( eMcem_FaultType nFaultId )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    /* Clear extended diagnostic data */
    EMCEM_DIAG_CLEAR_DATA()

    if( (Std_ReturnType)E_OK == eMcem_CheckState( EMCEM_INJECT_FAULT_ID ) )
    {
        if( (Std_ReturnType)E_OK == eMcem_ValidateFaultId( nFaultId ) )
        {
            nReturnValue = eMcem_InjectFault_Int( nFaultId );
        }
    }

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_INJECT_FAULT, 0U )

    return nReturnValue;
}

/**
* @brief      Return logged error status.
* @details    Function stores status of each NCF into a container provided by the application.
*
* @param[out] pErrorContainer         Error container pointer.
*
* @return     Std_ReturnType
* @retval           E_OK              No fault is pending.
* @retval           E_FAULT_DETECTED  There is at least one logged fault.
* @retval           E_NOT_OK          Otherwise (error container pointer is not valid).
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_GetErrors
*
*/
Std_ReturnType eMcem_GetErrors( eMcem_FaultContainerType *pErrorContainer )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    /* Clear extended diagnostic data */
    EMCEM_DIAG_CLEAR_DATA()

    if( (Std_ReturnType)E_OK == eMcem_ValidateErrorPtr( pErrorContainer ) )
    {
        nReturnValue = eMcem_GetErrors_Int( pErrorContainer );
    }

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_GET_ERRORS, 0U )

    return nReturnValue;
}

/**
* @brief      Clear software recoverable fault.
* @details    When a software recoverable fault occurs, a software routine shall remove the fault
*             cause and then it shall clear the fault status using this function.
*
* @param[in]  nFaultId        ID of the fault that shall be cleared. If the fault is not marked as software
*                             recoverable, the request is ignored.
*
* @return     Std_ReturnType
* @retval           E_OK      Fault was cleared successfully.
* @retval           E_NOT_OK  Fault was not cleared.
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_ClearFaults
*
*/
Std_ReturnType eMcem_ClearFaults( eMcem_FaultType nFaultId )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    /* Clear extended diagnostic data */
    EMCEM_DIAG_CLEAR_DATA()

    if( (Std_ReturnType)E_OK == eMcem_ValidateFaultId( nFaultId ) )
    {
        nReturnValue = eMcem_ClearFaults_Int( nFaultId );
    }

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_CLEAR_FAULTS, 0U )

    /* Fault injection testing point */
    SBASE_FAULT_INJECTION_POINT( EMCEM_FIP_RETURN_CLEAR_FAULTS_0 );

    return nReturnValue;
}

/**
* @brief      Enter FCCU Test Fault Output Mode
* @details    A function to enter Test Fault Output Mode to enable the manipulation with EOUT pins for testing purposes.
*
* @param[in]  testModeId      ID of Test mode to enter.
*
* @return     Std_ReturnType
* @retval           E_OK      Test mode was entered successfully.
* @retval           E_NOT_OK  Test mode was not entered.
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_EnterTestFOM
*
*/
Std_ReturnType eMcem_EnterTestFOM( eMcem_TestModeType testModeId )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    /* Clear extended diagnostic data */
    EMCEM_DIAG_CLEAR_DATA()

    /* Continue only if the configuration is not permanently locked */
    if( EMCEM_HARD_LOCK != eMcem_pConfigPtr->CfgLockType )
    {
        /* If the FCCU is configured to be transiently locked, unlock it */
        if( EMCEM_SOFT_LOCK == eMcem_pConfigPtr->CfgLockType )
        {
            eMcem_UnlockTrans_Int();
        }

        nReturnValue = eMcem_EnterTestFOM_Int( testModeId );

        /* If the FCCU is configured to be transiently locked, lock it */
        if( EMCEM_SOFT_LOCK == eMcem_pConfigPtr->CfgLockType )
        {
            eMcem_TransientlyLockConfiguration_Int();
        }
    }

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_ENTER_TEST_FOM, 0U )

    return nReturnValue;
}

/**
* @brief      Exit FCCU Test Fault Output Mode
* @details    A function to restore the configured Fault Output Mode.
*
* @return     Std_ReturnType
* @retval           E_OK      Fault Output Mode was restored successfully.
* @retval           E_NOT_OK  Fault Output Mode was not restored.
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_ExitTestFOM
*
*/
Std_ReturnType eMcem_ExitTestFOM( void )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    /* Clear extended diagnostic data */
    EMCEM_DIAG_CLEAR_DATA()

    /* Continue only if the configuration is not permanently locked */
    if( EMCEM_HARD_LOCK != eMcem_pConfigPtr->CfgLockType )
    {
        /* If the FCCU is configured to be transiently locked, unlock it */
        if( EMCEM_SOFT_LOCK == eMcem_pConfigPtr->CfgLockType )
        {
            eMcem_UnlockTrans_Int();
        }

        nReturnValue = eMcem_ExitTestFOM_Int();

        /* If the FCCU is configured to be transiently locked, lock it */
        if( EMCEM_SOFT_LOCK == eMcem_pConfigPtr->CfgLockType )
        {
            eMcem_TransientlyLockConfiguration_Int();
        }
    }

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_EXIT_TEST_FOM, 0U )

    return nReturnValue;
}

/**
* @brief      Read EOUT signal
* @details    A function to read one of the EOUT signals from EINOUT register. For testing.
*
* @param[in]  errorOutput     ID of EOUT signal to read.
*
* @return     EOUT signal value
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_ReadErrorOutput
*
*/
uint8 eMcem_ReadErrorOutput( eMcem_ErrorOutputType errorOutput )
{
    uint8 value = 0U;

    value = eMcem_ReadErrorOutput_Int( errorOutput );

    return value;
}

/**
* @brief      Write EOUT signal
* @details    A function to write one of the EOUT signals to EINOUT register. For testing.
*
* @param[in]  errorOutput     ID of EOUT signal to write.
* @param[in]  value           value to write.
*
* @return     void
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_WriteErrorOutput
*
*/
void eMcem_WriteErrorOutput( eMcem_ErrorOutputType errorOutput, uint8 value )
{
    eMcem_WriteErrorOutput_Int( errorOutput, value );
}

/**
* @brief      Assert FCCU software fault.
* @details    Set SW_NCF register bit to trigger a software fault into FCCU.
*
* @param[in]  nFaultId        ID of the SW fault that shall be asserted.
*
* @return     Std_ReturnType
* @retval           E_OK      SW fault has been asserted successfully.
* @retval           E_NOT_OK  SW fault has not been asserted.
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_AssertSWFault
*
*/
Std_ReturnType eMcem_AssertSWFault( eMcem_FaultType nFaultId )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    /* Clear extended diagnostic data */
    EMCEM_DIAG_CLEAR_DATA()

    nReturnValue = eMcem_AssertSWFault_Int( nFaultId );

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_ASSERT_SW_FAULT, 0U )

    return nReturnValue;
}

/**
* @brief      Deassert FCCU software fault.
* @details    Clear SW_NCF register bit to stop the triggering of software fault into FCCU.
*
* @param[in]  nFaultId        ID of the SW fault that shall be deasserted.
*
* @return     Std_ReturnType
* @retval           E_OK      SW fault has been deasserted successfully.
* @retval           E_NOT_OK  SW fault has not been deasserted.
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_DeassertSWFault
*
*/
Std_ReturnType eMcem_DeassertSWFault( eMcem_FaultType nFaultId )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    /* Clear extended diagnostic data */
    EMCEM_DIAG_CLEAR_DATA()

    nReturnValue = eMcem_DeassertSWFault_Int( nFaultId );

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_DEASSERT_SW_FAULT, 0U )

    return nReturnValue;
}

/**
* @brief      Correct correctable error
* @details    Function corrects (reads and writes the value) the correctable error of ERM channel
*
* @param[in]  addr         The address at which the error should be corrected
*
* @return     void
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_CorrectCorrMemErr
*
*/
void eMcem_CorrectCorrMemErr( uint32 addr )
{
    eMcem_CorrectCorrMemErr_Int( addr );
}

/**
* @brief      Get memory error info
* @details    Function retrieves the type, address and ECC syndrome of the last memory error. If available for any channel, provides
*             validated address (in defined address range), otherwise provides only raw data read from error address register.
*
* @param[in]  nChannelId      Memory error source ID
* @param[out] pInfo           Structure with type, raw address data, validated address (if available), and syndrome of the last memory error
*
* @return     Std_ReturnType
* @retval           E_OK      No error occurred
* @retval           E_NOT_OK  An error occurred (correctable, non-correctable or both flags are set) or the pInfo is not initialized.
*
* @pre        pInfo pointer shall not be null.
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_GetMemErrInfo
*
*/
Std_ReturnType eMcem_GetMemErrInfo( eMcem_ChannelType nChannelId, eMcem_MemErrInfoType *pInfo )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_OK;

    /* Clear extended diagnostic data */
    EMCEM_DIAG_CLEAR_DATA()

    if( NULL_PTR != pInfo )
    {
        nReturnValue = eMcem_GetMemErrInfo_Int( nChannelId, pInfo );

        /* Log extended diagnostic data */
        EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_GET_MEM_ERR_INFO_1, 0U )
    }
    else
    {
        nReturnValue = (Std_ReturnType)E_NOT_OK;

        /* Log extended diagnostic data */
        EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_GET_MEM_ERR_INFO_2, 0U )
    }

    return nReturnValue;
}

/**
* @brief      Process FCCU NMI event.
* @details    A function to check if NMI originated in FCCU. If so, user NMI notification function and SW Reco is called
*
* @return     Std_ReturnType
* @retval           E_OK      NMI has originated in FCCU
* @retval           E_NOT_OK  NMI has not originated in FCCU
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_ProcessNMI
*
*/
Std_ReturnType eMcem_ProcessNMI( void )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    /* Clear extended diagnostic data */
    EMCEM_DIAG_CLEAR_DATA()

    if( EMCEM_S_UNINIT != eMcem_DriverState )
    {
        nReturnValue = eMcem_ProcessNMI_Int();

        /* Log extended diagnostic data */
        EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_PROCESS_NMI_2, 0U )
    }
    else
    {
        /* Log extended diagnostic data */
        EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_PROCESS_NMI_1, 0U )
        EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, (uint32)eMcem_DriverState )
    }

    return nReturnValue;
}

/**
* @brief      Config Timeout Interrupt Routine.
* @details    Report to upper layer of the Config Timeout interrupt.
*
* @return     void
*
* @note       This function shall not be directly called from the user code.
*
*/
void eMcem_CfgToRoutine( void )
{
    if( EMCEM_S_UNINIT != eMcem_DriverState )
    {
        if( NULL_PTR != eMcem_pConfigPtr->CfgToNotification )
        {
            eMcem_pConfigPtr->CfgToNotification();
        }
    }
}

#if( STD_ON == EMCEM_EXT_DIAG_ENABLED )
/**
* @brief      Get extended diagnostic data.
* @details    A function to retrieve last API call error diagnostic data.
*
* @param[out] pExtDiagData   Structure with diagnostic data
*
* @pre        pExtDiagData pointer shall not be null.
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_GetExtDiagData
*
*/
void eMcem_GetExtDiagData( eMcem_ExtDiagDataType *pExtDiagData )
{
    uint8 i;

    if( NULL_PTR != pExtDiagData )
    {
        for( i = 0U; i < EMCEM_EXT_DIAG_DATA_MAX_LENGTH; i++ )
        {
            pExtDiagData->aFpId[i] = eMcem_ExtDiagData.aFpId[i];
            pExtDiagData->au8FailingLoopId[i] = eMcem_ExtDiagData.au8FailingLoopId[i];
        }
        pExtDiagData->u32RegisterValue = eMcem_ExtDiagData.u32RegisterValue;
        pExtDiagData->u8ItemsCount = eMcem_ExtDiagData.u8ItemsCount;
    }
}
#endif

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
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_SetEOUTSignaling
*
*/
Std_ReturnType eMcem_SetEOUTSignaling( eMcem_EOUTStateType state )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    /* Clear extended diagnostic data */
    EMCEM_DIAG_CLEAR_DATA()

    /* Continue only if the configuration is not permanently locked */
    if( EMCEM_HARD_LOCK != eMcem_pConfigPtr->CfgLockType )
    {
        /* If the FCCU is configured to be transiently locked, unlock it */
        if( EMCEM_SOFT_LOCK == eMcem_pConfigPtr->CfgLockType )
        {
            eMcem_UnlockTrans_Int();
        }

        nReturnValue = eMcem_SetEOUTSignaling_Int( state );

        /* If the FCCU is configured to be transiently locked, lock it */
        if( EMCEM_SOFT_LOCK == eMcem_pConfigPtr->CfgLockType )
        {
            eMcem_TransientlyLockConfiguration_Int();
        }
    }

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_SET_EOUT_SIGNALING, 0U )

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
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_SetEOUTControlMode
*
*/
Std_ReturnType eMcem_SetEOUTControlMode( eMcem_EOUTModeType mode )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    /* Clear extended diagnostic data */
    EMCEM_DIAG_CLEAR_DATA()

    /* Continue only if the configuration is not permanently locked */
    if( EMCEM_HARD_LOCK != eMcem_pConfigPtr->CfgLockType )
    {
        /* If the FCCU is configured to be transiently locked, unlock it */
        if( EMCEM_SOFT_LOCK == eMcem_pConfigPtr->CfgLockType )
        {
            eMcem_UnlockTrans_Int();
        }

        nReturnValue = eMcem_SetEOUTControlMode_Int( mode );

        /* If the FCCU is configured to be transiently locked, lock it */
        if( EMCEM_SOFT_LOCK == eMcem_pConfigPtr->CfgLockType )
        {
            eMcem_TransientlyLockConfiguration_Int();
        }
    }

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_SET_EOUT_CONTROL_MODE, 0U )

    return nReturnValue;
}

/**
* @brief      Configures channel@@s descriptor words
* @details    Function configures descriptor words for given EIM channel. Up to two bits to inject
*
* @param[in]  nChannelId     ID of the EIM channel, where to set the error injection bit
* @param[in]  u16BitPos1     First bit position within EIM channel to be set. To not inject, set this to EMCEM_EIM_BIT_NOT_VALID
* @param[in]  u16BitPos2     Second bit position within EIM channel to be set. To not inject, set this to EMCEM_EIM_BIT_NOT_VALID
*
* @return     Std_ReturnType
* @retval           E_OK      Descriptor has been successfully set.
* @retval           E_NOT_OK  Descriptor has not been set.
*
* @implements DD_eMcem_SetupInjectionChannel
*
*/
Std_ReturnType eMcem_SetupInjectionChannel( eMcem_FaultType nChannelId, uint16 u16BitPos1, uint16 u16BitPos2 )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    /* Clear extended diagnostic data */
    EMCEM_DIAG_CLEAR_DATA()

    nReturnValue = eMcem_SetupInjectionChannel_Int( nChannelId, u16BitPos1, u16BitPos2 );

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_SETUP_INJECTION_CHANNEL, 0U )

    return nReturnValue;
}

#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */
