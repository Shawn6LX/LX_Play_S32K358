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
*   @file       sbc_cfg.h
*   @brief      Compile time configuration of the SBC (FS26) module.
*   @author     Shawn.Liu
*   @version    V1.0
*   @date       2026-12-06
*
*   @details    All hardware bindings and safety parameters are centralized here so that the
*               module can be adapted to a different board without touching the logic.
*
*   @note       The default values target the FRDM-A-S32K358 (FS26 SBC, SPI on LPSPI0).
*               They are derived from the NXP S32K3X8EVB-Q289 reference design the FRDM board is
*               based on. Verify them against the FRDM-A-S32K358 schematic (UM12541) before
*               enabling the intrusive self-checks (RSTB/FS0B path checks, FCCU monitoring).
*
*   @{
*/

#ifndef SBC_CFG_H
#define SBC_CFG_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/
/*--------------------------------------------------------------------------------------------------
| Module enable                                                                                   |
--------------------------------------------------------------------------------------------------*/
#define SBC_CFG_ENABLE                          (STD_ON)

/*--------------------------------------------------------------------------------------------------
| Hardware binding - SPI (FS26 is connected to LPSPI0 on the reference design)                    |
|                                                                                                 |
| SIUL2 MSCR index = port * 32 + pin : PTA15=15, PTA16=16, PTB0=32, PTB1=33, PTC8=72, PTC9=73   |
|   LPSPI0_SOUT = PTB1 (33), LPSPI0_PCS0 = PTB0 (32)                                             |
|   LPSPI0_SCK  = PTC8 (72), LPSPI0_SIN  = PTC9 (73)                                             |
--------------------------------------------------------------------------------------------------*/
#define SBC_CFG_LPSPI_UNIT                      (0U)        /*!< LPSPI0                          */
#define SBC_CFG_LPSPI_BAUDRATE                  (1000000U)  /*!< FS26 supports up to 10 MHz      */
#define SBC_CFG_LPSPI_TIMEOUT_LOOPS             (200000U)   /*!< Polling timeout of one frame    */
#define SBC_CFG_LPSPI_FUNCTIONAL_CLOCK_HZ       (80000000U) /*!< LPSPI0 clock from the clock tree,
                                                                 used when the Clock_Ip frequency
                                                                 API is not generated              */

#define SBC_CFG_LPSPI_PIN_MUX                   (1U)        /*!< ALT1 = LPSPI0 function          */
#define SBC_CFG_LPSPI_CPOL                      (0U)        /*!< FS26 SPI mode 0: idle low       */
#define SBC_CFG_LPSPI_CPHA                      (0U)        /*!< FS26 SPI mode 0: sample leading */
#define SBC_CFG_LPSPI_PIN_SOUT                  (33U)       /*!< PTB1, ALT1 = LPSPI0_SOUT        */
#define SBC_CFG_LPSPI_PIN_PCS0                  (32U)       /*!< PTB0, ALT1 = LPSPI0_PCS0        */
#define SBC_CFG_LPSPI_PIN_SCK                   (72U)       /*!< PTC8, ALT1 = LPSPI0_SCK         */
#define SBC_CFG_LPSPI_PIN_SIN                   (73U)       /*!< PTC9, ALT1 = LPSPI0_SIN         */

/*--------------------------------------------------------------------------------------------------
| Hardware binding - FCCU EOUT pins (only used when SBC_CFG_FCCU_ENABLE == STD_ON)                |
|   PTA2 = FCCU_ERR0, PTA3 = FCCU_ERR1 (ALT1, see generated Port_Cfg.h)                          |
--------------------------------------------------------------------------------------------------*/
#define SBC_CFG_FCCU_ERR0_PIN                   (2U)        /*!< PTA2, ALT1 = FCCU_ERR0          */
#define SBC_CFG_FCCU_ERR1_PIN                   (3U)        /*!< PTA3, ALT1 = FCCU_ERR1          */
#define SBC_CFG_FCCU_PIN_MUX                    (1U)        /*!< ALT1                            */

/*--------------------------------------------------------------------------------------------------
| Feature switches                                                                                |
|                                                                                                 |
| The intrusive checks are OFF by default: they are fully implemented but must be enabled only    |
| after the SBC wiring has been validated on the target board (see README.md, bring-up notes).    |
|   - SBC_CFG_RSTB_PATH_CHECK : asserts RSTB on purpose -> the MCU is reset once.                 |
|   - SBC_CFG_FS0B_PATH_CHECK : asserts the safety output FS0B, which may control external loads. |
|   - SBC_CFG_FCCU_ENABLE     : FS26 FCCU pair monitoring must see a valid bi-stable pattern;      |
|                               a wrong polarity makes the SBC reset the MCU in a loop.           |
--------------------------------------------------------------------------------------------------*/
#ifndef SBC_CFG_RSTB_PATH_CHECK
    #define SBC_CFG_RSTB_PATH_CHECK             (STD_OFF)
#endif
#ifndef SBC_CFG_FS0B_PATH_CHECK
    #define SBC_CFG_FS0B_PATH_CHECK             (STD_OFF)
#endif
#ifndef SBC_CFG_FCCU_ENABLE
    #define SBC_CFG_FCCU_ENABLE                 (STD_OFF)
#endif
#ifndef SBC_CFG_ABIST_ON_DEMAND
    #define SBC_CFG_ABIST_ON_DEMAND             (STD_OFF)   /*!< enable when the used rails
                                                                 are known (SSR-SbcMon-018)       */
#endif
#define SBC_CFG_CLEAR_FAULTS_AT_INIT            (STD_ON)
#define SBC_CFG_EXIT_DEBUG_MODE                 (STD_ON)    /*!< SSR-SbcMon-012                 */
#define SBC_CFG_RELEASE_FS0B                    (STD_ON)    /*!< release FS0B after a good init */

/*--------------------------------------------------------------------------------------------------
| Scheduling - SBC_MainFunction() is called by the 10 ms task                                      |
--------------------------------------------------------------------------------------------------*/
#define SBC_CFG_TASK_PERIOD_MS                  (10U)
#define SBC_CFG_WD_PERIOD_MS                    (64U)       /*!< SSR-SbcMon-015 (FTTI 100 ms)    */
#define SBC_CFG_WD_REFRESH_MS                   (40U)       /*!< refresh inside the 64 ms window */
#define SBC_CFG_WD_RECOVERY_MS                  (64U)
#define SBC_CFG_TEMP_PERIOD_MS                  (100U)      /*!< SSR-SbcMon-020                 */
#define SBC_CFG_FS0B_PERIOD_MS                  (500U)      /*!< SSR-SbcMon-002                 */
#define SBC_CFG_OVUV_PERIOD_MS                  (10U)       /*!< SSR-SbcMon-014 (FTTI 100 ms)    */

/*--------------------------------------------------------------------------------------------------
| Thresholds                                                                                      |
--------------------------------------------------------------------------------------------------*/
#define SBC_CFG_CRC_ERR_CONSECUTIVE             (3U)        /*!< SSR-SbcMon-019 SbcMon_CrcCnt   */
#define SBC_CFG_TEMP_OVT_CONSECUTIVE            (7U)        /*!< SSR-SbcMon-020                 */
#define SBC_CFG_WD_FAULT_CNT_THRESHOLD          (3U)        /*!< SSR-SbcMon-016                 */
#define SBC_CFG_RESET_CNT_THRESHOLD             (6U)        /*!< SSR-SbcMon-009                 */

/*--------------------------------------------------------------------------------------------------
| FS26 device configuration                                                                       |
--------------------------------------------------------------------------------------------------*/
/* Watchdog: challenger watchdog, error/refresh limits and reaction. */
#define SBC_CFG_FS26_WD_ERR_LIMIT               (0x0U)      /*!< 0 = 8 consecutive errors       */
#define SBC_CFG_FS26_WD_RFR_LIMIT               (0x1U)      /*!< 1 = 4 missing refreshes        */
#define SBC_CFG_FS26_WD_FS_REACTION             (0x2U)      /*!< 2 = RSTB + FS0B                */

/* Fault error counter (SIR_78): limit 6, reaction RSTB+FS0B. */
#define SBC_CFG_FS26_FLT_ERR_CNT_LIMIT          (0x1U)      /*!< 1 = limit of 6 faults          */
#define SBC_CFG_FS26_FLT_ERR_REACTION           (0x2U)      /*!< 2 = RSTB + FS0B                */
#define SBC_CFG_FS26_RSTB_DURATION              (0x0U)      /*!< 0 = 10 ms                      */
#define SBC_CFG_FS26_BACKUP_FS0B                (0x0U)      /*!< 0 = no backup safety path      */

/* FCCU inputs of the FS26 (FS_I_SAFE_INPUTS).                                           */
/* The pair monitoring is only enabled together with the MCU side FCCU configuration,     */
/* otherwise the FS26 would see an invalid bi-stable pattern and reset the MCU in a loop. */
#if (SBC_CFG_FCCU_ENABLE == STD_ON)
    #define SBC_CFG_FS26_FCCU_CFG               (0x1U)      /*!< 1 = FCCU1/FCCU2 pair            */
#else
    #define SBC_CFG_FS26_FCCU_CFG               (0x0U)      /*!< 0 = no FCCU monitoring          */
#endif
#define SBC_CFG_FS26_FCCU12_FLT_POL             (0x1U)      /*!< 1 = fault on FCCU1=1 or FCCU2=0 */
#define SBC_CFG_FS26_FCCU12_FLT_POL             (0x1U)      /*!< 1 = fault on FCCU1=1 or FCCU2=0 */
#define SBC_CFG_FS26_FCCU12_FS_REACTION         (0x1U)      /*!< 1 = RSTB + FS0B                */
#define SBC_CFG_FS26_FCCU12_FILT                (0x1U)      /*!< 1 = 6 us filter                */
#define SBC_CFG_FS26_ERRMON_FS_REACTION         (0x1U)      /*!< 1 = RSTB + FS0B                */
#define SBC_CFG_FS26_ERRMON_ACK_TIME            (0x1U)      /*!< 1 = 8 ms                       */
#define SBC_CFG_FS26_ERRMON_FLT_POL             (0x1U)      /*!< 1 = high                        */

/* ABIST on demand: bit per regulator (VPRE, CORE, LDO1, LDO2, TRK1, TRK2, REF, EXT). */
#define SBC_CFG_FS26_ABIST2_MASK                (0x00FFU)

/* Voltage monitor reaction: 2 bits per rail (0 = none, 1 = FS0B, 2 = RSTB+FS0B).
 * All rails react with RSTB+FS0B (0x2 each) -> 0xAAAA, as required by SSR-SbcMon-014. */
#define SBC_CFG_FS26_OVUV_REACTION1             (0xAAAAU)
#define SBC_CFG_FS26_OVUV_REACTION2             (0xAAAAU)

/*--------------------------------------------------------------------------------------------------
| Debug output                                                                                    |
--------------------------------------------------------------------------------------------------*/
#define SBC_CFG_USE_CLI_LOG                     (STD_ON)    /*!< relay events to the CLI console */

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* SBC_CFG_H */
