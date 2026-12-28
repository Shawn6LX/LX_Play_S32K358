/**
*   @file    eMcem_Fccu_Irq.c
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - FCCU ISRs implementation
*   @details This file implements interrupt handlers for the FCCU IP of the eMcem module.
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
#include "S32_SAF_Version.h"
#include "eMcem.h"
#if( STD_ON == EMCEM_TEST_API_AVAILABLE )
#include "eMcem_TestApi.h"
#endif
#include "eMcem_IrqHandler.h"
#include "eMcem_Lib_Ext.h"
#include "SafetyBase.h"
#include "eMcem_Fccu.h"
#include "Reg_eSys_Fccu.h"
#include "Mcal.h"
#include "eMcem_Dcm.h"
#include "Reg_eSys_Dcm.h"
#if( STD_ON == EMCEM_FAULT_STATISTICS_ENABLED )
#include "mSel_InternalApi.h"
#endif

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_FCCU_IRQ_SW_MAJOR_VERSION_C               1
#define EMCEM_FCCU_IRQ_SW_MINOR_VERSION_C               0
#define EMCEM_FCCU_IRQ_SW_PATCH_VERSION_C               6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_FCCU_IRQ_SW_MAJOR_VERSION_C != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_FCCU_IRQ_SW_MINOR_VERSION_C != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_FCCU_IRQ_SW_PATCH_VERSION_C != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_Fccu_Irq.c and S32_SPD version are different"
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

ISR( FCCU_TIMEOUT_ISR );
ISR( FCCU_ALARM_ISR );

#if( STD_ON == EMCEM_TEST_API_AVAILABLE )
static boolean eMcem_CallTestHandler( uint8 u8FaultId, uint8 u8Bank, uint32 u32IEMask );
#endif
static boolean eMcem_CallAlarmHandler( uint8 u8Bank, uint32 u32IEMask, uint8 u8DCMRegIndex, uint32 u32RegisterValue );
static void eMcem_ProcessDcmRegisters( uint8 u8Bank, uint32 u32IEMask, uint8 u8FccuFaultId );
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || \
     ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K374 == 1 ) || ( SAFETY_BASE_S32K376 == 1 ) || ( SAFETY_BASE_S32K394 == 1 ) || \
     ( SAFETY_BASE_S32K396 == 1 ) \
   )
static boolean eMcem_CheckErrataERR051778(void);
#endif
static void eMcem_ProcessSingleNCF( uint8 u8Bank, uint32 u32FaultRegStatus, uint8 u8BitPosition );
static void eMcem_ProcessFaults( void );

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/
#if( STD_ON == EMCEM_TEST_API_AVAILABLE )
/**
* @brief      Call test handler
* @details    Calls test handler (if applicable). If the test handler is not set or returned
*             EMCEM_ERR_NOT_RECOVERED, returns FALSE, which leads to calling of user alarm handler.
*
* @return     boolean
* @retval           TRUE   Test handler processed properly
* @retval           FALSE  Test handler failed/not set
*
*/
static boolean eMcem_CallTestHandler( uint8 u8FaultId, uint8 u8Bank, uint32 u32IEMask )
{
    boolean bReturnValue = (boolean)TRUE;

    /* Check if test handler is set */
    if( NULL_PTR != eMcem_TestHandlers[u8FaultId] )
    {
        /* Test handler is set. Call handler and check if error has been recovered */
        if( EMCEM_ERR_NOT_RECOVERED == eMcem_TestHandlers[u8FaultId]( u8FaultId ) )
        {
            /* Check if the Alarm Interrupt is enabled in configuration to avoid calling of user
             * alarm handler with unexpected faultID */
            if( (uint32)0UL < (uint32)( eMcem_Fccu_pCurrentConfigPtr->Fault_Alarm_EN[u8Bank] & u32IEMask ) )
            {
                /* Test handler failed. Call user alarm handler */
                bReturnValue = (boolean)FALSE;
            }
        }
    }
    /* Test handler is not set */
    else
    {
        /* Call user alarm handler */
        bReturnValue = (boolean)FALSE;
    }

    return bReturnValue;
}
#endif

/**
* @brief      Call alarm handler
* @details    Goes through DCM faults and calls test handler (if applicable) and/or user alarm handler.
*
* @param[in]  u8Bank            FCCU register ID
* @param[in]  u32IEMask         FCCU fault bit position
* @param[in]  u8DCMRegIndex     DCM register ID
* @param[in]  u32RegisterValue  DCM register value. Contains status of faults
*
* @return     boolean
* @retval           TRUE        At least one user handler was called
*                               and all of the user handlers were successful (returned EMCEM_ERR_RECOVERED)
* @retval           FALSE       Either no user alarm handler was called (only test handlers were processed)
*                               or at least one user alarm handler has failed (returned EMCEM_ERR_NOT_RECOVERED)
*
*/
static boolean eMcem_CallAlarmHandler( uint8 u8Bank, uint32 u32IEMask, uint8 u8DCMRegIndex, uint32 u32RegisterValue )
{
    uint8 u8DCMBitPosition;
    uint8 u8FaultId;
#if( STD_OFF == EMCEM_TEST_API_AVAILABLE )
    (void)u8Bank;
    (void)u32IEMask;
#endif
    /* Boolean variable to check if any user handler was called */
    boolean bAnyUserHandlerCalled = (boolean)FALSE;
    /* Boolean variable to check whether all of the user handlers returned EMCEM_ERR_RECOVERED */
    boolean bAllUserHandlersRecovered = (boolean)TRUE;

    /* Go through DCMROD register bits */
    for( u8DCMBitPosition = 0U; u8DCMBitPosition < FCCU_REG_SIZE_U8; u8DCMBitPosition++ )
    {
        /* Check if DCM status bit is set */
        if( (uint32)0UL < ( u32RegisterValue & ( (uint32)1UL << u8DCMBitPosition ) ) )
        {
            u8FaultId = ( FCCU_REG_SIZE_U8 * u8DCMRegIndex ) + u8DCMBitPosition;

#if( STD_ON == EMCEM_TEST_API_AVAILABLE )
            /* Call test handler. If the test handler is not set or returned EMCEM_ERR_NOT_RECOVERED, call user alarm handler */
            if( (boolean)FALSE == eMcem_CallTestHandler( u8FaultId, u8Bank, u32IEMask ) )
            {
#endif
                /* Set that at least one user handler was called */
                bAnyUserHandlerCalled = (boolean)TRUE;

                /* Call user alarm handler */
                if( EMCEM_ERR_NOT_RECOVERED == eMcem_pConfigPtr->DcmConfig->Fault_AlarmHandler[u8FaultId]( u8FaultId ) )
                {
                    /* At least one error was not recovered. Set variable to false. */
                    bAllUserHandlersRecovered = (boolean)FALSE;
                }
#if( STD_ON == EMCEM_FAULT_STATISTICS_ENABLED )
                /* Provide fault ID to the mSel module for its statistics */
                else
                {
                    /* Provide fault ID to the mSel module for its statistics */
                    mSel_AddFaultIntoStatisticalBuffer( u8FaultId );
                }
#endif
#if( STD_ON == EMCEM_TEST_API_AVAILABLE )
            }
#endif
        }
    }

    return (boolean)( ( bAnyUserHandlerCalled ) && ( bAllUserHandlersRecovered ) );
}

/**
* @brief      Process DCM registers
* @details    Checks if driver is initialized and if Alarm Interrupt for specific NCF fault is enabled.
*             If these checks pass, goes through DCM faults and calls test handler (if applicable) and/or user alarm handler.
*
* @param[in]  u8Bank            FCCU register ID
* @param[in]  u32IEMask         FCCU fault bit position
* @param[in]  u8FccuFaultId     FCCU fault ID
*
* @return     void
*
*/
static void eMcem_ProcessDcmRegisters( uint8 u8Bank, uint32 u32IEMask, uint8 u8FccuFaultId )
{
    boolean bFaultsRecovered;
    uint8 u8DCMRegIndex;
    uint32 u32RegisterValue;

    /* Fault injection testing point */
    SBASE_FAULT_INJECTION_POINT( EMCEM_FIP_CALLALARMHANDLER_0 );

    /* Check if driver was initialized */
    if( EMCEM_S_UNINIT != eMcem_DriverState )
    {
        /* Fault injection testing point */
        SBASE_FAULT_INJECTION_POINT( EMCEM_FIP_CALLALARMHANDLER_1 );

        /* Check if Alarm Interrupt for specific fault is enabled */
        if( (uint32)0UL < (uint32)( SAFETYBASE_REG_READ32( FCCU_IRQ_ALARM_EN_ADDR32( u8Bank ) ) & u32IEMask ) )
        { /* Valid fault with its specific Alarm Interrupt enabled */

            /* Reset faults recovered flag */
            bFaultsRecovered = (boolean)TRUE;

            /* Go through DCMROD registers */
            for( u8DCMRegIndex = 0U; u8DCMRegIndex < DCM_FAULT_REGISTER_COUNT; u8DCMRegIndex++ )
            {
                /* Read DCMROD status register and mask out all disabled bits,
                   OR it with inject fault helper value,
                   and mask out not-applicable bits */
                u32RegisterValue  = (uint32)( SAFETYBASE_REG_READ32( DCM_DCMROD_ADDR32( u8DCMRegIndex ) ) & eMcem_pConfigPtr->DcmConfig->Fault_Dcm_E[u8DCMRegIndex] );
                u32RegisterValue |= au32InjectedFaults[u8DCMRegIndex];
                u32RegisterValue &= au32NCFDCMMask[( u8FccuFaultId * DCM_FAULT_REGISTER_COUNT ) + u8DCMRegIndex];

                /* Check if any DCM flag related to current NCF is set */
                if( (uint32)0UL < u32RegisterValue )
                {
                    /* Go through DCMROD register bits */
                    bFaultsRecovered = ( bFaultsRecovered && eMcem_CallAlarmHandler( u8Bank, u32IEMask, u8DCMRegIndex, u32RegisterValue ) );
                }
            }
            /* All faults were successfully recovered */
            if( (boolean)TRUE == bFaultsRecovered )
            {
                /* Clear NCF fault */
                (void)eMcem_Fccu_ClearFault( u8FccuFaultId );
                /* Clear all NCF-related DCM faults */
                (void)eMcem_Dcm_ClearNCFFaults( u8FccuFaultId );
            }
        }
        /* Fault Interrupt Enable flag is not set - spurious interrupt */
        else
        {
            /* Clear fault (if SW recoverable) */
            (void)eMcem_Fccu_ClearFault( u8FccuFaultId );
            /* Clear all NCF-related DCM faults */
            (void)eMcem_Dcm_ClearNCFFaults( u8FccuFaultId );
        }
    }
    /* Driver not initialized. Clear fault flag */
    else
    {
        /* Clear fault */
        (void)eMcem_Fccu_ClearFault( u8FccuFaultId );
        /* Clear all NCF-related DCM faults */
        (void)eMcem_Dcm_ClearNCFFaults( u8FccuFaultId );
    }
}

#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || \
     ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K374 == 1 ) || ( SAFETY_BASE_S32K376 == 1 ) || ( SAFETY_BASE_S32K394 == 1 ) || \
     ( SAFETY_BASE_S32K396 == 1 ) \
   )
/**
 * @brief   ERRATA: ERR051778 workaround
 * When the device comes out of reset, an incorrect Non-critical failure (NCF[3])
 * indication may be seen. The DCMROD4[FLASH_EDC_ERR] bit is set out of reset but
 * the MCRS[EEE] bit is not set. The DCMROD4[FLASH_ADDR_ENC_ERR] is set out of reset
 * but the MCRS[AEE] is not set.
 * Apart from these, no other sources of NCF[3] are asserted.
 *
 * @return  boolean
 *              TRUE - Process NCF[3] further
 *              FALSE - Don't process NCF[3] further
 */
static boolean eMcem_CheckErrataERR051778(void)
{
    boolean bRet = (boolean)TRUE;

    const uint32 u32Ncf3Dcmrod3Mask = au32NCFDCMMask[( EMCEM_FCCU_NCF_3_FLASH_ERROR * DCM_FAULT_REGISTER_COUNT )];
    const uint32 u32Ncf3Dcmrod4Mask = au32NCFDCMMask[( ( EMCEM_FCCU_NCF_3_FLASH_ERROR * DCM_FAULT_REGISTER_COUNT ) + 1U )];
    /* To avoid Misra violation */
    uint32 u32Dcmrod3 = DCM_GPR.DCMROD3.R;
    uint32 u32Dcmrod4 = DCM_GPR.DCMROD4.R;
    boolean bMcrsEEENotSet;
    boolean bMcrsAEENotSet;
    boolean bFlashEdcErrCleared;
    boolean bFlashAddrEncErrCleared;

    /* First check if any of the NCF[3] sources listed in the errata caused the NCF[3] */
    /* If any of these are set, then NCF[3] is legitimately set*/
    if( ( ( u32Dcmrod3 & u32Ncf3Dcmrod3Mask ) != 0U ) ||
        ( ( u32Dcmrod4 & u32Ncf3Dcmrod4Mask & EMCEM_NCF_3_ERRATA_DCMROD4_MASK ) != 0U )
      )
    {
        bRet = (boolean)TRUE;    /* NCF[3] is legitimately set */
    }
    else
    {
        /* Get pointer to flash memory unit */
        volatile const struct FLASH_tag *pFmu = &FLASH;

        /* Store boolean value whether EEE bit in MCRS register is set or not */
        bMcrsEEENotSet = (boolean)( 0U == pFmu->MCRS.B.EEE );

        /* Check if DCMROD4[FLASH_EDC_ERR] is set incorrectly. If yes, clear it */
        if( ( 0U != DCM_GPR.DCMROD4.B.FLASH_EDC_ERR ) && bMcrsEEENotSet )
        {
            /* Clear DCMROD4[FLASH_EDC_ERR] */
            DCM_GPR.DCMROD4.B.FLASH_EDC_ERR = 1U; /* W1C */

            /* NCF[3] will not be processed */
            bRet = (boolean)FALSE;
        }

        /* Store boolean value whether AEE bit in MCRS register is set or not */
        bMcrsAEENotSet = (boolean)( 0U == pFmu->MCRS.B.AEE );

        /* Check if DCMROD4[FLASH_ADDR_ENC_ERR] is set incorrectly. If yes, clear it */
        if( ( 0U != DCM_GPR.DCMROD4.B.FLASH_ADDR_ENC_ERR ) && bMcrsAEENotSet )
        {
            /* Clear DCMROD4[FLASH_ADDR_ENC_ERR] */
            DCM_GPR.DCMROD4.B.FLASH_ADDR_ENC_ERR = 1U; /* W1C */

            /* NCF[3] will not be processed */
            bRet = (boolean)FALSE;
        }

        /* Store boolean value whether FLASH_EDC_ERR bit in DCMROD4 register is set or not */
        bFlashEdcErrCleared = (boolean)( 0U == DCM_GPR.DCMROD4.B.FLASH_EDC_ERR );
        /* Store boolean value whether FLASH_ADDR_ENC_ERR bit in DCMROD4 register is set or not */
        bFlashAddrEncErrCleared = (boolean)( 0U == DCM_GPR.DCMROD4.B.FLASH_ADDR_ENC_ERR );

        /* One of them may have set NCF[3] incorrectly.  If at this point, both are clear,
         * then NCF[3] was incorrectly set - clear NCF[3] */
        if( bFlashEdcErrCleared && bFlashAddrEncErrCleared )
        {
            (void)eMcem_Fccu_ClearFault( EMCEM_FCCU_NCF_3_FLASH_ERROR );
        }
    }
    return bRet;
}
#endif

/**
 * @brief      Process one fault status register
 * @details    Checks if fault has its flag set. In case the fault is detected and its
 *             interrupt is enabled, call fault alarm handler. Otherwise, only
 *             clear the status flag.
 *
 * @param u8Bank            Fccu register index
 * @param u32FaultRegStatus Fault status register (with masked out reserved bits)
 * @param u8BitPosition     Bit position of given NCF
 *
 * @return     void
 *
 */
static void eMcem_ProcessSingleNCF( uint8 u8Bank, uint32 u32FaultRegStatus, uint8 u8BitPosition )
{
    uint32 u32IEMask;
    boolean bProcessFaults = (boolean)TRUE;

    /* Check if NCF is enabled */
    if( (uint32)0UL != ( eMcem_pConfigPtr->FccuConfig->Fault_Ncf_E[u8Bank] & ( (uint32)1UL << u8BitPosition ) ) )
    {
        /* Get IE bit position mask */
        u32IEMask = (uint32)FCCU_SHIFT_BIT_U32 << u8BitPosition;

        /* Check if specific Fault Status flag is set */
        if( FCCU_FAULT_NONE_U8 < ( u32FaultRegStatus & u32IEMask ) )
        { /* Unrecovered fault at specific bit position detected */
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || \
    ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K374 == 1 ) || ( SAFETY_BASE_S32K376 == 1 ) || ( SAFETY_BASE_S32K394 == 1 ) || \
    ( SAFETY_BASE_S32K396 == 1 ) \
)
            /* ERRATA: ERR051778 workaround */
            if( (uint8)EMCEM_FCCU_NCF_3_FLASH_ERROR == u8BitPosition )
            {
                /* Store boolean value wheter we should process NCF[3] further or not - Errata ERR051778 */
                bProcessFaults = eMcem_CheckErrataERR051778();
            }
            if( (boolean)TRUE == bProcessFaults )
            {
                /* Go through DCM registers, check which DCM fault occurred, and call Alarm handler for that fault */
                eMcem_ProcessDcmRegisters( u8Bank, u32IEMask, u8BitPosition );
            }
#else
            /* Avoid unused variable */
            (void)bProcessFaults;
            /* Go through DCM registers, check which DCM fault occurred, and call Alarm handler for that fault */
            eMcem_ProcessDcmRegisters( u8Bank, u32IEMask, u8BitPosition );
#endif
        }
    }
}

/**
* @brief      Process each fault status register
* @details    Go through fault status registers and check if any of the faults
*             has its flag set. In case the fault is detected and its
*             interrupt is enabled, call fault alarm handler. Otherwise, only
*             clear the status flag.
*
* @return     void
*
*/
static void eMcem_ProcessFaults( void )
{
    static const uint32 u32FccuIrqNcfSnRegMask[FCCU_FAULT_REGISTER_COUNT] = { FCCU_FAULT_REGISTERS_MASKS };
    uint8 u8Bank;
    uint8 u8BitPosition;
    uint32 u32FaultRegStatus;

    /* Go through fault status registers */
    for( u8Bank = 0U; ( u8Bank < FCCU_FAULT_REGISTER_COUNT ); u8Bank++ )
    {
        /* Read fault status register (mask out reserved bits) */
        u32FaultRegStatus = SAFETYBASE_REG_READ32( FCCU_NCF_S_ADDR32( u8Bank ) ) & u32FccuIrqNcfSnRegMask[u8Bank];

        /* Check if the register contains a fault */
        if( FCCU_FAULT_NONE_U8 < u32FaultRegStatus )
        { /* At least one fault is pending */

            /* Go through fault status register bits */
            for( u8BitPosition = 0U; ( u8BitPosition < FCCU_NCF_COUNT ); u8BitPosition++ )
            {
                /* Checks if fault is enabled, call its alarm handler, clear status flag  */
                eMcem_ProcessSingleNCF( u8Bank, u32FaultRegStatus, u8BitPosition );
            }
        }
    }
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
/**
* @brief      FCCU Configuration Timeout ISR.
* @details    When in Config mode, a timer is running. If a change from CONFIG to NORMAL mode
*             is not done until the time expires, an automatic change to NORMAL mode is done,
*             generating an interrupt (if not masked).
*
* @implements DD_eMcem_FCCU_TIMEOUT_ISR
*
* @violates @ref eMcem_Fccu_Irq_c_REF_0807
*
*/
ISR( FCCU_TIMEOUT_ISR )
{
    uint32 u32IrqStat = FCCU_NO_ERRORS_U32;

    /* Read Interrupt Status register */
    u32IrqStat = SAFETYBASE_REG_READ32( FCCU_IRQ_STAT_ADDR32 );

    /* Test Configuration Timeout Interrupt flag */
    if( (uint32)FCCU_NO_ERRORS_U32 < ( u32IrqStat & FCCU_TO_IRQ_MASK_U32 ) )
    {
        /* Read and test Configuration Timeout Interrupt Enable bit */
        if( (uint32)0UL < ( (uint32)SAFETYBASE_REG_READ32( FCCU_IRQ_EN_ADDR32 ) & FCCU_TO_IRQ_ENABLE_MASK_U32 ) )
        {   /* TO interrupt enabled */

            /* Signal the timeout */
            eMcem_CfgToRoutine();
            Fccu_bCfgTimeoutExpired = (boolean)TRUE;
        }
        /* Clear Configuration Timeout Interrupt Flag */
        SAFETYBASE_REG_WRITE32( FCCU_IRQ_STAT_ADDR32, u32IrqStat );
    }
}

/**
* @brief      FCCU Alarm Interrupt routine.
* @details    An ALARM Interrupt is generated when a properly configured fault generates a transition
*             to the ALARM state. The status (fault triggering interrupt) can be obtained
*             through frozen status registers.
*
* @implements DD_eMcem_FCCU_ALARM_ISR
*
* @violates @ref eMcem_Fccu_Irq_c_REF_0807
*
*/
ISR( FCCU_ALARM_ISR )
{
    uint32 u32IrqStat = FCCU_NO_ERRORS_U32;

    /* Read Interrupt Status register */
    u32IrqStat = SAFETYBASE_REG_READ32( FCCU_IRQ_STAT_ADDR32 );

    /* Fault injection testing point */
    SBASE_FAULT_INJECTION_POINT( EMCEM_FIP_FCCU_ALARM_ISR_0 );

    /* Test Alarm Interrupt flag (to avoid spurious interrupts) */
    if( (uint32)FCCU_NO_ERRORS_U32 < ( u32IrqStat & FCCU_ALARM_IRQ_MASK_U32 ) )
    {   /* ALARM interrupt is pending (automatically cleared, no W1C available) */

        /* Process faults */
        eMcem_ProcessFaults();
    }
}

#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */
