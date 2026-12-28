/**
*   @file    eMcem_Xbic.c
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - XBIC IP source.
*   @details This file implements XBIC IP functions for eMcem module.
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
#include "eMcem_Types_Ext.h"
#include "eMcem.h"
#include "eMcem_Xbic.h"
#include "eMcem_Xbic_Types.h"

#if (STD_ON == EMCEM_RTD_RM_ENABLED)

/* RTD Dependecy - RM module */
#include "CDD_Rm.h"

#endif /* STD_ON == EMCEM_RTD_RM_ENABLED */


/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_XBIC_SW_MAJOR_VERSION_C               1
#define EMCEM_XBIC_SW_MINOR_VERSION_C               0
#define EMCEM_XBIC_SW_PATCH_VERSION_C               6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_XBIC_SW_MAJOR_VERSION_C != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_XBIC_SW_MINOR_VERSION_C != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_XBIC_SW_PATCH_VERSION_C != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_Xbic.c and S32_SPD version are different"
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
*             Uses RTD RM module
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
*/
Std_ReturnType eMcem_Xbic_SetupXBICInjection( eMcem_XbicInstanceType xbicInstance, uint8 u8TargetMasterPort, uint8 u8TargetSlavePort, uint8 u8Syndrome )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_OK;
#if (STD_ON == EMCEM_RTD_RM_ENABLED)
        Rm_XbicErrorInjection( (uint32)xbicInstance, u8TargetSlavePort, u8TargetMasterPort, u8Syndrome );
#else
        (void)xbicInstance;
        (void)u8TargetMasterPort;
        (void)u8TargetSlavePort;
        (void)u8Syndrome;
        nReturnValue = (Std_ReturnType)E_NOT_OK;
#endif /* STD_ON == EMCEM_RTD_RM_ENABLED */

    return nReturnValue;
}

/**
 * @brief      Disabling of XBIC error injection
 * @details    Function disables injection for specific XBIC instance
 *             Uses RTD RM module
 *
 * @param[in]  xbicInstance    XBIC instance to disable injection for
 *
 * @return     Std_ReturnType
 * @retval           E_OK      Error injection was disabled
 * @retval           E_NOT_OK  Error RTD RM module not enabled (present in configuration)
 *
 */
Std_ReturnType eMcem_Xbic_DisableXBICInjection( eMcem_XbicInstanceType xbicInstance )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_OK;
#if (STD_ON == EMCEM_RTD_RM_ENABLED)
        Rm_XbicErrorInjectionDisable( (uint32)xbicInstance );
#else
        (void)xbicInstance;
        nReturnValue = (Std_ReturnType)E_NOT_OK;
#endif /* STD_ON == EMCEM_RTD_RM_ENABLED */

    return nReturnValue;
}

/**
* @brief      Retrieval of XBIC error status
* @details    Function retrieves reported information about the most recent transfer with an error detected (contains target master and slave ports, syndrom value, and ports with detected errors)
*             Uses RTD RM module
*
* @param[in]      xbicInstance         XBIC instance to retrieve info from
* @param[in/out]  pXbicErrorStatus     Error status info structure
*
* @return     Std_ReturnType
* @retval           E_OK         Error status retrieval was successful
* @retval           E_NOT_OK     RTD RM module not enabled (present in configuration)
*
*/
Std_ReturnType eMcem_Xbic_GetXBICErrorStatus( eMcem_XbicInstanceType xbicInstance, eMcem_XbicErrorStatusType *pXbicErrorStatus )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_OK;
#if (STD_ON == EMCEM_RTD_RM_ENABLED)
    /* RTD Xbic staus data structure */
    Rm_Xbic_ErrorStatusType pErrorStatus;

    /* Call RTD function - get Xbic status */
    Rm_XbicGetErrorStatus( (uint32)xbicInstance, &pErrorStatus );
    /* Get data from RTD data structure to emcem data structure */
    /* RTD macros are used to tranform values into right bits */
    pXbicErrorStatus->R =
        (XBIC_ESR_SYN(pErrorStatus.synError) |
         XBIC_ESR_MST(pErrorStatus.masterID) |
         XBIC_ESR_SLV(pErrorStatus.slavePort) |
         XBIC_ESR_DPME7(pErrorStatus.aDataPhaseMasterPortError[7]) |
         XBIC_ESR_DPME6(pErrorStatus.aDataPhaseMasterPortError[6]) |
         XBIC_ESR_DPME5(pErrorStatus.aDataPhaseMasterPortError[5]) |
         XBIC_ESR_DPME4(pErrorStatus.aDataPhaseMasterPortError[4]) |
         XBIC_ESR_DPME3(pErrorStatus.aDataPhaseMasterPortError[3]) |
         XBIC_ESR_DPME2(pErrorStatus.aDataPhaseMasterPortError[2]) |
         XBIC_ESR_DPME1(pErrorStatus.aDataPhaseMasterPortError[1]) |
         XBIC_ESR_DPME0(pErrorStatus.aDataPhaseMasterPortError[0]) |
         XBIC_ESR_DPSE7(pErrorStatus.aDataPhaseSlavePortError[7]) |
         XBIC_ESR_DPSE6(pErrorStatus.aDataPhaseSlavePortError[6]) |
         XBIC_ESR_DPSE5(pErrorStatus.aDataPhaseSlavePortError[5]) |
         XBIC_ESR_DPSE4(pErrorStatus.aDataPhaseSlavePortError[4]) |
         XBIC_ESR_DPSE3(pErrorStatus.aDataPhaseSlavePortError[3]) |
         XBIC_ESR_DPSE2(pErrorStatus.aDataPhaseSlavePortError[2]) |
         XBIC_ESR_DPSE1(pErrorStatus.aDataPhaseSlavePortError[1]) |
         XBIC_ESR_DPSE0(pErrorStatus.aDataPhaseSlavePortError[0]) |
         XBIC_ESR_VLD(pErrorStatus.bErrorStatusValid));
#else
    (void)xbicInstance;
    (void)pXbicErrorStatus;
    nReturnValue = (Std_ReturnType)E_NOT_OK;
#endif /* STD_ON == EMCEM_RTD_RM_ENABLED */

    return nReturnValue;
}

/**
* @brief      Retrieval of XBIC error address
* @details    Function retrieves reported address of the most recent transfer with an error detected.
*             Uses RTD RM module
*
* @param[in]  xbicInstance    XBIC instance to retrieve error address from
*
* @return     uint32
* @retval       Retrieved error address
* @retval       EMCEM_XBIC_ADDRESS_ERROR in case RTD RM module not enabled (present in configuration)
*
*/
uint32 eMcem_Xbic_GetXBICErrAddress( eMcem_XbicInstanceType xbicInstance )
{
    uint32 retVal = (uint32)EMCEM_XBIC_ADDRESS_ERROR;
#if (STD_ON == EMCEM_RTD_RM_ENABLED)
    /* RTD Xbic staus data structure */
    Rm_Xbic_ErrorStatusType pErrorStatus;

    /* Call RTD function - get Xbic status */
    Rm_XbicGetErrorStatus( (uint32)xbicInstance, &pErrorStatus );

    retVal = pErrorStatus.errAddressDetect;
#endif /* STD_ON == EMCEM_RTD_RM_ENABLED */
    (void)xbicInstance;
    return retVal;
}

#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */
