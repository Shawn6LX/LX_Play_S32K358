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
*   @file       sbc.h
*   @brief      SBC (FS26) monitor module of LX_Play_S32K358.
*   @author     Shawn.Liu
*   @version    V1.0
*   @date       2026-12-06
*
*   @details    Implements the SSR-SbcMon-001 .. -020 requirements of SBC_Reqs_List.xlsx on
*               core 0:
*
*               Startup (SBC_Init):
*                 -001 reset reason (RSTB event) and CAN notification hook
*                 -004 external watchdog enable
*                 -005/006 FCCU bi-stable protocol and polarity
*                 -007 FCCU configuration after each RSTB release
*                 -008 RSTB path self-check (optional, see sbc_cfg.h)
*                 -009 reset/fault counter check (limit 6) and shutdown
*                 -010 FS0B path self-check (optional, see sbc_cfg.h)
*                 -011 fault error counter configuration
*                 -012 debug mode check and shutdown
*                 -013 external watchdog monitoring enable
*                 -018 ABIST self-test and shutdown on failure
*
*               Runtime (SBC_MainFunction, 10 ms task):
*                 -002 FS0B monitor every 500 ms
*                 -003 SPI safety diagnostics after every watchdog refresh
*                 -014 power supply rails monitor every 10 ms
*                 -015 challenger watchdog refresh
*                 -016 watchdog fault counter monitor
*                 -017 internal faults to the SBC through FCCU1/FCCU2
*                 -019 SPI CRC consecutive error monitor
*                 -020 SBC die temperature monitor
*
*               Events are reported through the weak function SBC_ReportEvent(), which the
*               application can override to transmit them on CAN. The CAN driver is not part of
*               this project yet, therefore the default implementation logs to the CLI console.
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
#include "sbc_cfg.h"

/*==================================================================================================
*                              TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
/*! @brief Module state. */
typedef enum
{
    SBC_STATE_UNINIT = 0,   /*!< SBC_Init() not called yet                                      */
    SBC_STATE_INIT,         /*!< Startup sequence in progress                                  */
    SBC_STATE_RUN,          /*!< Monitoring active                                             */
    SBC_STATE_SAFE_STATE    /*!< A safety reaction was requested, monitoring stopped           */
} SBC_StateType;

/*! @brief Events reported by the SBC module. */
typedef enum
{
    SBC_EVENT_NONE = 0,             /*!< Not an event                                          */
    SBC_EVENT_RESET_CAUSE_RSTB,     /*!< SSR-SbcMon-001: reset caused by RSTB                   */
    SBC_EVENT_FS0B_ASSERTED,        /*!< SSR-SbcMon-002: FS0B asserted at runtime               */
    SBC_EVENT_SPI_DIAGNOSTIC,       /*!< SSR-SbcMon-003: SPI safety diagnostic error           */
    SBC_EVENT_RSTB_PATH_FAILURE,    /*!< SSR-SbcMon-008: RSTB path self-check failed            */
    SBC_EVENT_FS0B_PATH_FAILURE,    /*!< SSR-SbcMon-010: FS0B path self-check failed            */
    SBC_EVENT_ABIST_FAILURE,        /*!< SSR-SbcMon-018: BIST failure                           */
    SBC_EVENT_SPI_CRC_WARNING,      /*!< SSR-SbcMon-019: consecutive SPI CRC errors            */
    SBC_EVENT_OVERTEMPERATURE,      /*!< SSR-SbcMon-020: SBC overtemperature                    */
    SBC_EVENT_POWER_RAIL,           /*!< SSR-SbcMon-014: SBC voltage rail out of range          */
    SBC_EVENT_WD_FAULT_COUNTER,     /*!< SSR-SbcMon-016: watchdog fault counter above threshold */
    SBC_EVENT_WD_REFRESH_ERROR,     /*!< SSR-SbcMon-015: watchdog refresh rejected              */
    SBC_EVENT_RESET_COUNT_EXCEEDED, /*!< SSR-SbcMon-009: fault/reset counter above 6            */
    SBC_EVENT_DEBUG_MODE,           /*!< SSR-SbcMon-012: SBC in debug mode                      */
    SBC_EVENT_FCCU_CONFIG,          /*!< SSR-SbcMon-005/006/007: FCCU configuration issue        */
    SBC_EVENT_COMMUNICATION,        /*!< SPI communication with the SBC failed                  */
    SBC_EVENT_COUNT
} SBC_EventType;

