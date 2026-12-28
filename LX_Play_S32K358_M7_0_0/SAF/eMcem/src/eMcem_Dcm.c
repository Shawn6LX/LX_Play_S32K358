/**
*   @file    eMcem_Dcm.c
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - DCM IP source.
*   @details This file implements DCM IP functions for eMcem module.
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
#include "SafetyBase.h"
#include "eMcem_Cfg.h"
#include "eMcem_Dcm.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_DCM_SW_MAJOR_VERSION_C               1
#define EMCEM_DCM_SW_MINOR_VERSION_C               0
#define EMCEM_DCM_SW_PATCH_VERSION_C               6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_DCM_SW_MAJOR_VERSION_C != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_DCM_SW_MINOR_VERSION_C != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_DCM_SW_PATCH_VERSION_C != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_Dcm.c and S32_SPD version are different"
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

#define EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
#include "eMcem_MemMap.h"

uint32 au32InjectedFaults[DCM_FAULT_REGISTER_COUNT];

#define EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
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
* @brief      Initialize the DCM
* @details    Function clears all error status flags and sets control registers (enables/disables error reporting)
*
* @param[in]  au32DcmEnable   Array of configured values. Enabled/disabled DCM faults (DCMRWD3-5 registers)
*
* @return     void
*
*/
void eMcem_Dcm_Init( const uint32 *const au32DcmEnable )
{
    uint8 i = 0U;

    /* Zero-initialize helper structs for virtual DCM fault injection */
    for( i = 0U; i < DCM_FAULT_REGISTER_COUNT; i++ )
    {
        au32InjectedFaults[i] = 0UL;
    }

    /* Clear DCM faults status flags */
    DCM_GPR.DCMROD3.R = 0xFFFFFFFFUL;
    DCM_GPR.DCMROD4.R = 0xFFFFFFFFUL;
    DCM_GPR.DCMROD5.R = 0xFFFFFFFFUL;
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) || ( SAFETY_BASE_S32K3E == 1 ) \
   )
    DCM_GPR.DCMROD6.R = 0xFFFFFFFFUL;
    DCM_GPR.DCMROD7.R = 0xFFFFFFFFUL;
#if( SAFETY_BASE_S32K3E == 0 )
    DCM_GPR.DCMROD8.R = 0xFFFFFFFFUL;
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
    DCM_GPR.DCMROD9.R = 0xFFFFFFFFUL;
#endif
#endif

    /* Enable configured DCM faults */
    DCM_GPR.DCMRWD3.R = au32DcmEnable[0];
    DCM_GPR.DCMRWD4.R = au32DcmEnable[1];
    DCM_GPR.DCMRWD5.R = au32DcmEnable[2];
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) || ( SAFETY_BASE_S32K3E == 1 ) \
   )
    DCM_GPR.DCMRWD14.R = au32DcmEnable[3];
    DCM_GPR.DCMRWD15.R = au32DcmEnable[4];
#if( SAFETY_BASE_S32K3E == 0 )
    DCM_GPR.DCMRWD16.R = au32DcmEnable[5];
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
    DCM_GPR.DCMRWD17.R = au32DcmEnable[6];
#endif
#endif
}

/**
* @brief      Get Errors function
* @details    Function gets logged errors from the DCM IP, and stores them in the Error container
*
* @param[out] pFaultContainer    Error container where the errors will be stored
* @param[out] pFaultAccumulator  Accumulator where all fault bits are aggregated
*
* @return     void
*
*/
void eMcem_Dcm_GetErrors( uint32 pFaultContainer[], uint32 * pFaultAccumulator )
{
    pFaultContainer[0] = ( DCM_GPR.DCMROD3.R | au32InjectedFaults[0] ) & eMcem_au32StaticFaultMasks[0];
    *pFaultAccumulator |= pFaultContainer[0];

    pFaultContainer[1] = ( DCM_GPR.DCMROD4.R | au32InjectedFaults[1] ) & eMcem_au32StaticFaultMasks[1];
    *pFaultAccumulator |= pFaultContainer[1];

    pFaultContainer[2] = ( DCM_GPR.DCMROD5.R | au32InjectedFaults[2] ) & eMcem_au32StaticFaultMasks[2];
    *pFaultAccumulator |= pFaultContainer[2];

#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) || ( SAFETY_BASE_S32K3E == 1 ) \
   )
    pFaultContainer[3] = ( DCM_GPR.DCMROD6.R | au32InjectedFaults[3] ) & eMcem_au32StaticFaultMasks[3];
    *pFaultAccumulator |= pFaultContainer[3];

    pFaultContainer[4] = ( DCM_GPR.DCMROD7.R | au32InjectedFaults[4] ) & eMcem_au32StaticFaultMasks[4];
    *pFaultAccumulator |= pFaultContainer[4];
