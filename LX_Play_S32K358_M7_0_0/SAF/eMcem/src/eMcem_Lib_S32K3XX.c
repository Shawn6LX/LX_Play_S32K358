/**
*   @file    eMcem_Lib_S32K3XX.c
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - IP wrapper specific source.
*   @details This file implements eMcem IP wrapper specific functions.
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
*   Copyright 2016, 2018-2025 NXP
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
#include "eMcem_Cfg.h"
#include "eMcem_Lib_Ext.h"
#include "eMcem_ExtDiagApi.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_LIB_S32K3XX_SW_MAJOR_VERSION_C               1
#define EMCEM_LIB_S32K3XX_SW_MINOR_VERSION_C               0
#define EMCEM_LIB_S32K3XX_SW_PATCH_VERSION_C               6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_LIB_S32K3XX_SW_MAJOR_VERSION_C != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_LIB_S32K3XX_SW_MINOR_VERSION_C != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_LIB_S32K3XX_SW_PATCH_VERSION_C != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_Lib_S32K3XX.c and S32_SPD version are different"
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

static void eMcem_ValidateSramChannels( eMcem_ChannelType nChannelId, eMcem_MemErrInfoType *pInfo );
static void eMcem_GetErrAddr( eMcem_ChannelType nChannelId, uint32 u32InstanceId, uint32 u32InstanceChannelId, eMcem_MemErrInfoType *pInfo );
static void eMcem_GetErrSyndrome( eMcem_ChannelType nChannelId, uint32 u32InstanceId, uint32 u32InstanceChannelId, eMcem_MemErrInfoType *pInfo );
static void eMcem_FillMemErrInfoAndClearFlag( eMcem_ChannelType nChannelId, uint32 u32InstanceId, uint32 u32InstanceChannelId, eMcem_MemErrInfoType *pInfo );

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/
/**
* @brief      Validate error address for given memory channel
* @details    SRAM channels address validation. Checks if channel is related to SRAM and validates its retrieved address if so.
*
* @param[in]  nChannelId      Global ID of ERM channel
* @param[in/out] pInfo        Structure with type, raw address data, validated address (if available), and syndrome of the last memory error
*
* @return     void
*
*/
static void eMcem_ValidateSramChannels( eMcem_ChannelType nChannelId, eMcem_MemErrInfoType *pInfo )
{
    /* SRAM address validation */
    /* If the SRAM0 channel is being processed, validate the address */
    if( EMCEM_ERM_SRAM0 == nChannelId )
    {
        /* Validate if the address is within proper range */
        if( ( pInfo->errAddrRaw >= EMCEM_SRAM0_START_ADDR ) && ( pInfo->errAddrRaw <= EMCEM_SRAM0_END_ADDR ) )
        {
            pInfo->errAddrValid = pInfo->errAddrRaw;
        }
    }
#if( ( SAFETY_BASE_S32K314 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || \
     ( SAFETY_BASE_S32K344 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || \
     ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K374 == 1 ) || ( SAFETY_BASE_S32K376 == 1 ) || ( SAFETY_BASE_S32K394 == 1 ) || \
     ( SAFETY_BASE_S32K396 == 1 ) || ( SAFETY_BASE_S32K364 == 1 ) || ( SAFETY_BASE_S32K366 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
   )
    /* If the SRAM1 channel is being processed, validate the address */
    else if( EMCEM_ERM_SRAM1 == nChannelId )
    {
        /* Validate if the address is within proper range */
        if( ( pInfo->errAddrRaw >= EMCEM_SRAM1_START_ADDR ) && ( pInfo->errAddrRaw <= EMCEM_SRAM1_END_ADDR ) )
        {
            pInfo->errAddrValid = pInfo->errAddrRaw;
        }
    }
#endif
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
   )
    /* If the SRAM2 channel is being processed, validate the address */
    else if( EMCEM_ERM_1_SRAM2 == nChannelId )
    {
        /* Validate if the address is within proper range */
        if( ( pInfo->errAddrRaw >= EMCEM_SRAM2_START_ADDR ) && ( pInfo->errAddrRaw <= EMCEM_SRAM2_END_ADDR ) )
        {
            pInfo->errAddrValid = pInfo->errAddrRaw;
        }
    }
