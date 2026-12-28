/**
*   @file    eMcem.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - API header
*   @details Contains declarations of the eMcem API functions.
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

#ifndef EMCEM_H
#define EMCEM_H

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
#include "eMcem_FailurePointList_Ext.h"
#include "eMcem_Eim.h"
#include "eMcem_Erm.h"
#include "eMcem_ErmApi.h"
#include "eMcem_Cfg.h"
#include "eMcem_Lib_Ext.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_SW_MAJOR_VERSION             1
#define EMCEM_SW_MINOR_VERSION             0
#define EMCEM_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem.h and S32_SPD version are different"
#endif


/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/**
* @brief      Access macro for querying collected fault status.
* @details    This macro provides access to the individual fault status from the collection filled by a call to the eMcem_Geterrors() function.
*
* @param[in]  pErrorContainer Collected fault status structure (eMcem_FaultContainerType).
* @param[in]  nFaultId        Fault ID to be queried.
*
* @return     logical
* @retval           ==0       The given fault is not asserted or the ID is not valid.
* @retval           !=0       The given fault is asserted.
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_FAULT_PENDING
*
*/
#define EMCEM_FAULT_PENDING( pErrorContainer, nFaultId ) (eMcem_FaultPending( pErrorContainer, nFaultId ))

/**
* @brief      Access macro for stored eMcem_Geterrors() return status.
* @details    This macro provides access to the stored return value as returned by the call to the eMcem_Geterrors() function.
*
* @param[in]  pErrorContainer          Collected fault status structure (eMcem_FaultContainerType).
*
* @return     Std_ReturnType
* @retval           E_OK               No fault is pending.
* @retval           E_FAULT_DETECTED   There is at least one logged fault.
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_GETERRORS_STATUS
*
*/
#define EMCEM_GETERRORS_STATUS( pErrorContainer )    (eMcem_GetErrorsStatus( pErrorContainer ))


/*==================================================================================================
*                                             ENUMS
==================================================================================================*/


/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/


/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
#define EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "eMcem_MemMap.h"

extern eMcem_StateType eMcem_DriverState;

#define EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "eMcem_MemMap.h"

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
* @brief      Inline function used by the EMCEM_FAULT_PENDING macro (to prevent compiler warnings)
* @details    This function provides access to the individual fault status from the collection filled by a call to the eMcem_Geterrors() function.
*
* @param[in]  pErrorContainer Collected fault status structure (eMcem_FaultContainerType).
* @param[in]  nFaultId        Fault ID to be queried.
*
* @return     logical
* @retval           ==0       The given fault is not asserted or the ID is not valid.
* @retval           !=0       The given fault is asserted.
*
*/
LOCAL_INLINE uint32 eMcem_FaultPending( const eMcem_FaultContainerType *pErrorContainer, eMcem_FaultType nFaultId )
{
    uint32 u32ReturnValue = 0UL;
    uint8 u8RegisterPosition = (uint8)( nFaultId >> EMCEM_FAULT_CONTAINER_SHIFT );
    uint8 u8BitPosition      = (uint8)( nFaultId &  EMCEM_FAULT_CONTAINER_MASK );

    if( EMCEM_FAULT_IN_RANGE( nFaultId ) )
    {
        u32ReturnValue = ( pErrorContainer->au32Faults[u8RegisterPosition] ) & ( 1UL << u8BitPosition );
    }

    return u32ReturnValue;
}

/**
* @brief      Inline function for stored eMcem_Geterrors() return status.
* @details    This function provides access to the stored return value as returned by the call to the eMcem_Geterrors() function.
*
* @param[in]  pErrorContainer          Collected fault status structure (eMcem_FaultContainerType).
*
* @return     Std_ReturnType
* @retval           E_OK               No fault is pending.
* @retval           E_FAULT_DETECTED   There is at least one logged fault.
*
*/
LOCAL_INLINE Std_ReturnType eMcem_GetErrorsStatus( const eMcem_FaultContainerType *pErrorContainer )
{
    return pErrorContainer->nErrorStatus;
}

#define EMCEM_START_SEC_CODE
#include "eMcem_MemMap.h"

Std_ReturnType eMcem_Init( const eMcem_ConfigType *pConfigPtr );

Std_ReturnType eMcem_InjectFault( eMcem_FaultType nFaultId );

Std_ReturnType eMcem_GetErrors( eMcem_FaultContainerType *pErrorContainer );

Std_ReturnType eMcem_ClearFaults( eMcem_FaultType nFaultId );

Std_ReturnType eMcem_EnterTestFOM( eMcem_TestModeType testModeId );

Std_ReturnType eMcem_ExitTestFOM( void );

uint8 eMcem_ReadErrorOutput( eMcem_ErrorOutputType errorOutput );

void eMcem_WriteErrorOutput( eMcem_ErrorOutputType errorOutput, uint8 value );

Std_ReturnType eMcem_AssertSWFault( eMcem_FaultType nFaultId );

Std_ReturnType eMcem_DeassertSWFault( eMcem_FaultType nFaultId );

void eMcem_CorrectCorrMemErr( uint32 addr );

Std_ReturnType eMcem_GetMemErrInfo( eMcem_ChannelType nChannelId, eMcem_MemErrInfoType *pInfo );

Std_ReturnType eMcem_ProcessNMI( void );

#if( STD_ON == EMCEM_EXT_DIAG_ENABLED )
void eMcem_GetExtDiagData( eMcem_ExtDiagDataType *pExtDiagData );
#endif

Std_ReturnType eMcem_SetEOUTSignaling( eMcem_EOUTStateType state );

Std_ReturnType eMcem_SetEOUTControlMode( eMcem_EOUTModeType mode );

Std_ReturnType eMcem_SetupInjectionChannel( eMcem_FaultType nChannelId, uint16 u16BitPos1, uint16 u16BitPos2 );

#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* EMCEM_H */
/** @} */