#if( SAFETY_BASE_S32K3E == 0 )
    pFaultContainer[5] = ( DCM_GPR.DCMROD8.R | au32InjectedFaults[5] ) & eMcem_au32StaticFaultMasks[5];
    *pFaultAccumulator |= pFaultContainer[5];
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
    pFaultContainer[6] = ( DCM_GPR.DCMROD9.R | au32InjectedFaults[6] ) & eMcem_au32StaticFaultMasks[6];
    *pFaultAccumulator |= pFaultContainer[6];
#endif
#endif
}

/**
* @brief      Clear fault function
* @details    Function shall clear error flag for a specified fault
*
* @param[in]  nFaultId   The ID of the fault that shall be cleared
*
* @return     Std_ReturnType
* @retval           E_OK      Fault was cleared successfully
*
*/
Std_ReturnType eMcem_Dcm_ClearFault( eMcem_FaultType nFaultId )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_OK;
    uint8 u8RegisterPosition    = (uint8)( nFaultId >> 5U );
    uint8 u8BitPosition         = (uint8)( nFaultId & 31U );

    /* Clear specific bit related to DCM fault from the helper structure */
    au32InjectedFaults[u8RegisterPosition] &= ~( 1UL << u8BitPosition );

    /* Clear specific bit from DCM status register */
    switch( u8RegisterPosition )
    {
        case 0U:
        {
            DCM_GPR.DCMROD3.R = ( 1UL << u8BitPosition );
            break;
        }
        case 1U:
        {
            DCM_GPR.DCMROD4.R = ( 1UL << u8BitPosition );
            break;
        }
        case 2U:
        {
            DCM_GPR.DCMROD5.R = ( 1UL << u8BitPosition );
            break;
        }
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) || ( SAFETY_BASE_S32K3E == 1 ) \
   )
        case 3U:
        {
            DCM_GPR.DCMROD6.R = ( 1UL << u8BitPosition );
            break;
        }
        case 4U:
        {
            DCM_GPR.DCMROD7.R = ( 1UL << u8BitPosition );
            break;
        }
#if( SAFETY_BASE_S32K3E == 0 )
        case 5U:
        {
            DCM_GPR.DCMROD8.R = ( 1UL << u8BitPosition );
            break;
        }
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
        case 6U:
        {
            DCM_GPR.DCMROD9.R = ( 1UL << u8BitPosition );
            break;
        }
#endif
#endif
        default:
        {
            /* Do nothing */
            break;
        }
    }

    return nReturnValue;
}

/**
* @brief      Clear NCF@@s faults function
* @details    Function shall clear all error flags for a specified NCF fault
*
* @param[in]  nFaultId   The ID of the NCF fault that shall be cleared
*
* @return     Std_ReturnType
* @retval           E_OK      Fault was cleared successfully
*
*/
Std_ReturnType eMcem_Dcm_ClearNCFFaults( eMcem_FaultType nFaultId )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_OK;

    /* Clear all DCM flags related to NCF fault */
    DCM_GPR.DCMROD3.R = au32NCFDCMMask[( nFaultId * DCM_FAULT_REGISTER_COUNT )];
    DCM_GPR.DCMROD4.R = au32NCFDCMMask[( ( nFaultId * DCM_FAULT_REGISTER_COUNT ) + 1U )];
    DCM_GPR.DCMROD5.R = au32NCFDCMMask[( ( nFaultId * DCM_FAULT_REGISTER_COUNT ) + 2U )];
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) || ( SAFETY_BASE_S32K3E == 1 ) \
   )
    DCM_GPR.DCMROD6.R = au32NCFDCMMask[( ( nFaultId * DCM_FAULT_REGISTER_COUNT ) + 3U )];
    DCM_GPR.DCMROD7.R = au32NCFDCMMask[( ( nFaultId * DCM_FAULT_REGISTER_COUNT ) + 4U )];
