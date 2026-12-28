/**
*   @file    eMcem_Lib_Ext.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - IP wrapper header.
*   @details Contains declarations of the eMcem IP wrapper functions.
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
*   Copyright 2012, 2013, 2015 Freescale
*   Copyright 2017-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_LIB_EXT_H
#define EMCEM_LIB_EXT_H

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
#include "eMcem_Lib_S32K3XX.h"

#include "SchM_eMcem.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_LIB_EXT_SW_MAJOR_VERSION             1
#define EMCEM_LIB_EXT_SW_MINOR_VERSION             0
#define EMCEM_LIB_EXT_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_LIB_EXT_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_LIB_EXT_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_LIB_EXT_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_Lib_Ext.h and S32_SPD version are different"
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
#define EMCEM_START_SEC_CODE
#include "eMcem_MemMap.h"

Std_ReturnType eMcem_Init_Int( const eMcem_ConfigType *pConfigPtr );

Std_ReturnType eMcem_Fccu_Init_Int( const eMcem_ConfigType *pConfigPtr );

Std_ReturnType eMcem_InjectFault_Int( eMcem_FaultType nFaultId );

boolean eMcem_CheckValidFault_Int( eMcem_FaultType nFaultId );

Std_ReturnType eMcem_GetErrors_Int( eMcem_FaultContainerType *pErrorContainer );

Std_ReturnType eMcem_ClearFaults_Int( eMcem_FaultType nFaultId );

Std_ReturnType eMcem_GetMemErrInfo_Int( eMcem_ChannelType nChannelId, eMcem_MemErrInfoType *pInfo );

void eMcem_TransientlyLockConfiguration_Int( void );

void eMcem_PermanentlyLockConfiguration_Int( void );

void eMcem_UnlockTrans_Int( void );

#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

/**
* @brief      eMcem_EnterTestFOM_Int
* @details    A function to enter Test Fault Output Mode to enable
*             the manipulation with EOUT pins for testing purposes. Checks
*             for correct FOM.
*
* @param[in]  testModeId    ID of Test mode to enter
*
* @return     Std_ReturnType
* @retval           E_OK      Test mode was entered successfully.
* @retval           E_NOT_OK  Test mode was not entered.
*
*/
LOCAL_INLINE Std_ReturnType eMcem_EnterTestFOM_Int( eMcem_TestModeType testModeId )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    if( EMCEM_FOM_MODE_EXISTS( testModeId ) )
    {
        nReturnValue = eMcem_Fccu_EnterTestFOM( testModeId );
    }

    return nReturnValue;
}

/**
* @brief      eMcem_ExitTestFOM_Int
* @details    A function to restore the configured Fault Output Mode.
*
* @return     Std_ReturnType
* @retval           E_OK      Fault Output Mode was restored successfully.
* @retval           E_NOT_OK  Fault Output Mode was not restored.
*
*/
LOCAL_INLINE Std_ReturnType eMcem_ExitTestFOM_Int( void )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    nReturnValue = eMcem_Fccu_ExitTestFOM();

    return nReturnValue;
}

/**
* @brief      eMcem_ReadErrorOutput_Int
* @details    A function to read one of the EOUT signals.
*             For testing purposes.
*
* @param[in]  errorOutput    ID of EOUT signal to read.
*
* @return     EOUT signal value
*
*/
LOCAL_INLINE uint8 eMcem_ReadErrorOutput_Int( eMcem_ErrorOutputType errorOutput )
{
    return eMcem_Fccu_ReadErrorOutput( errorOutput );
}

/**
* @brief      eMcem_WriteErrorOutput_Int
* @details    A function to write one of the EOUT signals.
*             For testing purposes.
*
* @param[in]  errorOutput    ID of EOUT signal to write.
* @param[in]  value          value to write.
*
* @return     void
*
*/
LOCAL_INLINE void eMcem_WriteErrorOutput_Int( eMcem_ErrorOutputType errorOutput, uint8 value )
{
    eMcem_Fccu_WriteErrorOutput( errorOutput, value );
}

/**
* @brief      Process FCCU NMI event.
* @details    A function to check if NMI originated in FCCU. If so, user NMI notification function and SW Reco is called
*
* @return     Std_ReturnType
* @retval           E_OK        NMI has originated in FCCU
* @retval           E_NOT_OK    NMI has not originated in FCCU
*
*/
LOCAL_INLINE Std_ReturnType eMcem_ProcessNMI_Int( void )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    nReturnValue = eMcem_Fccu_ProcessNMI();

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
LOCAL_INLINE Std_ReturnType eMcem_SetEOUTSignaling_Int( eMcem_EOUTStateType state )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    if( ( state == EMCEM_FCCU_EOUT_DEACTIVATE ) || ( state == EMCEM_FCCU_EOUT_ACTIVATE ) )
    {
        nReturnValue = eMcem_Fccu_SetEOUTSignaling( state );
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
LOCAL_INLINE Std_ReturnType eMcem_SetEOUTControlMode_Int( eMcem_EOUTModeType mode )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    if( mode <= EMCEM_FCCU_EOUT_HIGH )
    {
        nReturnValue = eMcem_Fccu_SetEOUTControlMode( mode );
    }

    return nReturnValue;
}

#ifdef __cplusplus
}
#endif

#endif /* EMCEM_LIB_EXT_H */
/** @} */
