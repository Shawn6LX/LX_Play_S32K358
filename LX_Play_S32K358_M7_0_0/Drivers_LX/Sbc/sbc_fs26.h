/*==================================================================================================
*   Project              : LX_Play_S32K358
*   Platform             : Cortex-M7
*   Board                : FRDM-A-S32K358
*   Peripheral           : SBC (NXP FS26)
*
*   Toolchain            : S32 Design Studio 3.6.10
*   RTD Version          : S32K3_RTD_7_0_0_QLP03_D2512
*   SW  Version          : V1.0
==================================================================================================*/
/**
*   @file       sbc_fs26.h
*   @brief      Device driver of the NXP FS26 SBC (SPI frame, register access, init sequence).
*   @author     Shawn.Liu
*   @version    V1.0
*   @date       2026-12-06
*
*   @details    The FS26 is addressed with 4-byte SPI frames:
*               [FS bit | address[6:1] | R/W] [data MSB] [data LSB] [CRC8].
*               The CRC8 uses the polynomial 0x1D with an initial value of 0xFF
*               (identical to the NXP RTD Sbc_fs26 driver).
*
*   @note       This layer only knows the device. Safety policies (which event is reported on
*               CAN, when the system is shut down) belong to sbc.c.
*
*   @{
*/

#ifndef SBC_FS26_H
#define SBC_FS26_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
*                                         INCLUDE FILES
==================================================================================================*/
#include "Global_Cfg.h"
#include "sbc_cfg.h"
#include "sbc_fs26_regs.h"

/*==================================================================================================
*                              TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
/*! @brief Snapshot of the FS26 status registers used by the SBC monitor. */
typedef struct
{
    uint16 deviceId;        /*!< M_DEVICE_ID                                                */
    uint16 progId;          /*!< M_PROG_ID                                                  */
    uint16 fsStates;        /*!< FS_STATES (state machine + debug/OTP flags)                */
    uint16 grlFlags;        /*!< FS_GRL_FLAGS (global fault flags)                          */
    uint16 diagSafety1;     /*!< FS_DIAG_SAFETY1 (BIST, SPI, watchdog refresh)              */
    uint16 diagSafety2;     /*!< FS_DIAG_SAFETY2 (FCCU, ERRMON)                             */
    uint16 safeIos1;        /*!< FS_SAFE_IOS_1 (RSTB/FS0B request, sense and diagnostics)   */
    uint16 ovuvStatus;      /*!< FS_OVUV_REG_STATUS (voltage monitor flags)                 */
    uint8  faultErrCounter; /*!< FS_I_FSSM.FLT_ERR_CNT                                      */
} SbcFs26_StatusType;

/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/
/*!
 * @brief       Initialize the FS26 driver (transport must be initialized before).
 * @details     Verifies the SPI communication by reading the device/program ID and caches
 *              the current watchdog token.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK     : The FS26 answers with a valid frame.
 *              E_NOT_OK : No valid SPI answer (wrong wiring, wrong mode or SBC not powered).
 */
Std_ReturnType SbcFs26_Init(void);

/*!
 * @brief       Read a register from the main register map.
 * @param[in]   addr    : Register address.
 * @param[out]  pData   : Register value.
 * @return      E_OK / E_NOT_OK.
 */
Std_ReturnType SbcFs26_ReadMainReg(uint8 addr, uint16 *pData);

/*!
 * @brief       Write a register of the main register map.
 * @param[in]   addr    : Register address.
 * @param[in]   data    : Register value.
 * @return      E_OK / E_NOT_OK.
 */
Std_ReturnType SbcFs26_WriteMainReg(uint8 addr, uint16 data);

/*!
 * @brief       Read a register from the fail-safe register map.
 * @param[in]   addr    : Register address.
 * @param[out]  pData   : Register value.
 * @return      E_OK / E_NOT_OK.
 */
Std_ReturnType SbcFs26_ReadFsReg(uint8 addr, uint16 *pData);

/*!
 * @brief       Write a register of the fail-safe register map.
 * @param[in]   addr    : Register address.
 * @param[in]   data    : Register value.
 * @return      E_OK / E_NOT_OK.
 */
Std_ReturnType SbcFs26_WriteFsReg(uint8 addr, uint16 data);