#if( SAFETY_BASE_S32K3E == 0 )
    DCM_GPR.DCMROD8.R = au32NCFDCMMask[( ( nFaultId * DCM_FAULT_REGISTER_COUNT ) + 5U )];
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
    DCM_GPR.DCMROD9.R = au32NCFDCMMask[( ( nFaultId * DCM_FAULT_REGISTER_COUNT ) + 6U )];
#endif
#endif

    /* Clear all DCM flags related to NCF fault from the helper structure */
    au32InjectedFaults[0] &= ~( au32NCFDCMMask[( nFaultId * DCM_FAULT_REGISTER_COUNT )] );
    au32InjectedFaults[1] &= ~( au32NCFDCMMask[( ( nFaultId * DCM_FAULT_REGISTER_COUNT ) + 1U )] );
    au32InjectedFaults[2] &= ~( au32NCFDCMMask[( ( nFaultId * DCM_FAULT_REGISTER_COUNT ) + 2U )] );
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) || ( SAFETY_BASE_S32K3E == 1 ) \
   )
    au32InjectedFaults[3] &= ~( au32NCFDCMMask[( ( nFaultId * DCM_FAULT_REGISTER_COUNT ) + 3U )] );
    au32InjectedFaults[4] &= ~( au32NCFDCMMask[( ( nFaultId * DCM_FAULT_REGISTER_COUNT ) + 4U )] );
#if( SAFETY_BASE_S32K3E == 0 )
    au32InjectedFaults[5] &= ~( au32NCFDCMMask[( ( nFaultId * DCM_FAULT_REGISTER_COUNT ) + 5U )] );
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
    au32InjectedFaults[6] &= ~( au32NCFDCMMask[( ( nFaultId * DCM_FAULT_REGISTER_COUNT ) + 6U )] );
#endif
#endif

    return nReturnValue;
}

/**
* @brief      Inject fault function
* @details    Inject the fault in the DCM
*
* @param[in]  nFaultId   ID of the fault that shall be injected
*
* @return     void
*
*/
void eMcem_Dcm_InjectFault( eMcem_FaultType nFaultId )
{
    uint8 u8RegisterPosition = (uint8)( nFaultId >> 5U );
    uint8 u8BitPosition      = (uint8)( nFaultId & 31U );

    /* Check if DCM fault is enabled in configuration */
    if( ( eMcem_pConfigPtr->DcmConfig->Fault_Dcm_E[u8RegisterPosition] & ( 1UL << u8BitPosition ) ) > 0U )
    {
        /* Set specific bit related to DCM fault in the helper structure */
        au32InjectedFaults[u8RegisterPosition] |= ( 1UL << u8BitPosition );
    }
}

/**
* @brief      Assert FCCU software fault.
* @details    Set SW_NCF bit to trigger software fault into FCCU.
*
* @param[in]  u8SwFaultId    ID of the SW fault that shall be asserted.
*
* @return     void
*
*/
void eMcem_Dcm_AssertSWFault( uint8 u8SwFaultId )
{
    DCM_GPR.DCMRWF1.R |= ( 4UL << u8SwFaultId );
}

/**
* @brief      Deassert FCCU software fault.
* @details    Clear SW_NCF bit to stop the triggering of software fault into FCCU.
*
* @param[in]  u8SwFaultId    ID of the SW fault that shall be deasserted.
*
* @return     void
*
*/
void eMcem_Dcm_DeassertSWFault( uint8 u8SwFaultId )
{
    DCM_GPR.DCMRWF1.R &= ~( 4UL << u8SwFaultId );
}

#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */
