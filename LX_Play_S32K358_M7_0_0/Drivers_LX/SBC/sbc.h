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

/* Watchdog service window [ms] extending the GPT deadline (FAST WDW period 256 ms). */
#define SBC_WDG_REFRESH_TIMEOUT         (500U)
/* Consecutive SPI CRC error cycles accepted before a warning (SSR-SbcMon-019). */
#define SBC_WDG_CRC_ERR_LIMIT           (3U)
/* Watchdog fault error counter limit; request shutdown when reached (SSR-SbcMon-016). */
#define SBC_WDG_ERROR_CNT_LIMIT         (6U)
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
    SBC_INIT_CHECK_FS0B,        /* Check state, fault error counter and Debug mode. */
    SBC_INIT_RELEASE,           /* Request and verify FS0B release. */
    SBC_INIT_CHECK_NORMAL,      /* Confirm NORMAL_FS and Debug mode exit. */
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
    uint8                   u8FaultCounter;     /* Fault error counter sampled before FS0B release. */
    Mcu_ResetType           eMcuRstReason;      /* MCU reset reason captured at startup. */
    uint16                  u16BootSafeIos1;    /* FS_SAFE_IOS_1 sampled before reset flags are cleared. */
    Sbc_SignalType          eRstbAttr;          /* Signal RSTB attribution. */
    Sbc_SignalType          eFs0bAttr;          /* Current Signal FS0B attribution. */
    boolean                 bFs0bLatched;       /* An FS0B assertion was detected since MCU startup. */
    uint16                  u16Fs0bGrlFlags;    /* FS_GRL_FLAGS when FS0B is asserted. */
    uint16                  u16Fs0bReason;      /* FS0B Assert Reason from Register. */
    uint16                  u16SafetyFault;     /* Latched FS_GRL_FLAGS faults after watchdog refresh (SSR-SbcMon-003). */
    boolean                 bWdgErr;            /* A bad watchdog refresh was detected since startup. */
    uint8                   u8WdgErrCnt;        /* Device watchdog error counter snapshot, FS_I_WD_CFG.WD_ERR_CNT (SSR-SbcMon-016). */
    uint8                   u8CrcErrCnt;        /* Consecutive SPI CRC error cycles (SSR-SbcMon-019). */
    boolean                 bCrcErrThresh;      /* CRC error limit reached, warning pending. */
    uint8                   u8ShutdownReason;   /* Latched SBC shutdown reasons. */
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
/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/
/*!
 * @brief       Initialize the FS26 and bring it into NORMAL_FS.
 * @details     Call once after the MCU, OsIf and SPI drivers have been initialized.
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
