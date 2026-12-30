/*==================================================================================================
*   Project              : LX_Play_S32K358
*   Platform             : Cortex-M7
*   Board                : FRDM-A-S32K358
==================================================================================================*/
/**
*   @file       sbc.h
*   @brief      FS26 initialization, startup diagnostics and cyclic supervision.
*
*   @{
*/
#ifndef SBC_H
#define SBC_H

#ifdef __cplusplus
extern "C" {
#endif
/*==================================================================================================
*                                         INCLUDE FILES
==================================================================================================*/
#include "Global_Cfg.h"
/*==================================================================================================
*                                        DEFINITION MACROS
==================================================================================================*/
/* Option of FS26 AMUX measurement. */
#ifndef SBC_DIE_TEMP_ENABLED
#define SBC_DIE_TEMP_ENABLED            (STD_ON)
#endif

/* FS0B Asserted Reason */
#define SBC_FS0B_REASON_NONE            ((uint16)0x0000u)     /* No FS0B assertion reason.      */
#define SBC_FS0B_REASON_SPI_COMM        ((uint16)0x0001u)     /* FS_GRL_FLAGS.FS_COM_G      */
#define SBC_FS0B_REASON_WATCHDOG        ((uint16)0x0002u)     /* FS_GRL_FLAGS.FS_WD_G       */
#define SBC_FS0B_REASON_SAFE_IO         ((uint16)0x0004u)     /* FS_GRL_FLAGS.FS_IO_G       */
#define SBC_FS0B_REASON_REG_OVUV        ((uint16)0x0008u)     /* FS_GRL_FLAGS.FS_REG_OVUV_G */
#define SBC_FS0B_REASON_REG_CORRUPT     ((uint16)0x0010u)     /* FS_STATES.REG_CORRUPT      */
#define SBC_FS0B_REASON_OTP_CORRUPT     ((uint16)0x0020u)     /* FS_STATES.OTP_CORRUPT      */
#define SBC_FS0B_REASON_DEBUG_MODE      ((uint16)0x0040u)     /* FS_STATES.DBG_MODE         */
#define SBC_FS0B_REASON_FS0B_SHORT      ((uint16)0x0080u)     /* FS_SAFE_IOS_1.FS0B_DIAG    */

/* FS_GRL_FLAGS safety faults monitored after each watchdog refresh (SSR-SbcMon-003). */
#define SBC_SAFETY_FAULT_MASK           ((uint16)(SBC_FS26_FS_FS_COM_G_MASK      | \
                                                  SBC_FS26_FS_FS_WD_G_MASK       | \
                                                  SBC_FS26_FS_FS_IO_G_MASK       | \
                                                  SBC_FS26_FS_FS_REG_OVUV_G_MASK | \
                                                  SBC_FS26_FS_FS_BIST_G_MASK))

/* Additional checks for the explicit CLI release command. */
#define SBC_FCCU_CONFIG_MASK            ((uint16)(SBC_FS26_FS_FCCU_CFG_MASK           | \
                                                  SBC_FS26_FS_FCCU12_FLT_POL_MASK    | \
                                                  SBC_FS26_FS_FCCU12_FS_REACTION_MASK))
#define SBC_FCCU_CONFIG_EXPECTED        ((uint16)(SBC_FS26_FS_FCCU_CFG_PAIR           | \
                                                  SBC_FS26_FS_FCCU12_FLT_POL_0_1     | \
                                                  SBC_FS26_FS_FCCU12_FS_REACTION_FS0B))

/* FCCU pair fault and real-time levels in FS_DIAG_SAFETY2. */
#define SBC_FCCU_DIAG_MASK              ((uint16)(SBC_FS26_FS_FCCU12_MASK             | \
                                                  SBC_FS26_FS_FCCU1_RT_MASK          | \
                                                  SBC_FS26_FS_FCCU2_RT_MASK))
#define SBC_FCCU_DIAG_NORMAL            ((uint16)(SBC_FS26_FS_FCCU12_NO_ERROR         | \
                                                  SBC_FS26_FS_FCCU1_RT_HIGH          | \
                                                  SBC_FS26_FS_FCCU2_RT_LOW))

/* Watchdog service window [ms] extending the GPT deadline (FAST WDW period 256 ms). */
#define SBC_WDG_REFRESH_TIMEOUT         (500U)
/* Consecutive SPI CRC error cycles accepted before a warning (SSR-SbcMon-019). */
#define SBC_WDG_CRC_ERR_LIMIT           (3U)
/* Watchdog fault error counter limit; request shutdown when reached (SSR-SbcMon-016). */
#define SBC_WDG_ERROR_CNT_LIMIT         (6U)
/* Die temperature monitor consecutive-warning limit (SSR-SbcMon-020). */
#define SBC_TSD_LIMIT                   (7U)

#if (SBC_DIE_TEMP_ENABLED == STD_ON)
#define SBC_DIE_TEMP_GROUP              AdcConf_AdcGroup_AdcGroup_SbcAmux
#define SBC_DIE_TEMP_VREF_MV            (3300.0F)   /* Rev. A VREFH_MCU, TP132. */
#define SBC_DIE_TEMP_ADC_MAX            (4095U)     /* 12-bit, right aligned. */
#endif

/*==================================================================================================
*                              TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

typedef enum
{
    SBC_REG_MAIN = 0U,      /* SBC Register of Main logic. */
    SBC_REG_FS,             /* SBC Register of Fail-Safe logic. */
    SBC_REG_INVALID         /* Invalid SBC Register. */
} Sbc_RegisterType;

/*!
 * @brief       Initialization stage used to identify the last attempted step.
 */
typedef enum
{
    SBC_INIT_IDLE = 0U,         /* Initialization has not started. */
    SBC_INIT_DRIVER,            /* Initialize the RTD CDD driver. */
    SBC_INIT_CHECK_RESET,       /* Check Reset Reason. */
    SBC_INIT_ENTER_INIT_FS,     /* Request the INIT_FS state. */
    SBC_INIT_DEVICE,            /* Initialize the FS26 device. */
    SBC_INIT_CHECK_FCCU,        /* Read the FCCU pair fault and both pin levels. */
    SBC_INIT_CHECK_NORMAL,      /* Check the fault counter, Debug mode and NORMAL_FS. */
    SBC_INIT_DONE               /* FS26 initialization completed successfully. */
} Sbc_InitStageType;

/*!
 * @brief       Qualitative level of a fail-safe signal. One type serves RSTB, FS0B, FS1B.
 * @details     RSTB and FS0B are active-low: ASSERTED means the signal is driven low.
 */
typedef enum
{
    SBC_SIG_UNKNOWN = 0U,       /* Default / Unreadable from SBC Register. */
    SBC_SIG_ASSERTED,           /* signal is active (active-low => low level). */
    SBC_SIG_NOT_ASSERTED        /* signal is inactive (high level). */
} Sbc_SignalType;

/*!
 * @brief       FS_DIAG_SAFETY2 masked by SBC_FCCU_DIAG_MASK (SSR-SbcMon-007).
 * @details     Bit 7 is the pair fault. Bits 4/3 are the sampled FCCU1/2 levels.
 */
typedef enum
{
    SBC_FCCU_NO_FAULT_00      = 0x00U,
    SBC_FCCU_NO_FAULT_01      = 0x08U,
    SBC_FCCU_NO_FAULT_10      = 0x10U,    /* Expected levels for polarity 0/1. */
    SBC_FCCU_NO_FAULT_11      = 0x18U,
    SBC_FCCU_FAULT_FCCU1_LOW  = 0x80U,    /* 0/0: FCCU1 low. */
    SBC_FCCU_FAULT_BOTH       = 0x88U,    /* 0/1: both fault levels active. */
    SBC_FCCU_FAULT_LATCHED    = 0x90U,    /* 1/0: fault latched, levels normal. */
    SBC_FCCU_FAULT_FCCU2_HIGH = 0x98U,    /* 1/1: FCCU2 high. */
    SBC_FCCU_UNKNOWN          = 0xFFU     /* Not sampled or SPI read failed. */
} Sbc_FccuType;

/*!
 * @brief       System shutdown reasons. Each reason occupies one bit.
 */
typedef enum
{
    SBC_SHUTDOWN_NONE           = 0x00U,    /* No shutdown requested. */
    SBC_SHUTDOWN_RESET_LIMIT    = 0x01U,    /* SSR-SbcMon-009: MCU reset count exceeds six. */
    SBC_SHUTDOWN_DEBUG_MODE     = 0x02U,    /* SSR-SbcMon-012: SBC in Debug mode at startup. */
    SBC_SHUTDOWN_RAIL           = 0x04U,    /* SSR-SbcMon-014: Critical MCU supply voltage deviation. */
    SBC_SHUTDOWN_WDG_ERR_LIMIT  = 0x08U,    /* SSR-SbcMon-016: Watchdog error counter at its limit. */
    SBC_SHUTDOWN_ABIST          = 0x10U,    /* SSR-SbcMon-018: SBC ABIST failure. */
    SBC_SHUTDOWN_TEMPERATURE    = 0x20U,    /* SSR-SbcMon-020: Die temperature high for seven cycles. */
    SBC_SHUTDOWN_FCCU           = 0x40U     /* SSR-SbcMon-017: Fatal MCU fault signaled via FCCU. */
} Sbc_ShutdownType;

/*!
 * @brief       FS26 startup and runtime monitoring information.
 * @details     Startup evidence is preserved when reset event flags are cleared.
 *              Read validity is reported by the corresponding Sbc_ResultType.
 */
typedef struct
{
    Sbc_InitStageType       eInitStage;         /* Last attempted initialization stage. */
    uint8                   u8FaultCounter;     /* Fault error counter sampled after RTD initialization. */
    Mcu_ResetType           eMcuRstReason;      /* MCU reset reason captured at startup. */
    uint16                  u16BootSafeIos1;    /* FS_SAFE_IOS_1 sampled before reset flags are cleared. */
    Sbc_FccuType            eFccu;              /* FCCU pair status and pin levels at startup. */
    Sbc_SignalType          eRstbAttr;          /* Signal RSTB attribution. */
    Sbc_SignalType          eFs0bAttr;          /* Current Signal FS0B attribution. */
    boolean                 bFs0bLatched;       /* An FS0B assertion was detected since MCU startup. */
    uint16                  u16Fs0bGrlFlags;    /* FS_GRL_FLAGS when FS0B is asserted. */
    uint16                  u16Fs0bReason;      /* FS0B Assert Reason from Register. */
    boolean                 bFs0bPathOk;        /* SSR-SbcMon-010: FS0B path proven at startup. */
    uint16                  u16SafetyFault;     /* Latched FS_GRL_FLAGS faults after watchdog refresh (SSR-SbcMon-003). */
    boolean                 bWdgErr;            /* A bad watchdog refresh was detected since startup. */
    uint8                   u8WdgErrCnt;        /* Device watchdog error counter snapshot, FS_I_WD_CFG.WD_ERR_CNT (SSR-SbcMon-016). */
    uint8                   u8CrcErrCnt;        /* Consecutive SPI CRC error cycles (SSR-SbcMon-019). */
    boolean                 bCrcErrThresh;      /* CRC error limit reached, warning pending. */
    uint8                   u8TsdStreak;        /* Consecutive die temperature warning cycles (SSR-SbcMon-020). */
    boolean                 bTsdAlarm;          /* Die temperature high for seven consecutive cycles (SSR-SbcMon-020). */
    uint8                   u8ShutdownReason;   /* Latched SBC shutdown reasons. */
#if (SBC_DIE_TEMP_ENABLED == STD_ON)
    uint16                  u16DieTempMv;       /* FS26 AMUX voltage in mV, zero when unavailable. */
    sint16                  s16DieTempDeciC;    /* Estimated FS26 die temperature in 0.1 deg C. */
#endif
} Sbc_InfoType;

/*!
 * @brief       Results of startup and runtime diagnostic operations.
 * @details     E_NOT_OK also indicates an operation that has not been completed.
 */
typedef struct
{
    Std_ReturnType eSbcInit;        /* Result of the complete FS26 initialization. */
    Std_ReturnType eRegRead;        /* Result of the register read since start-up. */
    Std_ReturnType eRstbClear;      /* Result of clearing RSTB, E_OK if none were set. */
    Std_ReturnType eFs0bClear;      /* Result of clearing FS0B, E_OK if none were set. */
} Sbc_ResultType;

#if (SBC_DIE_TEMP_ENABLED == STD_ON)
typedef struct
{
    Sbc_fs26_AmuxChanType   AmuxChannel;
    Adc_ValueGroupType      ResultBuffer[1U];
    boolean                 bAdcReady;
    boolean                 bAdcPending;
    uint16                  u16DieTempRaw;
} Sbc_AmuxType;
#endif
/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/
/*!
 * @brief       Initialize the FS26 and bring it into NORMAL_FS.
 * @details     Call once after MCU, OsIf, SPI and FCCU initialization.
 *              Records the attempted stage and initialization result.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
void Sbc_Init(void);

/*!
 * @brief       Schedule the cyclic SBC supervision functions.
 * @details     Call every 100 ms from a single cyclic task after Sbc_Init().
 *              Dispatches the 100 ms and 500 ms supervision functions.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
void Sbc_MainFunction(void);

/*!
 * @brief       Copy the saved startup and runtime monitoring information.
 * @details     Call before scheduling starts or from the SBC cyclic task.
 *              FS0B assertion evidence is retained after the signal is released.
 *
 * @param[in]   void
 * @param[out]  pInfo: Destination for the SBC monitoring information.
 *
 * @return      E_OK:       Snapshot copied.
 *              E_NOT_OK:   Null destination pointer.
 */
Std_ReturnType Sbc_GetInfo(Sbc_InfoType *pInfo);

#if (SBC_DIE_TEMP_ENABLED == STD_ON)
Std_ReturnType Sbc_GetAmux(Sbc_AmuxType *pAmux);
Std_ReturnType Sbc_SetAmuxChannel(Sbc_fs26_AmuxChanType channel);
#endif

/*!
 * @brief       Copy the saved initialization and diagnostic results to the caller.
 * @details     Call before scheduling starts or from the SBC cyclic task.
 *
 * @param[in]   void
 * @param[out]  pResult: Destination for the operation results.
 *
 * @return      E_OK:       Results copied.
 *              E_NOT_OK:   Null destination pointer.
 */
Std_ReturnType Sbc_GetResult(Sbc_ResultType *pResult);

/*!
 * @brief       Read one FS26 register through the RTD CDD driver.
 * @details     Wraps Sbc_fs26_ReadRegister for the main or the fail-safe register map.
 *
 * @param[in]   regType: SBC_REG_MAIN for the main map, SBC_REG_FS for the fail-safe map.
 * @param[in]   u8Address: register address.
 * @param[out]  pValue: register content, zeroed on failure.
 *
 * @return      E_OK:       Register read.
 *              E_NOT_OK:   Read failed.
 */
Std_ReturnType Sbc_ReadRegister(Sbc_RegisterType regType, uint8 u8Address, uint16 *pValue);

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* SBC_H */
