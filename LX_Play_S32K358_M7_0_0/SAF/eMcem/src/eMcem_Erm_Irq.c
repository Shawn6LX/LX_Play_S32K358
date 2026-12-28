/**
*   @file    eMcem_Erm_Irq.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - ERM ISR Implementation
*   @details This file implements interrupt handlers for the ERM IP of the eMcem module.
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
*   Copyright 2023-2025 NXP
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
#include "eMcem.h"
#include "SafetyBase_StdRegMacros.h"
#include "SafetyBase.h"
#if( ( SAFETY_BASE_S32K364 == 1 ) || ( SAFETY_BASE_S32K366 == 1 ) || ( SAFETY_BASE_S32K374 == 1 ) || ( SAFETY_BASE_S32K376 == 1 ) || \
     ( SAFETY_BASE_S32K394 == 1 ) || ( SAFETY_BASE_S32K396 == 1 ) \
   )
#include "Mcal.h"
#endif
#include "eMcem_Erm.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_ERM_IRQ_SW_MAJOR_VERSION             1
#define EMCEM_ERM_IRQ_SW_MINOR_VERSION             0
#define EMCEM_ERM_IRQ_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_ERM_IRQ_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_ERM_IRQ_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_ERM_IRQ_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_Erm_Irq.h and S32_SPD version are different"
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


/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/


/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
#if( ( SAFETY_BASE_S32K364 == 1 ) || ( SAFETY_BASE_S32K366 == 1 ) || ( SAFETY_BASE_S32K374 == 1 ) || ( SAFETY_BASE_S32K376 == 1 ) || \
     ( SAFETY_BASE_S32K394 == 1 ) || ( SAFETY_BASE_S32K396 == 1 ) \
   )

#define EMCEM_START_SEC_CODE
#include "eMcem_MemMap.h"
ISR( ERM_FAULT_ISR );

/**
* @brief      Interrupt Service Routine for ERM Fault
* @details    Function collects information about selected ERM errors, and calls given errorNotifyISR function with collected errors
*
* @implements DD_eMcem_ERM_FAULT_ISR
*/
ISR( ERM_FAULT_ISR )
{
    uint8 u8i;
    eMcem_ChannelType nErrChan[EMCEM_ERM_IRQ_LIST_SIZE] = { 0U };
    eMcem_MemErrType statusErr = EMCEM_MEM_NO_ERR;
    uint8  u8ErrCnt = 0U;
    uint32 u32Shift;
    uint32 u32StatusReg;
    eMcem_ChannelType nChannelId;
    uint32 u32InstanceId;
    uint32 u32InstanceChannelId;
    sBase_PointerSizeType addr;
    eMcem_MemErrInfoType tmpMemErrType;

    /* Fault injection testing point */
    SBASE_FAULT_INJECTION_POINT( EMCEM_FIP_ERM_FAULT_ISR_0 );

    /* Tresos / DS Configuration parameters:
     * au32ERMChannelIrqList[EMCEM_ERM_CHANNEL_IRQ_LIST_SIZE] - specifies ERM Channel ID and information whther there is configured IRQ for it
     * EMCEM_ERM_CHANNEL_IRQ_LIST_SIZE                        - specifies au32ERMChannelIrqList size
     */
    if( EMCEM_S_UNINIT == eMcem_DriverState )
    {
        /* Clear all enabled flags for each ERM Channel */
        for( u8i = 0U; u8i < EMCEM_ERM_CHANNEL_COUNT; u8i++ )
        {
            /* Initialize Error Type before use */
            tmpMemErrType.errType = EMCEM_MEM_NO_ERR;

            /* For given ERM Channel get ERM instance and ERM instance relative channel ID */
            eMcem_Erm_GetInstanceAndChannel( (eMcem_ChannelType)u8i, &u32InstanceId, &u32InstanceChannelId );

            /* Clear enabled flags for given ERM Channel */
            (void)eMcem_Erm_GetErrType( (eMcem_ChannelType)u8i, u32InstanceId, u32InstanceChannelId, &tmpMemErrType );
            eMcem_Erm_ClrErrType( u32InstanceId, u32InstanceChannelId, &tmpMemErrType );
        }
    }
    else
    {
        /* Return, if there is no notification handler */
        if( eMcem_Erm_pCurrentConfigPtr->FaultErmNotification != NULL_PTR )
        {
            /* Two counters are used : u8i, u8ErrCnt.
            * u8i      - always increments to EMCEM_ERM_IRQ_LIST_SIZE
            * u8ErrCnt - counts all encountered Errors through enabled ERM Channels
            * */
            for( u8i = 0U; u8i < EMCEM_ERM_IRQ_LIST_SIZE; u8i++ )
            {
                /* Continue, only if selected ERM channel from Configured List is considered */
                if( (uint32)STD_OFF == eMcem_Erm_pCurrentConfigPtr->arrErmIrqList[u8i].u32IrqStatus )
                {
                    continue;
                }

                /* Get specific ERM channel ID from the Configured List */
                nChannelId = eMcem_Erm_pCurrentConfigPtr->arrErmIrqList[u8i].nChannelId;

                /* Get ERM instance and ERM instance relative channel ID */
                eMcem_Erm_GetInstanceAndChannel( nChannelId, &u32InstanceId, &u32InstanceChannelId );

                /* Get ERM Status register address by providing Instance base address and register idx */
                addr = ERM_SR_ADDR32( au32InstanceBaseAddr[u32InstanceId], ( u32InstanceChannelId >> 3UL ) );

                /* Get selected ERM Status register */
                u32StatusReg = SAFETYBASE_REG_READ32( addr );

                /* Calculate bit shift to get specific Status bits from ERM Status register */
                u32Shift     = ( ( 7UL - ( u32InstanceChannelId & 7UL ) ) << 2UL ) + 2UL;
                u32StatusReg = ( ( u32StatusReg >> u32Shift ) & EMCEM_ERM_ERROR_BIT_MASK );

                /* Get Errors for a given ERM Channel ID */
                statusErr = (eMcem_MemErrType)u32StatusReg;

                /* Store ERM channel ID and re-baseline error counter u8ErrCnt */
                if( statusErr != EMCEM_MEM_NO_ERR )
                {
                    nErrChan[u8ErrCnt] = nChannelId;
                    u8ErrCnt++;
                }
            }

            /* Call ERM Error Notification function */
            if( u8ErrCnt > 0U )
            {
                eMcem_Erm_pCurrentConfigPtr->FaultErmNotification( nErrChan, u8ErrCnt );
            }
        }
    }
}


#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

#endif /* S32K364, S32K366, S32K374, S32K376, S32K394, S32K396 */

#ifdef __cplusplus
}
#endif

/** @} */