/*! @brief Runtime status of the SBC module (for diagnostics / CLI). */
typedef struct
{
    SBC_StateType state;            /*!< Module state                                          */
    boolean initComplete;           /*!< Startup sequence finished                             */
    boolean resetCauseRstb;         /*!< The last reset was caused by the FS26 RSTB (SSR-001)  */
    uint32 eventCount;              /*!< Number of events raised since reset                   */
    SBC_EventType lastEvent;        /*!< Last event                                            */
    uint16 lastDetail;              /*!< Detail of the last event (register snapshot)          */
    uint32 spiErrorCount;           /*!< Rejected SPI frames                                   */
    uint8 faultErrCounter;          /*!< Last FS_I_FSSM fault error counter value              */
    uint16 lastStates;              /*!< Last FS_STATES                                        */
    uint16 lastGrlFlags;            /*!< Last FS_GRL_FLAGS                                     */
    uint16 lastDiagSafety1;         /*!< Last FS_DIAG_SAFETY1                                  */
    uint16 lastDiagSafety2;         /*!< Last FS_DIAG_SAFETY2                                  */
    uint16 lastSafeIos1;            /*!< Last FS_SAFE_IOS_1                                    */
    uint16 lastOvuvStatus;          /*!< Last FS_OVUV_REG_STATUS                               */
} SBC_StatusType;

/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/
/*!
 * @brief       Initialize the SBC module and run the safety startup sequence.
 * @details     Must be called once from the initialization phase (Sysctrl_Init), after the
 *              clock tree and the OsIf timer are available. Non blocking failure: on a
 *              communication error the state machine stays in SAFE_STATE and the reason is
 *              reported, the rest of the application keeps running.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
void SBC_Init(void);

/*!
 * @brief       Periodic SBC monitor, call every 10 ms from the OS task.
 * @details     Schedules the watchdog refresh and all periodic monitors based on
 *              SBC_CFG_*_PERIOD_MS. The function is non blocking.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
void SBC_MainFunction(void);

/*!
 * @brief       Enter the safe state: assert FS0B, report the event and stop monitoring.
 * @details     The FS26 watchdog is no longer refreshed, therefore the SBC will assert RSTB.
 *              This function does not return.
 *
 * @param[in]   reason  : Event to report.
 * @param[in]   detail  : Event detail (register snapshot).
 * @param[out]  void
 *
 * @return      void
 */
void SBC_Shutdown(SBC_EventType reason, uint16 detail);

/*!
 * @brief       Report an SBC event (weak, can be overridden by the application).
 * @details     The default implementation increments internal counters and, when
 *              SBC_CFG_USE_CLI_LOG is STD_ON, prints the event on the CLI console.
 *              When the CAN driver is available, override this function to transmit the
 *              SSR-SbcMon fault/warning messages.
 *
 * @param[in]   event   : Event type.
 * @param[in]   detail  : Event detail.
 * @param[out]  void
 *
 * @return      void
 */
void SBC_ReportEvent(SBC_EventType event, uint16 detail);

/*!
 * @brief       Get the current status of the SBC module.
 * @param[out]  pStatus : Status snapshot.
 * @return      E_OK / E_NOT_OK when pStatus is NULL_PTR.
 */
Std_ReturnType SBC_GetStatus(SBC_StatusType *pStatus);

/*!
 * @brief       Read one SBC register through the FS26 driver (diagnostics only).
 * @param[in]   isFailSafe : TRUE for the fail-safe register map.
 * @param[in]   addr       : Register address.
 * @param[out]  pData      : Register value.
 * @return      E_OK / E_NOT_OK.
 */
Std_ReturnType SBC_ReadRegister(boolean isFailSafe, uint8 addr, uint16 *pData);

/*!
 * @brief       Write one SBC register through the FS26 driver (debug / learning only).
 * @details     This bypasses every safety check of the module. Writing a safety register can
 *              assert FS0B/RSTB or invalidate the watchdog, use it only from a debug console.
 *
 * @param[in]   isFailSafe : TRUE for the fail-safe register map.
 * @param[in]   addr       : Register address.
 * @param[in]   data       : Register value.
 * @return      E_OK / E_NOT_OK.
 */
Std_ReturnType SBC_WriteRegister(boolean isFailSafe, uint8 addr, uint16 data);

/*!
 * @brief       Get a printable name of an SBC event.
 * @param[in]   event : Event type.
 * @return      Constant string, never NULL_PTR.
 */
const char * SBC_GetEventName(SBC_EventType event);

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* SBC_H */