#endif
#if( SAFETY_BASE_S32K389 == 1 )
    /* If the SRAM3 channel is being processed, validate the address */
    else if( EMCEM_ERM_SRAM3 == nChannelId )
    {
        /* Validate if the address is within proper range */
        if( ( pInfo->errAddrRaw >= EMCEM_SRAM3_START_ADDR ) && ( pInfo->errAddrRaw <= EMCEM_SRAM3_END_ADDR ) )
        {
            pInfo->errAddrValid = pInfo->errAddrRaw;
        }
    }
#endif
    else
    {
        /* Else block needed for MISRA. No more channels to test. No action needed here */
    }
}

/**
* @brief      Retrieve error address for given memory channel
* @details    Function checks if error address value is provided for given channel. Then it retrieves it and stores it into the pInfo structure.
*
* @param[in]  nChannelId             Global ID of ERM channel
* @param[in]  u32InstanceId          ID of ERM instance to which the channel belongs
* @param[in]  u32InstanceChannelId   Local ID of ERM channel (within the instance)
* @param[out] pInfo                  Structure with type, address, and syndrome of the last memory error
*
* @return     void
*
*/
static void eMcem_GetErrAddr( eMcem_ChannelType nChannelId, uint32 u32InstanceId, uint32 u32InstanceChannelId, eMcem_MemErrInfoType *pInfo )
{
    /* Check if info is provided and read the address if so */
    if( (boolean)TRUE == eMcem_Erm_IsAddrProvided( nChannelId ) )
    {
        eMcem_Erm_GetErrAddr( u32InstanceId, u32InstanceChannelId, pInfo );
#if( ( SAFETY_BASE_S32K314 == 1 ) || (SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K344 == 1 ) )
        /* size of SRAM0 is 160 KB, and therefore, to align addresses to the next power of 2, an address space of 256 KB is reserved for error reporting.
           So, subtract 18000h (256 KB-160 KB = 96 KB that corresponds to 18000h) from the reported address to get an absolute address is needed.*/
        if( EMCEM_ERM_SRAM1 == nChannelId )
        {
            pInfo->errAddrRaw -= EMCEM_SRAM1_ERR_ADDR_ALIGN_OFFSET;
        }
#endif
    }
}

/**
* @brief      Retrieve error syndrome for given memory channel
* @details    Function checks if error syndrome value is provided for given channel. Then it retrieves it and stores it into the pInfo structure.
*
* @param[in]  nChannelId             Global ID of ERM channel
* @param[in]  u32InstanceId          ID of ERM instance to which the channel belongs
* @param[in]  u32InstanceChannelId   Local ID of ERM channel (within the instance)
* @param[out] pInfo                  Structure with type, address, and syndrome of the last memory error
*
* @return     void
*
*/
static void eMcem_GetErrSyndrome( eMcem_ChannelType nChannelId, uint32 u32InstanceId, uint32 u32InstanceChannelId, eMcem_MemErrInfoType *pInfo )
{
    /* Check if syndrome info is provided and read it if so */
    if( (boolean)TRUE == eMcem_Erm_IsSynProvided( nChannelId ) )
    {
        eMcem_Erm_GetErrSyndrome( u32InstanceId, u32InstanceChannelId, pInfo );
    }
}

/**
 * @brief Fills in mem err structure and clear error status flag
 * @details Retrieves error address, error syndrome, validates address for given channel. Reread and clear error status flag.
 *
 * @param nChannelId            Global ID of ERM channel
 * @param u32InstanceId         Id of ERM instance
 * @param u32InstanceChannelId  Channel ID within given instance
 * @param pInfo                 Structure with type, raw address data, validated address (if available), and syndrome of the last memory error
 *
 * @return     void
 *
 */
static void eMcem_FillMemErrInfoAndClearFlag( eMcem_ChannelType nChannelId, uint32 u32InstanceId, uint32 u32InstanceChannelId, eMcem_MemErrInfoType *pInfo )
{
    /* Retrieve error address for given memory channel */
    eMcem_GetErrAddr( nChannelId, u32InstanceId, u32InstanceChannelId, pInfo );

    /* Retrieve error syndrome for given memory channel */
    eMcem_GetErrSyndrome( nChannelId, u32InstanceId, u32InstanceChannelId, pInfo );

    /* SRAM channels address validation. Checks if channel is related to SRAM and validates its retrieved address if so */
    eMcem_ValidateSramChannels( nChannelId, pInfo );

    /* Reread and clear error status flag */
    eMcem_Erm_ClrErrType( u32InstanceId, u32InstanceChannelId, pInfo );
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
/**
* @brief      Check if fault ID is valid
* @details    Function to check if fault ID is within range and if the fault is enabled
*
* @param[in]  nFaultId     The ID of the fault to be validated
*
* @return     boolean
*                   TRUE    Fault ID is valid (in range and enabled)
*                   FALSE   Fault ID is not valid (out of range or disabled)
*
* @pre        nFaultId is valid
*
*/
boolean eMcem_CheckValidFault_Int( eMcem_FaultType nFaultId )
{
    boolean bReturnValue = (boolean)FALSE;

    if( EMCEM_FAULT_IN_DCM_RANGE( nFaultId ) )
    {
        bReturnValue = (boolean)TRUE;
    }
    else if( EMCEM_FAULT_IN_EIM_RANGE( nFaultId ) )
    {
        bReturnValue = (boolean)TRUE;
    }
    else
    {
        /* No action needed */
        /* Log extended diagnostic data */
        EMCEM_DIAG_STORE_FAILURE_POINT( (Std_ReturnType)E_NOT_OK, EMCEM_FP_CHECK_FAULT_ID_INT, 0U );
        EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( (Std_ReturnType)E_NOT_OK, (uint32)nFaultId );
    }

    return bReturnValue;
}

/**
* @brief      FCCU init function
* @details    Function initializing FCCU using IPs config structures.
*
* @param[in,out] pConfigPtr   Pointer to driver configuration structure.
*
* @return     Std_ReturnType
* @retval           E_OK        Driver has been initialized correctly and checked using readback.
* @retval           E_NOT_OK    Driver has not been initialized correctly, readback failed.
*
*/
Std_ReturnType eMcem_Fccu_Init_Int( const eMcem_ConfigType *pConfigPtr )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;

    /* Init the FCCU */
    nReturnValue = eMcem_Fccu_Init( pConfigPtr->FccuConfig );

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_FCCU_INIT_INT, 0U );

    return nReturnValue;
}

/**
* @brief      Init function
* @details    Function initializing IPs using IPs config structures.
*
* @param[in,out] pConfigPtr   Pointer to driver configuration structure.
*
* @return     Std_ReturnType
* @retval           EMCEM_E_OK      DCM and ERM IPs were initialized correctly.
*
*/
Std_ReturnType eMcem_Init_Int( const eMcem_ConfigType *pConfigPtr )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_OK;

    /* Init the DCM */
    eMcem_Dcm_Init( pConfigPtr->DcmConfig->Fault_Dcm_E );

    /* Init the ERM */
    eMcem_Erm_Init( pConfigPtr );

    return nReturnValue;
}

/**
* @brief      Function to inject fake faults
* @details    Function is used to inject fake faults in order to test the reaction for each fault.
*
* @param[in]  nFaultId     The ID of the fault to be injected
*
* @return     Std_ReturnType
* @retval           E_OK               Fault has been injected.
* @retval           E_NOT_OK           Fault has not been injected.
*
* @pre        nFaultId is valid
*
*/
Std_ReturnType eMcem_InjectFault_Int( eMcem_FaultType nFaultId )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;
    eMcem_FaultType nNCFId = 0U;

    /* Check if faultId is in range */
    if( EMCEM_FAULT_IN_DCM_RANGE( nFaultId ) )
    {
        /* Inject fault */
        eMcem_Dcm_InjectFault( nFaultId );

        /* Get the FCCU NCF ID from DCM one */
        nNCFId = au8NCFIdList[nFaultId];

        /* Check if retrieved NCF fault is within fault range */
        if( nNCFId < EMCEM_FCCU_NCF_TOTAL_NUMBER )
        {
            /* Inject fake fault into FCCU */
            eMcem_Fccu_InjectFault( nNCFId );
        }

        nReturnValue = (Std_ReturnType)E_OK;
    }
    else if( EMCEM_FAULT_IN_EIM_RANGE( nFaultId ) )
    {
        /* Inject fault */
        eMcem_Eim_InjectFault( nFaultId - (uint16)DCM_NCF_TOTAL_NUMBER );

        nReturnValue = (Std_ReturnType)E_OK;
    }
    else
    {
        /* No action needed */
    }

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_INJECT_FAULT_INT, 0U );
    EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, (uint32)nFaultId );

    return nReturnValue;
}

/**
* @brief      Get errors function
* @details    Function gets the errors logged in the IPs and stores them into a container.
*
* @param[in,out] pErrorContainer  Error container where the errors shall be stored.
*
* @return     Std_ReturnType
* @retval           E_OK               No fault is pending.
* @retval           E_FAULT_DETECTED   There is at least one logged fault.
*
*/
Std_ReturnType eMcem_GetErrors_Int( eMcem_FaultContainerType *pErrorContainer )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_OK;

    /* Initialized temporary flag */
    uint32 u32FaultAccumulator = 0UL;

    /* Temporary container for FCCU faults */
    eMcem_FaultArrayContainerType u32FccuFaultsArray = {0UL};
    uint32 u32FccuFaults = 0UL;
    uint8 u8BitPosition = 0U;

    /* Retrieve FCCU faults for masking of DCM faults */
    /* These parameters are intentional. A generic FCCU IP function is used to retrieve FCCU status flags which are later
    used to tell if the FCCU fault group is reporting a fault or not (these are internal). The main source of fault
    information on this platform is DCM IP and retrieval of its fault flags have proper variables as parameters
    (these are returned to the application). */
    eMcem_Fccu_GetErrors( &u32FccuFaultsArray[0], &u32FccuFaults );

    /* Store DCM faults */
    eMcem_Dcm_GetErrors( &(pErrorContainer->au32Faults[0]), &u32FaultAccumulator );

    /* Error status has been retrieved properly */
    if( 0UL != u32FaultAccumulator )
    {
        /* Mask retrieved DCM faults with NCF ones (i.e. leave only DCM bits which have corresponding NCF fault bit active) */
        /* Go throug NCF bits */
        for( u8BitPosition = 0U; u8BitPosition < EMCEM_FCCU_NCF_TOTAL_NUMBER; u8BitPosition++ )
        {
            /* If NCF is not active, mask out the related DCM bits */
            if( 0UL == ( u32FccuFaults & ( 1UL << u8BitPosition ) ) )
            {
                pErrorContainer->au32Faults[0] &= ~( au32NCFDCMMask[( u8BitPosition * DCM_FAULT_REGISTER_COUNT )] );
                pErrorContainer->au32Faults[1] &= ~( au32NCFDCMMask[( ( u8BitPosition * DCM_FAULT_REGISTER_COUNT ) + 1U )] );
                pErrorContainer->au32Faults[2] &= ~( au32NCFDCMMask[( ( u8BitPosition * DCM_FAULT_REGISTER_COUNT ) + 2U )] );
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) || ( SAFETY_BASE_S32K3E == 1 ) \
   )
                pErrorContainer->au32Faults[3] &= ~( au32NCFDCMMask[( ( u8BitPosition * DCM_FAULT_REGISTER_COUNT ) + 3U )] );
                pErrorContainer->au32Faults[4] &= ~( au32NCFDCMMask[( ( u8BitPosition * DCM_FAULT_REGISTER_COUNT ) + 4U )] );
#if( SAFETY_BASE_S32K3E == 0 )
                pErrorContainer->au32Faults[5] &= ~( au32NCFDCMMask[( ( u8BitPosition * DCM_FAULT_REGISTER_COUNT ) + 5U )] );
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
                pErrorContainer->au32Faults[6] &= ~( au32NCFDCMMask[( ( u8BitPosition * DCM_FAULT_REGISTER_COUNT ) + 6U )] );
#endif
#endif
            }
        }

        /* At least one bit has been set */
        nReturnValue = (Std_ReturnType)E_FAULT_DETECTED;
    }
    /* Store the resulting status */
    pErrorContainer->nErrorStatus = nReturnValue;

    return nReturnValue;
}

/**
* @brief      Clear fault function
* @details    Function clears the specified DCM fault. If it is the last DCM fault from NCF group, the NCF flag is cleared as well.
*
* @param[in]  nFaultId        The ID of the fault that shall be cleared
*
* @return     Std_ReturnType
* @retval           E_OK      The fault has been successfully cleared
* @retval           E_NOT_OK  The fault has not been successfully cleared. Possible causes:
*                               - the fault ID is out of range
*                               - unable to clear NCF fault
*
* @pre        nFaultId is valid
*
*/
Std_ReturnType eMcem_ClearFaults_Int( eMcem_FaultType nFaultId )
{
    Std_ReturnType nReturnValue = (Std_ReturnType)E_NOT_OK;
    eMcem_FaultType nNCFId      = 0U;
    uint32 au32Faults[DCM_FAULT_REGISTER_COUNT];
    uint32 u32FaultAccumulator  = 0UL;

    if( EMCEM_FAULT_IN_DCM_RANGE( nFaultId ) )
    {
        /* Clear DCM flag */
        nReturnValue = eMcem_Dcm_ClearFault( nFaultId );

        /* Get the FCCU NCF ID from DCM one */
        nNCFId = au8NCFIdList[nFaultId];

        /* Check if retrieved NCF fault is within fault range */
        if( nNCFId < EMCEM_FCCU_NCF_TOTAL_NUMBER )
        {
            /* Get all DCM faults */
            eMcem_Dcm_GetErrors( au32Faults, &u32FaultAccumulator );

            /* No fault detected. Clear NCF */
            if( 0UL == u32FaultAccumulator )
            {
                nReturnValue = eMcem_Fccu_ClearFault( nNCFId );
            }
            /* At least one fault was detected. Leave only DCM faults related to current NCF */
            else
            {
                /* Accumulate all DCM bits related to the NCF which had DCM flag cleared */
                u32FaultAccumulator  = ( au32Faults[0] & au32NCFDCMMask[( nNCFId * DCM_FAULT_REGISTER_COUNT )] );
                u32FaultAccumulator |= ( au32Faults[1] & au32NCFDCMMask[( ( nNCFId * DCM_FAULT_REGISTER_COUNT ) + 1U )] );
                u32FaultAccumulator |= ( au32Faults[2] & au32NCFDCMMask[( ( nNCFId * DCM_FAULT_REGISTER_COUNT ) + 2U )] );
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) || ( SAFETY_BASE_S32K3E == 1 ) \
   )
                u32FaultAccumulator |= ( au32Faults[3] & au32NCFDCMMask[( ( nNCFId * DCM_FAULT_REGISTER_COUNT ) + 3U )] );
                u32FaultAccumulator |= ( au32Faults[4] & au32NCFDCMMask[( ( nNCFId * DCM_FAULT_REGISTER_COUNT ) + 4U )] );
#if( SAFETY_BASE_S32K3E == 0 )
                u32FaultAccumulator |= ( au32Faults[5] & au32NCFDCMMask[( ( nNCFId * DCM_FAULT_REGISTER_COUNT ) + 5U )] );
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
                u32FaultAccumulator |= ( au32Faults[6] & au32NCFDCMMask[( ( nNCFId * DCM_FAULT_REGISTER_COUNT ) + 6U )] );
#endif
#endif

                /* Check if all DCM bits for specific NCF are cleared */
                if( 0UL == u32FaultAccumulator )
                {
                    /* Clear NCF flag */
                    nReturnValue = eMcem_Fccu_ClearFault( nNCFId );
                }
            }
        }

        /* Log extended diagnostic data */
        EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_CLEAR_FAULTS_2_INT, 0U );
    }
    else if( EMCEM_FAULT_IN_EIM_RANGE( nFaultId ) )
    {
        eMcem_Eim_ClearFault( nFaultId - (uint16)DCM_NCF_TOTAL_NUMBER );

        nReturnValue = (Std_ReturnType)E_OK;
    }
    else
    {
        /* No action needed */
    }

    /* Log extended diagnostic data */
    EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_CLEAR_FAULTS_1_INT, 0U );
    EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, (uint32)nFaultId );

    return nReturnValue;
}

/**
* @brief      Get memory error info
* @details    Function retrieves the type, address and ECC syndrome of the last memory error. If available for any channel, provides
*             validated address (in defined address range), otherwise provides only raw data read from error address register.
*
* @param[in]  nChannelId      Global ID of ERM channel
* @param[out] pInfo           Structure with type, raw address data, validated address (if available), and syndrome of the last memory error
*
* @return     Std_ReturnType
* @retval           E_OK      No error occurred
* @retval           E_NOT_OK  An error occurred (correctable, non-correctable or both flags are set) or nChannelId out of range
*
*/
Std_ReturnType eMcem_GetMemErrInfo_Int( eMcem_ChannelType nChannelId, eMcem_MemErrInfoType *pInfo )
{
    uint32 u32InstanceId           = 0UL;
    uint32 u32InstanceChannelId    = 0UL;
    Std_ReturnType nReturnValue = (Std_ReturnType)E_OK;

    /* Clear info structure before filling it */
    pInfo->errAddrRaw = 0UL;
    pInfo->errAddrValid = 0UL;
    pInfo->u8ErrSyndrome = 0U;
    pInfo->errType = EMCEM_MEM_NO_ERR;

    /* Check if the channel is in ERM channels range */
    if( EMCEM_CHANNEL_IN_RANGE( nChannelId ) )
    {
        /* Get instance ID and instance channel ID (ID within instance) */
        eMcem_Erm_GetInstanceAndChannel( nChannelId, &u32InstanceId, &u32InstanceChannelId );

        /* Get error type */
        nReturnValue = eMcem_Erm_GetErrType( nChannelId, u32InstanceId, u32InstanceChannelId, pInfo );

        /* Error flag is set (correctable, non-correctable or both) */
        if( (Std_ReturnType)E_NOT_OK == nReturnValue )
        {
            /* Fill pInfo and clear error status flag */
            eMcem_FillMemErrInfoAndClearFlag( nChannelId, u32InstanceId, u32InstanceChannelId, pInfo );
        }
    }
    else
    {
        nReturnValue = (Std_ReturnType)E_NOT_OK;
        /* Log extended diagnostic data */
        EMCEM_DIAG_STORE_FAILURE_POINT( nReturnValue, EMCEM_FP_GET_MEM_ERR_INFO_INT, 0U )
        EMCEM_DIAG_STORE_FAILURE_POINT_REGISTER_DATA( nReturnValue, (uint32)nChannelId )
    }

    return nReturnValue;
}

/**
* @brief      Configuration lock function
* @details    Function used to transiently lock the configuration
*
* @return     void
*
*/
void eMcem_TransientlyLockConfiguration_Int( void )
{
    /* Softlock the FCCU configuration */
    eMcem_Fccu_TransientlyLockConfiguration();
}

/**
* @brief      Configuration lock function
* @details    Function used to permanently lock the configuration
*
* @return     void
*
*/
void eMcem_PermanentlyLockConfiguration_Int( void )
{
    /* Hardlock the FCCU configuration */
    eMcem_Fccu_PermanentlyLockConfiguration();
}

/**
* @brief      Configuration unlock function
* @details    Function used to unlock transiently locked configuration
*
* @return     void
*
*/
void eMcem_UnlockTrans_Int( void )
{
    /* Unlock transiently locked FCCU configuration */
    eMcem_Fccu_UnlockTrans();
}

#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

#ifdef __cplusplus
}
#endif

/** @} */
