/**
*   @file    eMcem_Lib_S32K3XX.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - IP wrapper specific header.
*   @details Contains declarations of the eMcem IP wrapper specific functions.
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
*   Copyright 2017-2023, 2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_LIB_S32K3XX_H
#define EMCEM_LIB_S32K3XX_H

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
#include "eMcem_Cfg.h"
#include "eMcem_Types_Ext.h"
#include "eMcem_Fccu.h"
#include "eMcem_Erm.h"
#include "eMcem_Eim.h"
#include "eMcem_Dcm.h"
#include "eMcem_Xbic.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_LIB_S32K3XX_SW_MAJOR_VERSION             1
#define EMCEM_LIB_S32K3XX_SW_MINOR_VERSION             0
#define EMCEM_LIB_S32K3XX_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_LIB_S32K3XX_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_LIB_S32K3XX_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_LIB_S32K3XX_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_Lib_S32K3XX.h and S32_SPD version are different"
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

/**
* @brief      eMcem_AssertSWFault_Int
* @details    Asserts SW fault triggering to FCCU if the faultID is correct (in proper range)
*
* @param[in]  nFaultId   The ID of SW fault to assert
*
* @return     Std_ReturnType
* @retval           E_OK      SW fault has been asserted successfully.
* @retval           E_NOT_OK  SW fault has not been asserted.
*
*/
LOCAL_INLINE Std_ReturnType eMcem_AssertSWFault_Int( eMcem_FaultType nFaultId )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    if( EMCEM_FAULT_IN_SW_NCF_RANGE( nFaultId ) )
    {
        eMcem_Dcm_AssertSWFault( (uint8)nFaultId - EMCEM_DCM_NCF_7_SW_NCF_0 );
        nReturnValue = (Std_ReturnType)E_OK;
    }

    return nReturnValue;
}

/**
* @brief      eMcem_DeassertSWFault_Int
* @details    Deasserts SW fault triggering to FCCU if the faultID is correct (in proper range)
*
* @param[in]  nFaultId   The ID of SW fault to deassert
*
* @return     Std_ReturnType
* @retval           E_OK      SW fault has been deasserted successfully.
* @retval           E_NOT_OK  SW fault has not been deasserted.
*
*/
LOCAL_INLINE Std_ReturnType eMcem_DeassertSWFault_Int( eMcem_FaultType nFaultId )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    if( EMCEM_FAULT_IN_SW_NCF_RANGE( nFaultId ) )
    {
        eMcem_Dcm_DeassertSWFault( (uint8)nFaultId - EMCEM_DCM_NCF_7_SW_NCF_0 );
        nReturnValue = (Std_ReturnType)E_OK;
    }

    return nReturnValue;
}

/**
* @brief      eMcem_GetCorrMemErrCnt_Int
* @details    Gets correctable error count
*
* @param[in]  nChannelId    The ID of ERM channel
*
* @return     Number of correctable errors
*
*/
LOCAL_INLINE uint8 eMcem_GetCorrMemErrCnt_Int( eMcem_ChannelType nChannelId )
{
    uint8 u8ErrorCount = 0U;

    if( EMCEM_CHANNEL_IN_RANGE( nChannelId ) )
    {
        u8ErrorCount = eMcem_Erm_GetCorrErrCnt( nChannelId );
    }

    return u8ErrorCount;
}

/**
* @brief      eMcem_ClrCorrMemErrCnt_Int
* @details    Clears correctable error count
*
* @param[in]  nChannelId    The ID of ERM channel
*
*/
LOCAL_INLINE void eMcem_ClrCorrMemErrCnt_Int( eMcem_ChannelType nChannelId )
{
    if( EMCEM_CHANNEL_IN_RANGE( nChannelId ) )
    {
        eMcem_Erm_ClrCorrErrCnt( nChannelId );
    }
}

/**
* @brief      eMcem_CorrectCorrMemErr_Int
* @details    Corrects (reads and writes the value) correctable error
*
* @param[in]  addr    The address at which the error should be corrected
*
*/
LOCAL_INLINE void eMcem_CorrectCorrMemErr_Int( uint32 addr )
{
    eMcem_Erm_CorrectCorrErr( addr );
}

/**
* @brief      Configuration of XBIC error injection
* @details    Function configures target master and slave ports, sets syndrome value to inject, and enables injection
*
* @param[in]  xbicInstance         XBIC instance to be injected into
* @param[in]  u8TargetMasterPort   Target Master port for error injection
* @param[in]  u8TargetSlavePort    Target Slave port for error injection
* @param[in]  u8Syndrome           Syndrome value for error injection (will be ORed with calculated one)
*
* @return     Std_ReturnType
* @retval           E_OK      Error injection was successful
* @retval           E_NOT_OK  Error injection was not successful
*
*/
LOCAL_INLINE Std_ReturnType eMcem_SetupXBICInjection_Int( eMcem_XbicInstanceType xbicInstance, uint8 u8TargetMasterPort, uint8 u8TargetSlavePort, uint8 u8Syndrome )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    if( EMCEM_XBIC_INSTANCE_IN_RANGE( (uint8)xbicInstance ) )
    {
        nReturnValue = eMcem_Xbic_SetupXBICInjection( xbicInstance, u8TargetMasterPort, u8TargetSlavePort, u8Syndrome );
    }

    return nReturnValue;
}

/**
* @brief      Disabling of XBIC error injection
* @details    Function disables injection for specific XBIC instance
*
* @param[in]  xbicInstance    XBIC instance to disable injection for
*
* @return     Std_ReturnType
* @retval           E_OK      Error injection was disabled
* @retval           E_NOT_OK  Error injection was not disabled
*
*/
LOCAL_INLINE Std_ReturnType eMcem_DisableXBICInjection_Int( eMcem_XbicInstanceType xbicInstance )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    if( EMCEM_XBIC_INSTANCE_IN_RANGE( (uint8)xbicInstance ) )
    {
        nReturnValue = eMcem_Xbic_DisableXBICInjection( xbicInstance );
    }

    return nReturnValue;
}

/**
* @brief      Retrieval of XBIC error status
* @details    Function retrieves reported information about the most recent transfer with an error detected (contains target master and slave ports, syndrom value, and ports with detected errors)
*
* @param[in]      xbicInstance         XBIC instance to retrieve info from
* @param[in/out]  pXbicErrorStatus     Error status info structure
*
* @return     Std_ReturnType
* @retval           E_OK      Error status retrieval was successful
* @retval           E_NOT_OK  Error status retrieval was not successful
*
*/
/* @violates @ref eMcem_Lib_S32K3XX_h_REF_1902 */
LOCAL_INLINE Std_ReturnType eMcem_GetXBICErrorStatus_Int( eMcem_XbicInstanceType xbicInstance, eMcem_XbicErrorStatusType *pXbicErrorStatus )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    if( EMCEM_XBIC_INSTANCE_IN_RANGE( (uint8)xbicInstance ) )
    {
        nReturnValue = eMcem_Xbic_GetXBICErrorStatus( xbicInstance, pXbicErrorStatus );
    }

    return nReturnValue;
}

/**
* @brief      Retrieval of XBIC error address
* @details    Function retrieves reported address of the most recent transfer with an error detected
*
* @param[in]  xbicInstance    XBIC instance to retrieve error address from
*
* @return     Retrieved error address
*
*/
LOCAL_INLINE uint32 eMcem_GetXBICErrAddress_Int( eMcem_XbicInstanceType xbicInstance )
{
    uint32 u32ErrorAddress = 0UL;

    if( EMCEM_XBIC_INSTANCE_IN_RANGE( (uint8)xbicInstance ) )
    {
        u32ErrorAddress = eMcem_Xbic_GetXBICErrAddress( xbicInstance );
    }

    return u32ErrorAddress;
}

/**
* @brief      Configures channel's descriptor words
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
*/
LOCAL_INLINE Std_ReturnType eMcem_SetupInjectionChannel_Int( eMcem_FaultType nChannelId, uint16 u16BitPos1, uint16 u16BitPos2 )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    if( EMCEM_FAULT_IN_EIM_RANGE( nChannelId ) )
    {
        nReturnValue = eMcem_Eim_SetupInjectionChannel( ( nChannelId - (uint16)DCM_NCF_TOTAL_NUMBER ), u16BitPos1, u16BitPos2 );
    }

    return nReturnValue;
}

#ifdef __cplusplus
}
#endif

#endif /* EMCEM_LIB_S32K3XX_H */

/** @} */
