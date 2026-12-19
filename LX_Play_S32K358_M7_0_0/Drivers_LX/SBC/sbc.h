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
#include "Std_Types.h"
#include "Mcu.h"
/*==================================================================================================
*                              TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
/*!
 * @brief       Initialization stage used to identify the last attempted step.
 */
typedef enum
{
    SBC_INIT_IDLE = 0U,      /* Initialization has not started. */
    SBC_INIT_DRIVER,         /* Initialize the RTD CDD driver. */
    SBC_INIT_ENTER_INIT_FS,  /* Request the INIT_FS state. */
    SBC_INIT_DEVICE,         /* Initialize the FS26 device. */
    SBC_INIT_CHECK_FS0B,     /* Check state, fault error counter and Debug mode. */
    SBC_INIT_RELEASE,        /* Request and verify FS0B release. */
    SBC_INIT_CHECK_NORMAL,   /* Confirm NORMAL_FS and Debug mode exit. */
    SBC_INIT_DONE            /* FS26 initialization completed successfully. */
} Sbc_InitStageType;

/*!
 * @brief       Attribution of the MCU reset to the FS26 RSTB output.
 */
typedef enum
{
    SBC_RSTB_UNDETERMINED = 0U, /* Reset evidence is unavailable or ambiguous. */
    SBC_RSTB_NOT_ATTRIBUTED,    /* MCU reset reason and RSTB_EVENT do not match. */
    SBC_RSTB_ATTRIBUTED         /* MCU external reset and FS26 RSTB event agree. */
} Sbc_RstbAttributionType;

/*!
 * @brief       Device information captured during FS26 initialization.
 * @details     Startup evidence is preserved when reset event flags are cleared.
 *              Read validity is reported by the corresponding Sbc_ResultType.
 */
typedef struct
{
    Sbc_InitStageType       eInitStage;       /* Last attempted initialization stage. */
    uint16                  u16FsStates;      /* Last successfully read FS_STATES during initialization. */
    uint8                   u8FaultCounter;   /* Fault error counter sampled before FS0B release. */
    Mcu_ResetType           eMcuRstReason;    /* MCU reset reason captured at startup. */
    uint16                  u16BootSafeIos1;  /* FS_SAFE_IOS_1 sampled before reset flags are cleared. */
    Sbc_RstbAttributionType eRstbAttr;        /* Result of the startup RSTB attribution. */
} Sbc_InfoType;

/*!
 * @brief       Results of initialization and startup diagnostic operations.
 * @details     E_NOT_OK also indicates an operation that has not been completed.
 */
typedef struct
{
    Std_ReturnType eSbcInit;    /* Result of the complete FS26 initialization. */
    Std_ReturnType eStateRead;  /* Result of the last FS_STATES read during initialization. */
    Std_ReturnType eFaultRead;  /* Result of the fault error counter read. */
    Std_ReturnType eResetRead;  /* Result of the startup FS_SAFE_IOS_1 read. */
    Std_ReturnType eResetClear; /* Result of clearing the reset events, E_OK if none were set. */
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
 * @details     Call every 10 ms from a single cyclic task after Sbc_Init().
 *              Dispatches the 10 ms, 50 ms, 100 ms and 500 ms supervision functions.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
void Sbc_MainFunction(void);

/*!
 * @brief       Copy the saved startup information to the caller.
 * @details     The returned snapshot represents initialization-time data.
 *
 * @param[in]   void
 * @param[out]  pInfo: Destination for the startup information.
 *
 * @return      E_OK:       Snapshot copied.
 *              E_NOT_OK:   Null destination pointer.
 */
Std_ReturnType Sbc_GetInfo(Sbc_InfoType *pInfo);

/*!
 * @brief       Copy the saved initialization and diagnostic results to the caller.
 *
 * @param[in]   void
 * @param[out]  pResult: Destination for the operation results.
 *
 * @return      E_OK:       Results copied.
 *              E_NOT_OK:   Null destination pointer.
 */
Std_ReturnType Sbc_GetResult(Sbc_ResultType *pResult);

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* SBC_H */
