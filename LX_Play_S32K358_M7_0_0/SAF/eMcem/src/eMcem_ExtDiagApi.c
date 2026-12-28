/**
*   @file    eMcem_ExtDiagApi.c
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Extended diagnostics API source.
*   @details This file implements functions for eMcem extended diagnostics.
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
*   Copyright 2019-2020, 2022-2025 NXP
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
#include "eMcem_ExtDiagApi.h"
#include "eMcem_Cfg.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_EXTDIAGAPI_SW_MAJOR_VERSION_C           1
#define EMCEM_EXTDIAGAPI_SW_MINOR_VERSION_C           0
#define EMCEM_EXTDIAGAPI_SW_PATCH_VERSION_C           6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_EXTDIAGAPI_SW_MAJOR_VERSION_C != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_EXTDIAGAPI_SW_MINOR_VERSION_C != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_EXTDIAGAPI_SW_PATCH_VERSION_C != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_ExtDiagApi.c and S32_SPD version are different"
#endif

#if( STD_ON == EMCEM_EXT_DIAG_ENABLED )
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
* @brief  eMCEM extended diagnostic data.
*/
eMcem_ExtDiagDataType eMcem_ExtDiagData;

#define EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "eMcem_MemMap.h"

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
* @brief        Store failure point
* @details      If last called function return value was E_NOT_OK and layer level is not over maximum,
*               store failure point and loop iteration ID (if available). Increment layer level too.
*
* @param[in]    retVal      Preceding function return value
* @param[in]    fpId        Failure point ID
* @param[in]    loopId      ID of loop iteration, where the failure occurred
*
* @return       void
*
*/
void eMcem_StoreFailurePoint( Std_ReturnType retVal, eMcem_FailurePointType fpId, uint8 loopId )
{
    if( (Std_ReturnType)E_NOT_OK == retVal )
    {
        /* Check if maximum API call tree depth was not reached */
        if( eMcem_ExtDiagData.u8ItemsCount < EMCEM_EXT_DIAG_DATA_MAX_LENGTH )
        {
            /* Log failure point ID and loop ID if available */
            eMcem_ExtDiagData.aFpId[eMcem_ExtDiagData.u8ItemsCount] = fpId;
            eMcem_ExtDiagData.au8FailingLoopId[eMcem_ExtDiagData.u8ItemsCount] = loopId;
            eMcem_ExtDiagData.u8ItemsCount++;
        }
    }
}

/**
* @brief        Backup register data
* @details      Store register data clarifying the failure point.
*
* @param[in]    retVal      Preceding function return value
* @param[in]    regVal      Register value
*
* @return       void
*
*/
void eMcem_StoreFailurePointRegisterData( Std_ReturnType retVal, uint32 regVal )
{
    if( (Std_ReturnType)E_NOT_OK == retVal )
    {
        eMcem_ExtDiagData.u32RegisterValue = regVal;
    }
}

/**
* @brief        Clear extended diagnostic data struct
* @details      Zero all the data in the diagnostics struct
*
* @return       void
*
*/
void eMcem_ClearExtDiagData( void )
{
    uint8 i;
    /* Clear whole array of failure point IDs and loop IDs */
    for( i = 0U; i < EMCEM_EXT_DIAG_DATA_MAX_LENGTH; i++ )
    {
        eMcem_ExtDiagData.aFpId[i] = EMCEM_FP_EMPTY;
        eMcem_ExtDiagData.au8FailingLoopId[i] = 0U;
    }

    /* Clear tree depth counter */
    eMcem_ExtDiagData.u8ItemsCount = 0U;

    /* Clear backed-up register value */
    eMcem_ExtDiagData.u32RegisterValue = 0UL;
}

#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

#endif /* ( STD_ON == EMCEM_EXT_DIAG_ENABLED ) */

#ifdef __cplusplus
}
#endif

/** @} */
