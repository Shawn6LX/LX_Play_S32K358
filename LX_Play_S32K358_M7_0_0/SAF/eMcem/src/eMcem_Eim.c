/**
*   @file    eMcem_Eim.c
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - EIM IP source.
*   @details This file implements EIM IP functions for eMcem module.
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
*   Copyright 2020, 2023-2025 NXP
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
#include "eMcem_Eim_Types.h"
#include "eMcem_Eim.h"
#include "eMcem_Cfg.h"
#include "eMcem_ExtDiagApi.h"

/* RTD BaseNXP dependency - used for data sync barrier */
#include "Mcal.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_EIM_SW_MAJOR_VERSION_C               1
#define EMCEM_EIM_SW_MINOR_VERSION_C               0
#define EMCEM_EIM_SW_PATCH_VERSION_C               6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_EIM_SW_MAJOR_VERSION_C != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_EIM_SW_MINOR_VERSION_C != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_EIM_SW_PATCH_VERSION_C != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_Eim.c and S32_SPD version are different"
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
#define EMCEM_START_SEC_CODE
#include "eMcem_MemMap.h"

static Std_ReturnType eMcem_Eim_SetMaskBit( const eMcem_Eim_DescriptorType *pDescriptor, eMcem_FaultType nChannelId, uint16 u16BitPos, eMcem_Eim_ChannelCfgType *pChannelCfg );

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/
/**
* @brief      Prepares injection data
* @details    Function prepares injection data. The bit position decides if the injected bit would be into DATA_MASK or CHKBIT_MASK
*
* @param[in]       pDescriptor     EIM descriptor
* @param[in]       nChannelId      ID of the EIM channel, where to set the error injection bit
* @param[in]       u16BitPos       Bit position within EIM channel to be set
* @param[in/out]   pChannelCfg     EIM error injection pattern
*
* @return          Std_ReturnType
* @retval               E_OK      Descriptor has been successfully set.
* @retval               E_NOT_OK  Descriptor has not been set.
*
*/
static Std_ReturnType eMcem_Eim_SetMaskBit( const eMcem_Eim_DescriptorType *pDescriptor, eMcem_FaultType nChannelId, uint16 u16BitPos, eMcem_Eim_ChannelCfgType *pChannelCfg )
{
    uint32 u32Tmp;
    uint32 u32DataMaskWidth;
    uint32 u32ChkBitMaskWidth;
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    /* Get DataMask channel bit width */
    u32DataMaskWidth = pDescriptor->au16ChannelDataMask[nChannelId];

    /* Fault to be injected using DATA_MASK */
    if( u16BitPos < u32DataMaskWidth )
    {
        /**
         * Fault to be injected using DATA_MASK
         * Calculate DWORD register index to be used. Higher index values are located in the
         * lower DWORD indexes, e.g.
         *
         * u16BitPos: 127           *..................................................
         * DATA_MASK: 128 bits     |MSB......LSB|MSB......LSB|MSB......LSB|MSB......LSB|
         *                               W1           W2           W3           W4
         */
        u32Tmp = ( ( u32DataMaskWidth + 31UL ) >> 5U ) - ( (uint32)u16BitPos >> 5U );
        pChannelCfg->EICHD_WORD[u32Tmp] |= ( 1UL << ( u16BitPos & 0x1FUL ) );

        nReturnValue = (Std_ReturnType)E_OK;
    }
    /* Fault to be injected using CHKBIT_MASK, which is always WORD0 */
    else
    {
        /* Get ChkBit channel bit width */
        u32ChkBitMaskWidth = pDescriptor->au8ChannelChkBitMask[nChannelId];
        u32Tmp = u16BitPos - u32DataMaskWidth;
        if( u32Tmp < u32ChkBitMaskWidth )
        {
            /* The mask is left aligned to WORD0's MSB */
            pChannelCfg->EICHD_WORD[0U] |= ( ( 1UL << ( 32UL - u32ChkBitMaskWidth ) ) << ( u32Tmp & 0x1FUL ) );

            nReturnValue = (Std_ReturnType)E_OK;
        }
    }

    return nReturnValue;
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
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
Std_ReturnType eMcem_Eim_SetupInjectionChannel( eMcem_FaultType nChannelId, uint16 u16BitPos1, uint16 u16BitPos2 )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    /* Get EIM instance and EIM channel from nChannelId */
    uint16 u16EimId = nChannelId >> 5U;
    uint16 u16EimChannel = nChannelId & 31U;

    /* Retrieve EIM instance pointer */
    const eMcem_Eim_DescriptorType *pDescriptor = &eMcem_Eim_arrDescriptors[u16EimId];
    eMcem_Eim_TagType *pEim = pDescriptor->pEim;
    eMcem_Eim_ChannelCfgType channelCfg = { 0 };

    uint32 u32RegCount;
    uint32 u32i;

    /* If the first bit is valid, prepare its descriptor mask */
    if( u16BitPos1 < EMCEM_EIM_BIT_NOT_VALID )
    {
        nReturnValue = eMcem_Eim_SetMaskBit( pDescriptor, u16EimChannel, u16BitPos1, &channelCfg );
    }
    EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, (uint32)u16BitPos1 )

    /* If the second bit is valid, prepare its descriptor mask */
    if( u16BitPos2 < EMCEM_EIM_BIT_NOT_VALID )
    {
        if( ( (Std_ReturnType)E_OK == eMcem_Eim_SetMaskBit( pDescriptor, u16EimChannel, u16BitPos2, &channelCfg ) ) &&
            ( (Std_ReturnType)E_NOT_OK == nReturnValue )
          )
        {
            nReturnValue = (Std_ReturnType)E_OK;
        }
    }
    EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, (uint32)u16BitPos2 )

    /* Check if injected bits were in proper range before applying the calculated descriptors */
    if( (Std_ReturnType)E_OK == nReturnValue )
    {
        /* Enter critical section of the EIM */
        eMcem_Eim_LockResource( u16EimId );
        /* Write CHKBIT_MASK to the WORD0 register of the EIM channel */
        if( pDescriptor->au8ChannelChkBitMask[u16EimChannel] > 0U )
        {
            pEim->EICHD[u16EimChannel].WORD[0] = channelCfg.EICHD_WORD[0];
        }

        /* Write DATA_MASK to the WORD registers of the EIM channel */
        u32RegCount = ( pDescriptor->au16ChannelDataMask[u16EimChannel] + 31UL ) >> 5U;
        for( u32i = 1UL; u32i <= u32RegCount; u32i++ )
        {
            pEim->EICHD[u16EimChannel].WORD[u32i] = channelCfg.EICHD_WORD[u32i];
        }
        /* Exit critical section of the EIM */
        eMcem_Eim_UnlockResource( u16EimId );
    }

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_EIM_SETUP_INJECTION_CHANNEL, 0U )

    return nReturnValue;
}

