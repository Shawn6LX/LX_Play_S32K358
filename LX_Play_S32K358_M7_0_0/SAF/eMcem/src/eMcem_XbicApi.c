/**
*   @file    eMcem_XbicApi.c
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - XBIC API source.
*   @details This file implements XBIC IP specific API functions for eMcem module.
*            Uses RTD RM module.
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
*   Copyright 2020-2025 NXP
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
#include "eMcem_XbicApi.h"
#include "eMcem_Lib_Ext.h"
#include "eMcem_ExtDiagApi.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_XBICAPI_SW_MAJOR_VERSION_C           1
#define EMCEM_XBICAPI_SW_MINOR_VERSION_C           0
#define EMCEM_XBICAPI_SW_PATCH_VERSION_C           6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_XBICAPI_SW_MAJOR_VERSION_C != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_XBICAPI_SW_MINOR_VERSION_C != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_XBICAPI_SW_PATCH_VERSION_C != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_XbicApi.c and S32_SPD version are different"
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


/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/


/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
#define EMCEM_START_SEC_CODE
#include "eMcem_MemMap.h"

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
* @retval           E_NOT_OK  Error RTD RM module not enabled (present in configuration)
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_SetupXBICInjection
*
*/
Std_ReturnType eMcem_SetupXBICInjection( eMcem_XbicInstanceType xbicInstance, uint8 u8TargetMasterPort, uint8 u8TargetSlavePort, uint8 u8Syndrome )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    EMCEM_DIAG_CLEAR_DATA()

    nReturnValue = eMcem_SetupXBICInjection_Int( xbicInstance, u8TargetMasterPort, u8TargetSlavePort, u8Syndrome );

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_SETUP_XBIC_INJECTION, 0U )
    EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, (uint32)xbicInstance )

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
* @retval           E_NOT_OK  Error RTD RM module not enabled (present in configuration)
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_DisableXBICInjection
*
*/
Std_ReturnType eMcem_DisableXBICInjection( eMcem_XbicInstanceType xbicInstance )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    EMCEM_DIAG_CLEAR_DATA()

    nReturnValue = eMcem_DisableXBICInjection_Int( xbicInstance );

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_DISABLE_XBIC_INJECTION, 0U )
    EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, (uint32)xbicInstance )

    return nReturnValue;
}

/**
* @brief      Retrieval of XBIC error status
* @details    Function retrieves reported information about the most recent transfer with an error detected
*             (contains target master and slave ports, syndrom value, and ports with detected errors)
*
* @param[in]      xbicInstance         XBIC instance to retrieve info from
* @param[in/out]  pXbicErrorStatus     Error status info structure
*
* @return     Std_ReturnType
* @retval           E_OK      Error status retrieval was successful
* @retval           E_NOT_OK  RTD RM module not enabled (present in configuration)
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_GetXBICErrorStatus
*
*
*/
Std_ReturnType eMcem_GetXBICErrorStatus( eMcem_XbicInstanceType xbicInstance, eMcem_XbicErrorStatusType *pXbicErrorStatus )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    EMCEM_DIAG_CLEAR_DATA()

    nReturnValue = eMcem_GetXBICErrorStatus_Int( xbicInstance, pXbicErrorStatus );

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_GET_XBIC_ERROR_STATUS, 0U )
    EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, (uint32)xbicInstance )

    return nReturnValue;
}

/**
* @brief      Retrieval of XBIC error address
* @details    Function retrieves reported address of the most recent transfer with an error detected
*
* @param[in]  xbicInstance    XBIC instance to retrieve error address from
*
* @return     uint32
* @retval       Retrieved error address
* @retval       EMCEM_XBIC_ADDRESS_ERROR in case RTD RM module not enabled (present in configuration)
*
* @api        The object is an API and must be documented in the user manual.
*
* @implements DD_eMcem_GetXBICErrAddress
*
*/
uint32 eMcem_GetXBICErrAddress( eMcem_XbicInstanceType xbicInstance )
{
    uint32 u32ErrorAddress = 0UL;

    u32ErrorAddress = eMcem_GetXBICErrAddress_Int( xbicInstance );

    return u32ErrorAddress;
}

#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

#ifdef __cplusplus
}
#endif

/** @} */
