/**
*   @file    eMcem_Fccu_Types.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - FCCU IP Types
*   @details Internal types used in the FCCU IP layer of the eMcem module.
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
*   Copyright 2012, 2013, 2015, 2016 Freescale
*   Copyright 2016-2020, 2022-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_FCCU_TYPES_H
#define EMCEM_FCCU_TYPES_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2012 violations
*
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "S32_SAF_Version.h"
#include "Std_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_FCCU_TYPES_SW_MAJOR_VERSION             1
#define EMCEM_FCCU_TYPES_SW_MINOR_VERSION             0
#define EMCEM_FCCU_TYPES_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_FCCU_TYPES_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_FCCU_TYPES_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_FCCU_TYPES_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_Fccu_Types.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/* FCCU configuration bit positions/values */
/* FCCU Recovery type */
#define EMCEM_FCCU_RECOVERY_HW                        (0UL)
#define EMCEM_FCCU_RECOVERY_SW                        (1UL)

/* FCCU Reset Reaction */
#define EMCEM_FCCU_REACTION_NORESETREACTION           (0UL)
#define EMCEM_FCCU_REACTION_SHORTRESETREACTION        (1UL)
#define EMCEM_FCCU_REACTION_LONGRESETREACTION         (2UL)

/* FCCU CTRL Debug Mode */
#define EMCEM_FCCU_CTRL_DEBUG_MODE                    (9UL)

/* FCCU Output protocol position, values, and polarity (TESTx modes are not supported at this time) */
#define EMCEM_FCCU_CFG_FOM                            (6UL)
#define EMCEM_FCCU_CFG_EOUT_DUALRAIL                  (0UL << EMCEM_FCCU_CFG_FOM)
#define EMCEM_FCCU_CFG_EOUT_TIMESWITCHING             (1UL << EMCEM_FCCU_CFG_FOM)
#define EMCEM_FCCU_CFG_EOUT_BISTABLE                  (2UL << EMCEM_FCCU_CFG_FOM)
#define EMCEM_FCCU_CFG_EOUT_FAULTTOGGLE               (3UL << EMCEM_FCCU_CFG_FOM)
#define EMCEM_FCCU_CFG_EOUT_TEST0                     (5UL << EMCEM_FCCU_CFG_FOM)
#define EMCEM_FCCU_CFG_EOUT_TEST1                     (6UL << EMCEM_FCCU_CFG_FOM)
#define EMCEM_FCCU_CFG_EOUT_TEST2                     (7UL << EMCEM_FCCU_CFG_FOM)
#define EMCEM_FCCU_CFG_POLARITY                       (9UL)
#define EMCEM_FCCU_CFG_POLARITY_E1LE0H                (1UL)
#define EMCEM_FCCU_CFG_POLARITY_E1HE0L                (0UL)

/* FCCU EOUT switching speed */
#define EMCEM_FCCU_CFG_FAST_SWITCHING_MODE            (10UL)

/* FCCU EOUT configuration indication mode */
#define EMCEM_FCCU_CFG_INDICATION_MODE                (11UL)

/* FCCU alarm IRQ */
#define EMCEM_FCCU_CFG_IRQ_EN                         (0UL)

/* FCCU config FOPE and FOP */
#define EMCEM_FCCU_CFG_FOPE                           (15UL)
#define EMCEM_FCCU_CFG_FOP(value)                     ((uint32)(value))

/* FCCU EOUT control mode */
/* Shift used for EMCEM_CONFIG_VAL_2BITS macro (value will be doubled) */
#define EMCEM_FCCU_CFG_FCCU_SET_CLEAR                 (11UL)
/* Shift used internally (real shift value) */
#define EMCEM_FCCU_CFG_FCCU_SET_CLEAR2                (22UL)

/* FCCU EOUT state after reset */
#define EMCEM_FCCU_CFG_EOUT_AFTER_RESET               (24UL)


#if (SAFETY_BASE_S32K3XX)
/* Number of FCCU NCFs */
#define FCCU_NCF_COUNT                                (8U)
/* Number of FCCU NCF registers */
#define FCCU_FAULT_REGISTER_COUNT                     (1U)
/* Number of FCCU FAULT state registers */
#define FCCU_FAULT_STATE_REGISTER_COUNT               (1U)

/* FCCU NCF_S registers masks */
#define FCCU_FAULT_REGISTERS_MASKS                    (0x000000FFUL)
#elif (SAFETY_BASE_S32K3E)
/* Number of FCCU NCFs */
#define FCCU_NCF_COUNT                                (15U)
/* Number of FCCU NCF registers */
#define FCCU_FAULT_REGISTER_COUNT                     (1U)
/* Number of FCCU FAULT state registers */
#define FCCU_FAULT_STATE_REGISTER_COUNT               (1U)

/* FCCU NCF_S registers masks */
#define FCCU_FAULT_REGISTERS_MASKS                    (0x00007FFFUL)
#endif

/* Width of FCCU registers (bits), and corresponding shift and mask */
#define FCCU_REG_SIZE_U8                              (32U)
#define FCCU_REG_SIZE_BYTE_U8                         (4U)
#define FCCU_REG_SHIFT_U8                             (5U)
#if((1UL << FCCU_REG_SHIFT_U8)) != FCCU_REG_SIZE_U8
    #error "FCCU_REG_SIZE_U8 and FCCU_REG_SHIFT_U8 do not correspond."
#endif
#define FCCU_REG_MASK_U8                              (FCCU_REG_SIZE_U8 - 1U)

/* Frozen ALARM transition status fault index offset */
#define FCCU_FAULT_INDEX_U8                           (1U)
/* Frozen ALARM transition status: no transition recorded */
#define FCCU_FAULT_NONE_U8                            (0U)

/* Check if FOM mode exists */
#define EMCEM_FOM_MODE_EXISTS(testModeId)             (((testModeId) >= (EMCEM_FCCU_FOM_TEST0)) && \
                                                        ((testModeId) <= (EMCEM_FCCU_FOM_TEST2)))

/* FCCU clock signal CLKSAFE is chip clock signal FIRC_CLK (the default system clock source - 48MHz)*/
#define EMCEM_FCCU_CLKSAFE_FREQ_KHZ                   (48000UL)
/* Controls the minimum amount of time (Tmin) that the fault-output (EOUT) timer runs according to this equation:
   Tmin = (250 + DELTA_T) μs * (48000/CLKSAFE freq KHz )*/
#define EMCEM_FCCU_MIN_EOUT_INTERVAL_US(fccuDeltaT, fircDivFactor)   (( 250UL + (fccuDeltaT)) * (EMCEM_FCCU_CLKSAFE_FREQ_KHZ / \
                                                        (EMCEM_FCCU_CLKSAFE_FREQ_KHZ / (fircDivFactor))))
/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
/**
* @brief      Fault Status type
* @details    FCCU Fault status
*/
typedef enum
{
    FCCU_FAULT_NOT_AVAILABLE          = 0x00,
    FCCU_FAULT_NOT_ASSERTED           = 0x55,
    FCCU_FAULT_ASSERTED               = 0xAA
} eMcem_Fccu_FaultStatusType;

/**
* @brief      FCCU Operation type
* @details    FCCU can execute different operations, as changing it's state to Config or to Normal mode,
*             read frozen registers, etc.
*/
typedef enum
{
    FCCU_NO_OPERATION                 =  0,
    FCCU_ENTER_CONFIG_STATE           =  1,
    FCCU_ENTER_NORMAL_STATE           =  2,
    FCCU_RESERVED_0                   =  3,
    FCCU_RESERVED_1                   =  4,
    FCCU_RESERVED_2                   =  5,
    FCCU_RESERVED_3                   =  6,
    FCCU_RESERVED_4                   =  7,
    FCCU_RESERVED_5                   =  8,
    FCCU_RESERVED_6                   =  9,
    FCCU_RESERVED_7                   = 10,
    FCCU_RESERVED_8                   = 11,
    FCCU_NCF_CLEAR_IN_PROGRESS        = 12,
    FCCU_CLEAR_FREEZE_STATUS_REGS     = 13,
    FCCU_CONFIG_TO_NORMAL_IN_PROGRESS = 14,
    FCCU_CLEAR_OPERATION_STATUS       = 15
} eMcem_Fccu_OpType;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/**
* @brief      eMCEM Fault type.
* @details    eMCEM Fault type.
*/
typedef uint16 eMcem_FaultType;

/**
* @brief      eMCEM FCCU Error Recovery State Enum.
* @details    Enumeration covering possible FCCU error recovery states.
*/
typedef enum
{
    EMCEM_ERR_RECOVERED     = 0,    /**< @brief FCCU error has been recovered. */
    EMCEM_ERR_NOT_RECOVERED = 1     /**< @brief FCCU error has not been recovered. */
} eMcem_ErrRecoveryType;

/**
* @brief      eMCEM FCCU Test Fault Output Mode Enum.
* @details    Enumeration covering possible FCCU Fault Output Modes which can be entered.
*/
typedef enum
{
    EMCEM_FCCU_FOM_TEST0 = 5,    /**< @brief FCCU Test 0 Fault Output Mode. */
    EMCEM_FCCU_FOM_TEST1 = 6,    /**< @brief FCCU Test 1 Fault Output Mode. */
    EMCEM_FCCU_FOM_TEST2 = 7     /**< @brief FCCU Test 2 Fault Output Mode. */
} eMcem_TestModeType;

/**
* @brief      eMCEM FCCU EOUT Signal Enum.
* @details    Enumeration covering possible FCCU EOUT Signals to control.
*/
typedef enum
{
    EMCEM_FCCU_EOUT0 = 0,   /**< @brief FCCU EOUT0 Signal. */
    EMCEM_FCCU_EOUT1 = 1    /**< @brief FCCU EOUT1 Signal. */
} eMcem_ErrorOutputType;

/**
* @brief      eMCEM FCCU EOUT Signaling State Enum.
* @details    Enumeration covering possible signaling states of FCCU EOUT pins.
*/
typedef enum
{
    EMCEM_FCCU_EOUT_DEACTIVATE = 0,   /**< @brief FCCU EOUT signals not active. */
    EMCEM_FCCU_EOUT_ACTIVATE   = 1    /**< @brief FCCU EOUT signals active. */
} eMcem_EOUTStateType;

/**
* @brief      eMCEM FCCU EOUT Controlling Mode Enum.
* @details    Enumeration covering possible controlling modes of FCCU EOUT pins.
*/
typedef enum
{
    EMCEM_FCCU_EOUT_FSM  = 0,   /**< @brief Signals driven by FCCU's FSM. */
    EMCEM_FCCU_EOUT_LOW  = 1,   /**< @brief Signals always low. */
    EMCEM_FCCU_EOUT_HIGH = 3    /**< @brief Signals high until a fault occurs; thereafter controlled by FSM. */
} eMcem_EOUTModeType;

typedef enum
{
    EMCEM_FCCU_EOUT_COUNTER_DIV_1 = 1,      /**< @brief Counter divider factor 1. */
    EMCEM_FCCU_EOUT_COUNTER_DIV_2  = 2,     /**< @brief Counter division factor 2. */
    EMCEM_FCCU_EOUT_COUNTER_DIV_16 = 16,    /**< @brief Counter division factor 16.*/
} eMcem_EOUTCounterDivType;

typedef enum
{
    EMCEM_FCCU_EOUT_TMIN_USE_OSIF_COUNTER_DUMMY = 0,   /**< @brief Timeout based on software implementation in osif */
    EMCEM_FCCU_EOUT_TMIN_USE_OSIF_COUNTER_SYSTEM = 1,  /**< @brief Timeout based on system timer - reference found in Base driver */
    EMCEM_FCCU_EOUT_TMIN_USE_OSIF_COUNTER_CUSTOM = 2,  /**< @brief Timeout based on custom implementation using Osif APIs */
} eMcem_EOUTTminCounterMethod;

/**
* @brief     The FCCU handler functions shall have one parameter and a return value.
* @details   User function for FCCU fault handling.
*
*/
typedef eMcem_ErrRecoveryType (*eMcem_FccuHandlerType)(eMcem_FaultType nFaultId);

/**
* @brief     The NMI notification function shall have one parameter and no return value.
* @details   User NMI notification function.
*
* @implements DD_eMcem_NMINotificationFunction
*
*/
typedef void (*eMcem_NMINotificationType)(eMcem_FaultType nFaultId);

/**
* @brief      FCCU configuration struct type
* @details    Configuration values of individual FCCU configuration registers.
*/
typedef struct
{
    uint32 Fault_Config;                      /**< @brief Configuration Register */
    uint32 Fault_Ncf_TO;                      /**< @brief Non-Critical Fault Recovery Timeout Register */
    uint32 Fault_Cfg_TO;                      /**< @brief Configuration timeout Register */
    uint32 Fault_DeltaT;                      /**< @brief EOUT DeltaT signal duration Register */
    uint32 Fault_Irq_EN;                      /**< @brief Configuration Timeout Enable Register */
    uint32 Fault_TminOsifCounterType;         /**< @brief EOUT Tmin type of selected OsIf counter */
    uint32 Fault_TminDummyCounterMethodCount; /**< @brief EOUT Tmin Loop Count */

    uint32 Fault_Ncf_E[FCCU_FAULT_REGISTER_COUNT];         /**< @brief NCF Enable Registers */
    uint32 Fault_Ncf_Cfg[FCCU_FAULT_REGISTER_COUNT];       /**< @brief NCF Cfg Registers */
    uint32 Fault_Alarm_EN[FCCU_FAULT_REGISTER_COUNT];      /**< @brief NCF Alarm Interrupt Enable Registers */
    uint32 Fault_Nmi_EN[FCCU_FAULT_REGISTER_COUNT];        /**< @brief NCF NMI Enable Registers */
    uint32 Fault_Ncf_TOE[FCCU_FAULT_REGISTER_COUNT];       /**< @brief NCF Recovery Timeout Enable Registers */
    uint32 Fault_EoutSig_EN[FCCU_FAULT_REGISTER_COUNT];    /**< @brief NCF EOUT Signaling Enable Registers */
    uint32 Fault_Ncfs_Cfg[FCCU_FAULT_STATE_REGISTER_COUNT];/**< @brief NCF Reaction Type Registers */

    eMcem_FccuHandlerType Fault_AlarmHandler[FCCU_NCF_COUNT];          /**< @brief NCF Alarm Handlers */

    eMcem_NMINotificationType Fault_NMINotification;       /**< @brief NMI Notification Function */

} eMcem_Fccu_ConfigType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* EMCEM_FCCU_TYPES_H */

/** @} */