/*!
 * @brief       Configure all FS26 INIT_FS registers (OVUV reactions, FCCU pair, fault error
 *              counter, watchdog window and token).
 * @details     Must be called while the device is in the INIT_FS state.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK / E_NOT_OK.
 */
Std_ReturnType SbcFs26_ConfigureInitFs(void);

/*!
 * @brief       Perform one challenger watchdog refresh and re-synchronize the token.
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK / E_NOT_OK.
 */
Std_ReturnType SbcFs26_WatchdogRefresh(void);

/*!
 * @brief       Close INIT_FS with the first good refresh and release FS0B if required.
 * @param[in]   timeoutMs   : Maximum time to reach the NORMAL_FS state.
 * @param[out]  void
 *
 * @return      E_OK when the device reached the NORMAL_FS state.
 */
Std_ReturnType SbcFs26_EnterNormal(uint32 timeoutMs);

/*!
 * @brief       Release the FS0B safety output.
 * @return      E_OK / E_NOT_OK.
 */
Std_ReturnType SbcFs26_ReleaseFs0b(void);

/*!
 * @brief       Read the FS26 fault error counter (FS_I_FSSM.FLT_ERR_CNT).
 * @param[out]  pCounter : Counter value (0..12).
 * @return      E_OK / E_NOT_OK.
 */
Std_ReturnType SbcFs26_GetFaultErrorCounter(uint8 *pCounter);

/*!
 * @brief       Read the fail-safe state machine state.
 * @param[out]  pState : Value of FS_STATES[4:0].
 * @return      E_OK / E_NOT_OK.
 */
Std_ReturnType SbcFs26_GetState(uint16 *pState);

/*!
 * @brief       Check whether the FS26 is in debug mode.
 * @param[out]  pDebug : TRUE when FS_DBG_MODE is set.
 * @return      E_OK / E_NOT_OK.
 */
Std_ReturnType SbcFs26_IsDebugMode(boolean *pDebug);

/*!
 * @brief       Leave the FS26 debug mode (sets EXIT_DBG_MODE).
 * @return      E_OK / E_NOT_OK.
 */
Std_ReturnType SbcFs26_ExitDebugMode(void);

/*!
 * @brief       Clear the diagnostic flags of the FS26 (voltage, SPI, FCCU, ERRMON).
 * @return      E_OK / E_NOT_OK.
 */
Std_ReturnType SbcFs26_ClearDiagFlags(void);

/*!
 * @brief       Run the ABIST on demand for the configured regulators and wait for the result.
 * @param[out]  pPassed : TRUE when ABIST2 completed and passed.
 * @return      E_OK when the sequence completed (pPassed tells the result), E_NOT_OK on SPI error.
 */
Std_ReturnType SbcFs26_RunAbist(boolean *pPassed);

/*!
 * @brief       RSTB path self-check (SSR-SbcMon-008).
 * @details     Requests RSTB assertion and verifies the internal diagnostic. A working path
 *              resets the MCU, therefore the caller must handle the boot-loop break.
 *
 * @param[out]  pPassed : TRUE when no path fault is reported.
 * @return      E_OK / E_NOT_OK.
 */
Std_ReturnType SbcFs26_CheckRstbPath(boolean *pPassed);

/*!
 * @brief       FS0B path self-check (SSR-SbcMon-010).
 * @details     Requests FS0B assertion, verifies the internal diagnostic and releases FS0B again.
 *
 * @param[out]  pPassed : TRUE when no path fault is reported.
 * @return      E_OK / E_NOT_OK.
 */
Std_ReturnType SbcFs26_CheckFs0bPath(boolean *pPassed);

/*!
 * @brief       Get the last raw SPI response.
 * @return      32-bit raw frame.
 */
uint32 SbcFs26_GetLastResponse(void);

/*!
 * @brief       Get the cached challenger watchdog token.
 * @return      Token read after the last refresh.
 */
uint16 SbcFs26_GetWatchdogToken(void);

/*!
 * @brief       Preview the answer of the current token (no SPI access).
 * @return      Answer that the next refresh would write into FS_WD_ANSWER.
 */
uint16 SbcFs26_GetWatchdogAnswer(void);

/*!
 * @brief       Get the number of SPI frames rejected since reset (CRC or timeout).
 * @return      Error counter.
 */
uint32 SbcFs26_GetSpiErrorCount(void);

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* SBC_FS26_H */