/**
* @brief      Enabling of fault injection
* @details    Function enabling fault injection for specified channel. Also enables global error injection bit
*
* @param[in]  nChannelId     ID of the EIM channel, where to set the error injection bit
*
* @return     void
*
*/
void eMcem_Eim_InjectFault( eMcem_FaultType nChannelId )
{
    /* Get EIM instance and EIM channel from nChannelId */
    uint16 u16EimId = nChannelId >> 5U;
    uint16 u16EimChannel = nChannelId & 31U;
    uint32 u32Tmp = 0UL;

    /* Retrieve EIM instance pointer */
    eMcem_Eim_TagType *pEim = eMcem_Eim_arrDescriptors[u16EimId].pEim;
    /* Enter critical section of the EIM */
    eMcem_Eim_LockResource( u16EimId );
    /* Enable injection for specific EIM channel */
    pEim->EICHEN.R |= (uint32)( EMCEM_EIM_ERROR_INJECTION_BIT >> u16EimChannel );
    /* Enable global error injection bt */
    pEim->EIMCR.R = 1UL;

    /* Do a readback and data synchronization barrier to ensure that memory accesses before the DSB have completed. */
    u32Tmp = pEim->EIMCR.R;
    (void)u32Tmp;
    MCAL_DATA_SYNC_BARRIER();

    /* Exit critical section of the EIM */
    eMcem_Eim_UnlockResource( u16EimId );
}

/**
* @brief      Disabling of fault injection
* @details    Function disabling fault injection for specified channel. Also disables global error injection bit if no channel is being injected into
*
* @param[in]  nChannelId     ID of the EIM channel, where to clear the error injection bit
*
* @return     void
*
*/
void eMcem_Eim_ClearFault( eMcem_FaultType nChannelId )
{
    /* Get EIM instance and EIM channel from nChannelId */
    uint16 u16EimId = nChannelId >> 5U;
    uint16 u16EimChannel = nChannelId & 31U;
    uint32 u32Tmp = 0UL;

    /* Retrieve EIM instance pointer */
    eMcem_Eim_TagType *pEim = eMcem_Eim_arrDescriptors[u16EimId].pEim;

    /* Enter critical section of the EIM */
    eMcem_Eim_LockResource( u16EimId );
    /* Disable injection for specific EIM channel */
    pEim->EICHEN.R &= ~( EMCEM_EIM_ERROR_INJECTION_BIT >> u16EimChannel );
    /* If there is no EIM channel enabled left. Disable global error injection bt */
    if( 0UL == pEim->EICHEN.R )
    {
        pEim->EIMCR.R = 0UL;

        /* Do a readback and data synchronization barrier to ensure that memory accesses before the DSB have completed. */
        u32Tmp = pEim->EIMCR.R;
        (void)u32Tmp;
        MCAL_DATA_SYNC_BARRIER();
    }
    /* Exit critical section of the EIM */
    eMcem_Eim_UnlockResource( u16EimId );
}

/**
 * @brief Get exclusive access to the EIM instance
 *
 * @param[in]   u16EimId     Index of the EIM instance
 *
 * @return None
 */
void eMcem_Eim_LockResource( uint16 u16EimId )
{
    eMcem_Eim_arrDescriptors[u16EimId].pfLock();
}

/**
 * @brief Release exclusive access to the EIM instance
 *
 * @param[in]   u16EimId     Index of the EIM instance
 *
 * @return None
 */
void eMcem_Eim_UnlockResource( uint16 u16EimId )
{
    eMcem_Eim_arrDescriptors[u16EimId].pfUnlock();
}

#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

#ifdef __cplusplus
}
#endif


/** @} */
