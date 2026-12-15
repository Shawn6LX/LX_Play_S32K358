/*==================================================================================================
*   Project              : LX_Play_S32K358
*   Platform             : Cortex-M7
*   Board                : FRDM-A-S32K358
*   Peripheral           : SBC (FS26), OpenSDA, J-Tag, Buttons, LED, SD Card, Type-C USB...
*
*   Toolchain            : S32 Design Studio 3.6.10
*   RTD Version          : S32K3_RTD_7_0_0_QLP03_D2512
*   SW  Version          : V2.0.0
==================================================================================================*/
/**
*   @file       sbc.h
*   @brief      FS26 system basis chip monitor, built on the RTD CDD_Sbc_fs26 driver.
*   @details    The module does not drive the SPI bus by itself. Every access goes
*               through the RTD interfaces of CDD_Sbc_fs26:
*                 - Sbc_fs26_Init / Sbc_fs26_InitDevice        (Integration Manual, ch. 4.1)
*                 - Sbc_fs26_WdRefresh                          (watchdog challenger)
*                 - Sbc_fs26_ReadRegister / WriteRegister       (register level access)
*                 - Sbc_fs26_GetFaultErrorCounterValue          (fault error counter)
*                 - Sbc_fs26_FsxbRelease                        (FS0B release sequence)
*                 - Sbc_fs26_SetOperatingMode / SetAmux / SetLDT / SetWakeup / SetRegulatorState
*                 - Sbc_fs26_GetDeviceState / PerformAbist2Check
*               Only the requirement driven supervision around those calls lives here.
*               The requirements are taken from Docs/SBC_Reqs_List.xlsx, each function
*               carries the matching SSR-SbcMon-xxx identifier.
*   @author     Shawn.Liu
*   @version    V2.0
*   @date       2026-12-14
*
*   @{
*/

#ifndef  __SBC_H
#define  __SBC_H

#ifdef __cplusplus
extern "C" {
#endif
/*==================================================================================================
*                                         INCLUDE FILES
==================================================================================================*/
#include "Global_Cfg.h"
#include "CDD_Sbc_fs26.h"
#include "CDD_Sbc_fs26_Regs.h"
/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/
/**
* @brief   Compile in the SBC monitor at all.
*/
#define SBC_MODULE_ENABLE                   (STD_ON)

/**
* @brief   Close the INIT_FS window and start the FS26 watchdog inside Sbc_Init().
* @details SSR-SbcMon-004 / SSR-SbcMon-013. Sbc_fs26_InitDevice() sends the first
*          watchdog refresh, which closes INIT_FS and activates the window in
*          FS_WDW_DURATION. From that moment the SBC asserts RSTB / FS0B when a
*          refresh is late, so the module refuses to do it unless the service
*          period can meet the window (see the compile time check below).
*          Keep it STD_OFF to explore the device through the CLI while the
*          watchdog window is still shorter than the task period.
*/
#define SBC_INIT_DEVICE                     (STD_OFF)

/**
 * @brief Maximum Duration allowed for Async SPI complete before a timeout is reported.
 */
#define SBC_ASYNC_TIMEOUT_MS                (SBC_FS26_ASYNC_TIMEOUT_U32/1000U)

/**
* @brief   Period in ms of the task that calls Sbc_MainFunction().
*/
#define SBC_WDG_SERVICE_PERIOD_MS           (10U)

/**
* @brief   Watchdog window programmed in the CDD configuration (FS_WDW_DURATION).
* @details Keep in sync with Sbc_fs26_xConfig.xInitConfig->xWdwDurationReg.u16WdwPeriod.
*          The generated configuration currently uses SBC_FS26_FS_WDW_PERIOD_3MS.
*/
#define SBC_WDG_WINDOW_MS                   (3U)

/**
* @brief   Requested watchdog refresh period. Must stay below half the window.
*/
#define SBC_WDG_REFRESH_MS                  (1U)

/**
* @brief   Refresh the watchdog from Sbc_MainFunction(). SSR-SbcMon-015.
*/
#define SBC_WDG_AUTO_REFRESH                (STD_ON)

/**
* @brief   Run the RSTB path self-check once the device is in NORMAL_FS.
* @details SSR-SbcMon-008. The check requests RSTB through SPI, so the MCU is
*          reset on purpose. Keep STD_OFF until the boot flow can tolerate it.
*/
#define SBC_RSTB_PATH_CHECK                 (STD_OFF)

/**
* @brief   Run the FS0B path self-check once the device is in NORMAL_FS.
* @details SSR-SbcMon-010. Asserts FS0B through SPI for the duration of the check.
*/
#define SBC_FS0B_PATH_CHECK                 (STD_OFF)

/**
* @brief   Launch ABIST2 on demand at start-up. SSR-SbcMon-018.
* @details Requires SBC_FS26_ABIST2_CHECK_API = STD_ON in the CDD configuration.
*/
#define SBC_ABIST2_AT_STARTUP               (STD_OFF)

/**
* @brief   Supervision periods, taken from the fault tolerant time intervals.
*/
#define SBC_FS0B_MONITOR_MS                 (500U)      /* SSR-SbcMon-002 */
#define SBC_FAULT_MONITOR_MS                (100U)      /* SSR-SbcMon-016 */
#define SBC_TSD_MONITOR_MS                  (100U)      /* SSR-SbcMon-020 */

/**
* @brief   Consecutive event limits.
*/
#define SBC_TSD_LIMIT                       (7U)        /* SSR-SbcMon-020 */
#define SBC_CRC_LIMIT                       (3U)        /* SSR-SbcMon-019 */

/**
* @brief   Fault error counter limit programmed in FS_I_FSSM (SSR-SbcMon-011).
* @details Keep in sync with xInitConfig->xFssmReg.u16FltErrCntLimit
*          (the generated configuration uses SBC_FS26_FS_FLT_ERR_CNT_LIMIT_6).
*/
#define SBC_FAULT_COUNTER_LIMIT             (6U)

/**
* @brief   Expected DEV_ID of the on-board device (PFS2613HMDGVAD).
*/
#define SBC_DEV_ID_EXPECTED_U8              (0x10U)

/**
* @brief   Keys used by the RSTB path self-check, see IM chapter 6.3.1.
*/
#define SBC_RSTB_KEY_U16                    (0x1234U)
#define SBC_RSTB_I_KEY_U16                  (0x4321U)

/**
* @brief   TRUE when the service task can meet the configured watchdog window.
*/
#define SBC_WDG_SERVABLE                    ((boolean)(SBC_WDG_WINDOW_MS > (2U * SBC_WDG_SERVICE_PERIOD_MS)))

/**
* @brief   Reject a configuration that would reset the MCU in a loop.
*/
#if (STD_ON == SBC_INIT_DEVICE) && (SBC_WDG_WINDOW_MS <= (2U * SBC_WDG_SERVICE_PERIOD_MS))
#error "SBC_INIT_DEVICE needs SBC_WDG_WINDOW_MS > 2 * SBC_WDG_SERVICE_PERIOD_MS. Enlarge FS_WDW_PERIOD in the CDD configuration (128 ms is a good bring-up value) or keep SBC_INIT_DEVICE = STD_OFF."
#endif
/*==================================================================================================
*                              TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
/*!
 * @brief   Reset cause of the MCU, SSR-SbcMon-001.
 * @details Only SBC_RESET_PIN_RSTB (MCU_F_EXR_RESET, the RSTB pin) means the SBC
 *          reset the MCU. The FS26 RSTB_EVENT bit is a latched event and is set at
 *          every FS26 power-up as well, so it cannot answer the question alone.
 */
typedef enum
{
    SBC_RESET_UNKNOWN = 0U,     /*!< Mcu_GetResetReason was undefined, or the MCU is not initialized. */
    SBC_RESET_PIN_RSTB,         /*!< External reset through the RSTB pin, FS26. */
    SBC_RESET_DEBUG,            /*!< JTAG reset or debug functional reset, debugger. */
    SBC_RESET_SOFTWARE,         /*!< Software functional or destructive reset. */
    SBC_RESET_POWER_ON,         /*!< Power-on reset. */
    SBC_RESET_MULTIPLE,         /*!< More than one reset source logged. */
    SBC_RESET_OTHER             /*!< Any other reset source. */
} Sbc_ResetCauseType;

/*!
 * @brief   Snapshot of the SBC monitor.
 */
typedef struct
{
    Std_ReturnType          eInitResult;        /*!< Result of Sbc_fs26_Init. */
    Std_ReturnType          eInitDeviceResult;  /*!< Result of Sbc_fs26_InitDevice, E_NOT_OK when skipped. */
    Sbc_fs26_DeviceState    eDevState;          /*!< Last FS_STATES decoded state. */
    uint16                  u16DeviceId;        /*!< M_DEVICEID, see SBC_FS26_M_DEV_ID_MASK. */
    uint16                  u16ProgId;          /*!< M_PROGID. */
    uint16                  u16GrlFlags;        /*!< Last FS_GRL_FLAGS. */
    uint16                  u16SafeIos1;        /*!< Last FS_SAFE_IOS_1. */
    uint16                  u16SafeInputs;      /*!< Last FS_I_SAFE_INPUTS, FCCU configuration evidence. */
    uint16                  u16ComFlg;          /*!< Last M_COM_FLG. */
    uint16                  u16TsdFlg;          /*!< Last M_TSD_FLG. */
    uint8                   u8FaultCounter;     /*!< Last fault error counter value. */
    boolean                 bWatchdogEnabled;   /*!< TRUE once INIT_FS has been closed. */
    boolean                 bRSTBEvent;         /*!< FS26 RSTB_EVENT (latched). */
    boolean                 bExtRSTB;           /*!< FS26 External Reset. */
    Sbc_ResetCauseType      eResetCause;        /*!< SSR-SbcMon-001: reset cause from Mcu_GetResetReason(). */
    boolean                 bInitDeviceRequested; /*!< TRUE once Sbc_fs26_InitDevice was called. */
    boolean                 bDebugMode;         /*!< SSR-SbcMon-012: sample was taken in debug entry. */
    boolean                 bRstbPathChecked;   /*!< SSR-SbcMon-008 done. */
    boolean                 bRstbPathOk;        /*!< SSR-SbcMon-008 result. */
    boolean                 bFs0bPathChecked;   /*!< SSR-SbcMon-010 done. */
    boolean                 bFs0bPathOk;        /*!< SSR-SbcMon-010 result. */
    boolean                 bCrcAlarm;          /*!< SSR-SbcMon-019: too many consecutive SPI CRC errors. */
    boolean                 bTsdAlarm;          /*!< SSR-SbcMon-020: thermal warning persisted. */
    boolean                 bFaultLimitReached; /*!< SSR-SbcMon-016: fault counter reached the limit. */
    boolean                 bRailAlarm;         /*!< SSR-SbcMon-014: voltage monitoring reported a fault. */
    uint32                  u32RefreshCnt;      /*!< Watchdog refreshes requested. */
    uint32                  u32RefreshErrCnt;   /*!< Watchdog refreshes refused or reported bad. */
    uint32                  u32GrlFaultCnt;     /*!< Refreshes after which FS_GRL_FLAGS was not zero. */
    uint32                  u32CrcErrStreak;    /*!< Current consecutive SPI error streak. */
    uint32                  u32CrcErrCnt;       /*!< Total SPI error samples. */
    uint32                  u32Fs0bAssertCnt;   /*!< FS0B assertions seen by the 500 ms monitor. */
    uint32                  u32TsdStreak;       /*!< Current consecutive thermal warning streak. */
} Sbc_InfoType;
/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/
/*!
 * @brief       Initialise the FS26 driver and the supervision.
 * @details     Integration Manual chapter 4.1 order: MCU, Port, Mcl and Spi are up
 *              before this call, then Sbc_fs26_Init() -> (optional InitDevice()).
 *              Reads the identification, the reset cause, the fail-safe flags and
 *              the FCCU configuration, then optionally closes INIT_FS.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
void Sbc_Init(void);

/*!
 * @brief       Reset cause of the MCU. SSR-SbcMon-001.
 * @details     Sampled once in Sbc_Init() from Mcu_GetResetReason(). Only
 *              SBC_RESET_PIN_RSTB (MCU_F_EXR_RESET) means the MCU was reset by
 *              the FS26 RSTB pin. A debugger reset (Debug_RAM) gives
 *              SBC_RESET_DEBUG, a cold start gives SBC_RESET_POWER_ON.
 *
 * @param[in]   void
 * @param[out]  pCause: reset cause.
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_GetResetCause(Sbc_ResetCauseType *pCause);

/*!
 * @brief       Text of a reset cause.
 *
 * @param[in]   eCause: reset cause.
 * @param[out]  void
 *
 * @return      Read only string, never NULL_PTR.
 */
const char *Sbc_ResetCauseName(Sbc_ResetCauseType eCause);

/*!
 * @brief       Clear the latched FS26 reset event flags (RSTB_EVENT, EXT_RSTB).
 * @details     FS_SAFE_IOS_1 is clear-on-write: writing '1' clears the latched
 *              event bit. Sbc_Init() samples the flags first and calls this
 *              afterwards, so a set flag at the next boot means a new reset event
 *              since the clear. Note the FS26 asserts RSTB at its own power-up as
 *              well, so the first boot after power-on will always read 1.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_ClearResetFlags(void);

/*!
 * @brief       Cyclic supervision, call it from the SBC task.
 * @details     One call performs, at the configured periods: watchdog refresh plus
 *              safety diagnostic read (SSR-SbcMon-003/015/019), FS0B monitor
 *              (SSR-SbcMon-002), fault error counter monitor (SSR-SbcMon-016),
 *              thermal monitor (SSR-SbcMon-020) and the deferred path self-checks
 *              (SSR-SbcMon-008/010).
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
void Sbc_MainFunction(void);

/*!
 * @brief       Refresh the external watchdog once.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK when the SBC accepted the refresh, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_RefreshWatchdog(void);

/*!
 * @brief       Close the INIT_FS window and start the watchdog.
 * @details     Wrapper around Sbc_fs26_InitDevice() that refuses to run when the
 *              task period cannot meet the configured window.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK when the device reached NORMAL_FS, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_CloseInitFs(void);

/*!
 * @brief       Disable the watchdog, debug only.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_DisableWatchdog(void);

/*!
 * @brief       Read one FS26 register through the RTD driver.
 *
 * @param[in]   bIsFailSafe: TRUE for the fail-safe map, FALSE for the main map.
 * @param[in]   u8Addr: register address.
 * @param[out]  pData: register content.
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_ReadReg(boolean bIsFailSafe, uint8 u8Addr, uint16 *pData);

/*!
 * @brief       Write one FS26 register through the RTD driver.
 *
 * @param[in]   bIsFailSafe: TRUE for the fail-safe map, FALSE for the main map.
 * @param[in]   u8Addr: register address.
 * @param[in]   u16Data: value to write.
 * @param[out]  void
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_WriteReg(boolean bIsFailSafe, uint8 u8Addr, uint16 u16Data);

/*!
 * @brief       Read the fault error counter. SSR-SbcMon-011/016.
 *
 * @param[in]   void
 * @param[out]  pCounter: counter value.
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_GetFaultCounter(uint8 *pCounter);

/*!
 * @brief       Release the fail-safe outputs (FS0B) through the RTD sequence.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK when the SBC accepted the release, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_ReleaseFs0b(void);

/*!
 * @brief       RSTB path self-check. SSR-SbcMon-008.
 * @details     Follows the sequence documented in the Integration Manual: a key is
 *              stored in M_MEMORY0, RSTB is requested through FS_SAFE_IOS_1 and the
 *              key is read back after the reset. The call resets the MCU on purpose
 *              when the key is not yet present.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK when the path was proven, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_RstbPathCheck(void);

/*!
 * @brief       FS0B path self-check. SSR-SbcMon-010.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK when the path was proven, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_Fs0bPathCheck(void);

/*!
 * @brief       Read the whole supervision snapshot.
 *
 * @param[in]   void
 * @param[out]  pInfo: destination, must not be NULL_PTR.
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_GetInfo(Sbc_InfoType *pInfo);

/*!
 * @brief       Text of a device state, for logging and CLI output.
 *
 * @param[in]   eState: device state.
 * @param[out]  void
 *
 * @return      Read only string, never NULL_PTR.
 */
const char *Sbc_StateName(Sbc_fs26_DeviceState eState);

#ifdef __cplusplus
}
#endif

/** @} */

#endif /*  __SBC_H */
