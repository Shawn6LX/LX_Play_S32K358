/**
*   @file    eMcem_Erm.c
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - ERM IP source.
*   @details This file implements ERM IP functions for eMcem module.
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
#include "eMcem_Types_Ext.h"
#include "eMcem_Lib_Ext.h"
#include "eMcem_Erm.h"
#include "SafetyBase.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_ERM_SW_MAJOR_VERSION_C               1
#define EMCEM_ERM_SW_MINOR_VERSION_C               0
#define EMCEM_ERM_SW_PATCH_VERSION_C               6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_ERM_SW_MAJOR_VERSION_C != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_ERM_SW_MINOR_VERSION_C != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_ERM_SW_PATCH_VERSION_C != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_Erm.c and S32_SPD version are different"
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
#if (SAFETY_BASE_S32K3E)
#define EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
#include "eMcem_MemMap.h"

const eMcem_Erm_ConfigType *eMcem_Erm_pCurrentConfigPtr;

#define EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
#include "eMcem_MemMap.h"
#endif

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
#define EMCEM_START_SEC_CODE
#include "eMcem_MemMap.h"

static boolean eMcem_Erm_IsSCStatusProvided( eMcem_ChannelType nChannelId );

static boolean eMcem_Erm_IsNCStatusProvided( eMcem_ChannelType nChannelId );


/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/
/**
* @brief      Get the correctable error status provided info
* @details    Function checks if the correctable error status information is provided or not
*
* @param[in]  nChannelId     ID of ERM channel
*
* @return     boolean
* @retval           TRUE        Information is provided
* @retval           FALSE       Information is not provided
*
*/
static boolean eMcem_Erm_IsSCStatusProvided( eMcem_ChannelType nChannelId )
{
    return (boolean)( ( ( au32SCStatusProvidedMask[nChannelId >> 5U] & ( 1UL << ( nChannelId % 32U ) ) ) > 0UL ) ? TRUE : FALSE );
}

/**
* @brief      Get the non-correctable error status provided info
* @details    Function checks if the non-correctable error status information is provided or not
*
* @param[in]  nChannelId     ID of ERM channel
*
* @return     boolean
* @retval           TRUE        Information is provided
* @retval           FALSE       Information is not provided
*
*/
static boolean eMcem_Erm_IsNCStatusProvided( eMcem_ChannelType nChannelId )
{
    return (boolean)( ( ( au32NCStatusProvidedMask[nChannelId >> 5U] & ( 1UL << ( nChannelId % 32U ) ) ) > 0UL ) ? TRUE : FALSE );
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
/**
* @brief      Get the error address provided info
* @details    Function checks if the error address information is provided or not
*
* @param[in]  nChannelId     ID of ERM channel
*
* @return     boolean
* @retval           TRUE        Information is provided
* @retval           FALSE       Information is not provided
*
*/
boolean eMcem_Erm_IsAddrProvided( eMcem_ChannelType nChannelId )
{
    return (boolean)( ( ( au32AddrProvidedMask[nChannelId >> 5U] & ( 1UL << ( nChannelId % 32U ) ) ) > 0UL ) ? TRUE : FALSE );
}

/**
* @brief      Get the error syndrome provided info
* @details    Function checks if the error syndrome information is provided or not
*
* @param[in]  nChannelId     ID of ERM channel
*
* @return     boolean
* @retval           TRUE        Information is provided
* @retval           FALSE       Information is not provided
*
*/
boolean eMcem_Erm_IsSynProvided( eMcem_ChannelType nChannelId )
{
    return (boolean)( ( ( au32SynProvidedMask[nChannelId >> 5U] & ( 1UL << ( nChannelId % 32U ) ) ) > 0UL ) ? TRUE : FALSE );
}

/**
* @brief      Get the instance ID and channel ID
* @details    Function gets instance and channel IDs from provided global channel ID
*
* @param[in]  nChannelId            Global ID of ERM channel
* @param[out] u32InstanceId         ID of ERM instance to which the channel belongs
* @param[out] u32InstanceChannelId  Local ID of ERM channel (within the instance)
*
* @return     void
*
*/
void eMcem_Erm_GetInstanceAndChannel( eMcem_ChannelType nChannelId, uint32 *pu32InstanceId, uint32 *pu32InstanceChannelId )
{
    uint32 u32i;
    *pu32InstanceId = 0UL;
    *pu32InstanceChannelId = 0UL;

    /* Get instance ID and instance channel ID (ID within instance) */
    for( u32i = 0UL; u32i < EMCEM_ERM_INSTANCE_COUNT; u32i++ )
    {
        *pu32InstanceChannelId += au8ChannelsPerInstance[u32i];
        if( *pu32InstanceChannelId > nChannelId )
        {
            *pu32InstanceId = u32i;
            *pu32InstanceChannelId = nChannelId - ( *pu32InstanceChannelId - au8ChannelsPerInstance[u32i] );
            break;
        }
    }
}

/**
* @brief      Initialize the ERM
* @details    Function clears all error status flags and sets control registers (if FCCU faults are configured)
*
* @param[in]  pConfigPtr      Configuration pointer referring to the configuration structure.
*
* @return     void
*
*/
void eMcem_Erm_Init( const eMcem_ConfigType *pConfigPtr )
{
    uint32 u32i;
    uint8 u8j;
    uint8 u8RegCount;
    sBase_PointerSizeType addr;
#if (SAFETY_BASE_S32K3E)
    eMcem_Erm_pCurrentConfigPtr = pConfigPtr->ErmConfig;
#else
    /* Prevent unused variable warning */
    (void)pConfigPtr;
#endif

    /* Go through instances */
    for( u32i = 0UL; u32i < EMCEM_ERM_INSTANCE_COUNT; u32i++ )
    {

        /* Clear status registers */
        /* Get registers count for specific ERM instance */
        u8RegCount = ( au8ChannelsPerInstance[u32i] > 0U ) ? ( ( ( au8ChannelsPerInstance[u32i] - 1U ) / 8U ) + 1U ) : 0U;

        /* Go through ERM Status registers */
        for( u8j = 0U; u8j < u8RegCount; u8j++ )
        {
            /* Get register address by providing base address and register idx */
            addr = ERM_SR_ADDR32( au32InstanceBaseAddr[u32i], u8j );

            /* Clear the status register */
            SAFETYBASE_REG_WRITE32( addr, ERM_SR_CLEAR_VAL_U32 );
        }

#if (SAFETY_BASE_S32K3E)
        /* Go through ERM Configuration registers */
        for( u8j = 0U; u8j < u8RegCount; u8j++ )
        {
            /* Get register address by providing base address and register idx */
            addr = ERM_CR_ADDR32( au32InstanceBaseAddr[u32i], u8j );

            /* Clear the status register */
            SAFETYBASE_REG_WRITE32( addr, pConfigPtr->ErmConfig->au32FaultErmCR[(uint8)( EMCEM_ERM_CR_REGISTER_COUNT * u32i ) + u8j]);
        }
#endif

    }
}

/**
* @brief      Return last error type
* @details    Function gets type of last error and stores it to the info structure
*
* @param[in]  nChannelId             Global ID of ERM channel
* @param[in]  u32InstanceId          ID of ERM instance to which the channel belongs
* @param[in]  u32InstanceChannelId   Local ID of ERM channel (within the instance)
* @param[out] pInfo                  Structure with type, address, and syndrome of the last memory error
*
* @return     Std_ReturnType
* @retval           E_OK      No error occurred
* @retval           E_NOT_OK  An error occurred (correctable, non-correctable or both flags are set)
*
*/
Std_ReturnType eMcem_Erm_GetErrType( eMcem_ChannelType nChannelId, uint32 u32InstanceId, uint32 u32InstanceChannelId, eMcem_MemErrInfoType *pInfo )
{
    sBase_PointerSizeType addr;
    uint32 u32Status;
    uint32 u32StatusMask;
    uint32 u32Shift;
    Std_ReturnType nReturnValue = (Std_ReturnType)E_OK;
    /* Enter critical section of the ERM */
    eMcem_Erm_LockResource();
    /* Get register address by providing base address and register idx */
    addr = ERM_SR_ADDR32( au32InstanceBaseAddr[u32InstanceId], ( u32InstanceChannelId >> 3UL ) );

    /* Get status register */
    u32Status = SAFETYBASE_REG_READ32( addr );
    /* Exit critical section of the ERM */
    eMcem_Erm_UnlockResource();
    /* Create status available mask */
    u32StatusMask = (uint32)eMcem_Erm_IsNCStatusProvided( nChannelId ) | ( (uint32)eMcem_Erm_IsSCStatusProvided( nChannelId ) << 1UL );

    /* Calculate bit shift to get specific channel status bits from status register */
    u32Shift = ( ( 7UL - ( u32InstanceChannelId & 7UL ) ) << 2UL ) + 2UL;
    u32Status = ( u32Status >> u32Shift ) & u32StatusMask;

    /* Check if an error occurred */
    if( u32Status > 0UL )
    {
        pInfo->errType = (eMcem_MemErrType)u32Status;
        nReturnValue = (Std_ReturnType)E_NOT_OK;
    }

    return nReturnValue;
}

/**
* @brief      Clear last error type
* @details    Function checks if last error status flag has not changed and clears it if so
*
* @param[in]  u32InstanceId          ID of ERM instance to which the channel belongs
* @param[in]  u32InstanceChannelId   Local ID of ERM channel (within the instance)
* @param[out] pInfo                  Structure with type, address, and syndrome of the last memory error
*
* @return     void
*
*/
void eMcem_Erm_ClrErrType( uint32 u32InstanceId, uint32 u32InstanceChannelId, eMcem_MemErrInfoType *pInfo )
{
    sBase_PointerSizeType addr;
    uint32 u32Status;
    uint32 u32Shift;

    /* Get register address by providing base address and register idx */
    addr = ERM_SR_ADDR32( au32InstanceBaseAddr[u32InstanceId], ( u32InstanceChannelId >> 3UL ) );
    /* Enter critical section of the ERM */
    eMcem_Erm_LockResource();
    /* Get status register */
    u32Status = SAFETYBASE_REG_READ32( addr );

    /* Calculate bit shift to get specific channel status bits from status register */
    u32Shift = ( ( 7UL - ( u32InstanceChannelId & 7UL ) ) << 2UL ) + 2UL;
    u32Status = ( u32Status >> u32Shift ) & 3UL;

    /* Add newly read status to the old one.
     * The status flags could have changed during the error info retrieval so adding of the new value to the previously
     * retrieved one is a way to preserve the information that the error happened, even though it can be unclear
     * which one is the last (corr or non-corr). Thus the new retrieval of address and syndrome is not being done. */
    u32Status |= (uint32)pInfo->errType;
    pInfo->errType = (eMcem_MemErrType)u32Status;

    /* Clear the status flags */
    SAFETYBASE_REG_WRITE32( addr, ( u32Status << u32Shift ) );
    /* Exit critical section of the ERM */
    eMcem_Erm_UnlockResource();
}

/**
* @brief      Return last error address
* @details    Function gets address of last error and stores it to the info structure
*
* @param[in]  u32InstanceId          ID of ERM instance to which the channel belongs
* @param[in]  u32InstanceChannelId   Local ID of ERM channel (within the instance)
* @param[out] pInfo                  Structure with type, address, and syndrome of the last memory error
*
* @return     void
*
*/
void eMcem_Erm_GetErrAddr( uint32 u32InstanceId, uint32 u32InstanceChannelId, eMcem_MemErrInfoType *pInfo )
{
#if( SAFETY_BASE_S32K389 == 1 )
    uint8 u8Idx;
#endif
    sBase_PointerSizeType addr;
    /* Enter critical section of the ERM */
    eMcem_Erm_LockResource();
    /* Get register address by providing base address and register idx */
    addr = ERM_EAR_ADDR32( au32InstanceBaseAddr[u32InstanceId], ( u32InstanceChannelId ) );

    /* Read error address */
    pInfo->errAddrRaw = SAFETYBASE_REG_READ32( addr );

    /* Exit critical section of the ERM */
    eMcem_Erm_UnlockResource();

#if( SAFETY_BASE_S32K389 == 1 )
    /* Perfom ERM address translation from Physical Address (reported by ERM) into System Logical Address */
    if( EMCEM_INSTANCE_ERM_1 == u32InstanceId )
    {
        switch( u32InstanceChannelId )
        {
            case EMCEM_ERM_FLASH_CTRL_PFC0_PORT_0 :
            {
                u8Idx = ( ( pInfo->errAddrRaw >> EMCEM_ERM_ADDR_TRANSLATION_SHIFT ) & EMCEM_ERM_ADDR_TRANSLATION_MASK );
                pInfo->errAddrRaw += au32AddrTransOffsetPfc0[u8Idx];
                break;
            }
            case EMCEM_ERM_FLASH_CTRL_PFC0_PORT_1 :
            {
                u8Idx = ( ( pInfo->errAddrRaw >> EMCEM_ERM_ADDR_TRANSLATION_SHIFT ) & EMCEM_ERM_ADDR_TRANSLATION_MASK );
                pInfo->errAddrRaw += au32AddrTransOffsetPfc0[u8Idx];
                break;
            }
            case EMCEM_ERM_FLASH_CTRL_PFC1_PORT_0 :
            {
                u8Idx = ( ( pInfo->errAddrRaw >> EMCEM_ERM_ADDR_TRANSLATION_SHIFT ) & EMCEM_ERM_ADDR_TRANSLATION_MASK );
                pInfo->errAddrRaw += au32AddrTransOffsetPfc1[u8Idx];
                break;
            }
            case EMCEM_ERM_FLASH_CTRL_PFC1_PORT_1 :
            {
                u8Idx = ( ( pInfo->errAddrRaw >> EMCEM_ERM_ADDR_TRANSLATION_SHIFT ) & EMCEM_ERM_ADDR_TRANSLATION_MASK );
                pInfo->errAddrRaw += au32AddrTransOffsetPfc1[u8Idx];
                break;
            }
            default :
            {
                /* Do nothing */
                break;
            }
        }
    }
#endif
}

/**
* @brief      Return last error ECC syndrome
* @details    Function gets ECC syndrome of last error and stores it to the info structure
*
* @param[in]  u32InstanceId          ID of ERM instance to which the channel belongs
* @param[in]  u32InstanceChannelId   Local ID of ERM channel (within the instance)
* @param[out] pInfo                  Structure with type, address, and syndrome of the last memory error
*
* @return     void
*
*/
void eMcem_Erm_GetErrSyndrome( uint32 u32InstanceId, uint32 u32InstanceChannelId, eMcem_MemErrInfoType *pInfo )
{
    sBase_PointerSizeType addr;

    /* Get register address by providing base address and register idx */
    addr = ERM_SYN_ADDR32( au32InstanceBaseAddr[u32InstanceId], ( u32InstanceChannelId ) );

    /* Read error syndrome */
    /* Enter critical section of the ERM */
    eMcem_Erm_LockResource();
    pInfo->u8ErrSyndrome = (uint8)( SAFETYBASE_REG_READ32( addr ) >> 24UL );
    /* Exit critical section of the ERM */
    eMcem_Erm_UnlockResource();
}

/**
* @brief      Get the correctable error count
* @details    Function gets number of correctable errors of ERM channel
*
* @param[in]  nChannelId      Global ID of ERM channel
*
* @return     Number of correctable errors
*
*/
uint8 eMcem_Erm_GetCorrErrCnt( eMcem_ChannelType nChannelId )
{
    uint32 u32InstanceId;
    uint32 u32InstanceChannelId;
    sBase_PointerSizeType addr;
    uint8 u8ErrorCount = 0U;

    /* If the info is provided */
    if( (boolean)TRUE == eMcem_Erm_IsSCStatusProvided( nChannelId ) )
    {
        /* Get instance ID and instance channel ID (ID within instance) */
        eMcem_Erm_GetInstanceAndChannel( nChannelId, &u32InstanceId, &u32InstanceChannelId );

        /* Get address by providing base address and register idx */
        addr = ERM_CORR_ERR_CNT_ADDR32( au32InstanceBaseAddr[u32InstanceId], ( u32InstanceChannelId ) );
        /* Enter critical section of the ERM */
        eMcem_Erm_LockResource();
        u8ErrorCount = (uint8)SAFETYBASE_REG_READ32( addr );
        /* Exit critical section of the ERM */
        eMcem_Erm_UnlockResource();
    }

    return u8ErrorCount;
}

/**
* @brief      Clear correctable error count
* @details    Function clears the correctable error counter of ERM channel
*
* @param[in]  nChannelId      Global ID of ERM channel
*
* @return     void
*
*/
void eMcem_Erm_ClrCorrErrCnt( eMcem_ChannelType nChannelId )
{
    uint32 u32InstanceId;
    uint32 u32InstanceChannelId;
    sBase_PointerSizeType addr;

    /* If the info is provided */
    if( (boolean)TRUE == eMcem_Erm_IsSCStatusProvided( nChannelId ) )
    {
        /* Get instance ID and instance channel ID (ID within instance) */
        eMcem_Erm_GetInstanceAndChannel( nChannelId, &u32InstanceId, &u32InstanceChannelId );

        /* Get address by providing base address and register idx */
        addr = ERM_CORR_ERR_CNT_ADDR32( au32InstanceBaseAddr[u32InstanceId], ( u32InstanceChannelId ) );

        SAFETYBASE_REG_WRITE32( addr, 0UL );
    }
}
/**
* @brief      Correct correctable error
* @details    Function corrects (reads and writes the value) the correctable error of ERM channel
*
* @param[in]  u32Addr    The address at which the error should be corrected
*
* @return     void
*
*/
void eMcem_Erm_CorrectCorrErr( uint32 u32Addr )
{
    uint32 u32Value;
    /* Enter critical section of the ERM */
    eMcem_Erm_LockResource();
    /* Read value specified by error address */
    u32Value = SAFETYBASE_REG_READ32( (sBase_PointerSizeType)u32Addr );

    /* Write value back */
    SAFETYBASE_REG_WRITE32( (sBase_PointerSizeType)u32Addr, u32Value );
    /* Exit critical section of the ERM */
    eMcem_Erm_UnlockResource();
}

/**
 * @brief This function acquires exclusive access to the ERM resource
 */
void eMcem_Erm_LockResource(void)
{
    SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_16();
}

/**
 * @brief This function releases exclusive access to the ERM resource
 */
void eMcem_Erm_UnlockResource(void)
{
    SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_16();
}

#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */
