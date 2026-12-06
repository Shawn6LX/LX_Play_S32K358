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
*   @file       sbc_fs26_regs.h
*   @brief      Register map of the NXP FS26 SBC, subset used by the LX SBC module.
*   @author     Shawn.Liu
*   @version    V1.0
*   @date       2026-12-06
*
*   @details    Register addresses and bit fields are taken from the FS26 safety manual /
*               datasheet and match the NXP RTD Sbc_fs26 driver
*               (CDD_Sbc_fs26_Regs.h, S32K3_RTD_7_0_0).
*
*   @note       Only the registers needed by the SBC monitor of LX_Play_S32K358 are listed.
*               Registers marked "FS_" are in the fail-safe register map, registers marked
*               "M_" are in the main register map. Fail-safe registers are accessed with the
*               fail-safe bit set in the SPI frame (see sbc_fs26.c).
*
*   @{
*/

#ifndef SBC_FS26_REGS_H
#define SBC_FS26_REGS_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/
/*--------------------------------------------------------------------------------------------------
| SPI frame                                                                                       |
--------------------------------------------------------------------------------------------------*/
#define SBC_FS26_COM_FRAME_SIZE_U8              (4U)
#define SBC_FS26_COM_CRC_INIT_U8                (0xFFU)
#define SBC_FS26_COM_READ                       (0U)
#define SBC_FS26_COM_WRITE                      (1U)
#define SBC_FS26_COM_FAILSAFE_BIT_U8            (0x80U)
#define SBC_FS26_COM_ADDR_SHIFT_U8              (1U)
#define SBC_FS26_COM_CMD_TYPE_MASK_U8           (0x01U)
#define SBC_FS26_COM_MAX_REG_ADDR_U8            (0x40U)

/*--------------------------------------------------------------------------------------------------
| Main register map                                                                               |
--------------------------------------------------------------------------------------------------*/
#define SBC_FS26_M_DEVICE_ID_ADDR               ((uint8)0x00U)
#define SBC_FS26_M_PROG_ID_ADDR                 ((uint8)0x01U)
#define SBC_FS26_M_STATUS_ADDR                  ((uint8)0x02U)
#define SBC_FS26_M_TSD_FLG_ADDR                 ((uint8)0x03U)
#define SBC_FS26_M_REG_FLG_ADDR                 ((uint8)0x05U)
#define SBC_FS26_M_COM_FLG_ADDR                 ((uint8)0x0BU)

/* M_TSD_FLG: one thermal shutdown flag per regulator. */
#define SBC_FS26_M_LDO1TSD_I_MASK               ((uint16)0x0001U)
#define SBC_FS26_M_LDO2TSD_I_MASK               ((uint16)0x0002U)
#define SBC_FS26_M_CORETSD_I_MASK               ((uint16)0x0004U)
#define SBC_FS26_M_TRK1TSD_I_MASK               ((uint16)0x0008U)
#define SBC_FS26_M_TRK2TSD_I_MASK               ((uint16)0x0010U)
#define SBC_FS26_M_VPRETSD_I_MASK               ((uint16)0x0020U)
#define SBC_FS26_M_GPIO1TSD_I_MASK              ((uint16)0x0040U)
#define SBC_FS26_M_TSD_ALL_MASK                 ((uint16)0x007FU)

/*--------------------------------------------------------------------------------------------------
| Fail-safe register map                                                                          |
--------------------------------------------------------------------------------------------------*/
#define SBC_FS26_FS_GRL_FLAGS_ADDR              ((uint8)0x00U)
#define SBC_FS26_FS_I_OVUV_SAFE_REACTION1_ADDR  ((uint8)0x01U)
#define SBC_FS26_FS_I_OVUV_SAFE_REACTION2_ADDR  ((uint8)0x03U)
#define SBC_FS26_FS_I_WD_CFG_ADDR               ((uint8)0x05U)
#define SBC_FS26_FS_I_SAFE_INPUTS_ADDR          ((uint8)0x07U)
#define SBC_FS26_FS_I_FSSM_ADDR                 ((uint8)0x09U)
#define SBC_FS26_FS_WDW_DURATION_ADDR           ((uint8)0x0BU)
#define SBC_FS26_FS_WD_ANSWER_ADDR              ((uint8)0x0DU)
#define SBC_FS26_FS_WD_TOKEN_ADDR               ((uint8)0x0EU)
#define SBC_FS26_FS_ABIST_ON_DEMAND_ADDR        ((uint8)0x0FU)
#define SBC_FS26_FS_OVUV_REG_STATUS_ADDR        ((uint8)0x10U)
#define SBC_FS26_FS_RELEASE_FS0B_FS1B_ADDR      ((uint8)0x11U)
#define SBC_FS26_FS_SAFE_IOS_1_ADDR             ((uint8)0x12U)
#define SBC_FS26_FS_SAFE_IOS_2_ADDR             ((uint8)0x13U)
#define SBC_FS26_FS_DIAG_SAFETY1_ADDR           ((uint8)0x14U)
#define SBC_FS26_FS_DIAG_SAFETY2_ADDR           ((uint8)0x15U)
#define SBC_FS26_FS_INTB_MASK_ADDR              ((uint8)0x16U)
#define SBC_FS26_FS_STATES_ADDR                 ((uint8)0x17U)

/* FS_GRL_FLAGS - global fault flags. */
#define SBC_FS26_FS_FS_BIST_G_MASK              ((uint16)0x0800U)
#define SBC_FS26_FS_FS_REG_OVUV_G_MASK          ((uint16)0x1000U)
#define SBC_FS26_FS_FS_IO_G_MASK                ((uint16)0x2000U)
#define SBC_FS26_FS_FS_WD_G_MASK                ((uint16)0x4000U)
#define SBC_FS26_FS_FS_COM_G_MASK               ((uint16)0x8000U)
#define SBC_FS26_FS_FS_WD_G_BAD_REFRESH         ((uint16)0x4000U)
#define SBC_FS26_FS_GRL_ALL_FAULT_MASK          ((uint16)0xF800U)

/* FS_I_WD_CFG - watchdog configuration. */
#define SBC_FS26_FS_WD_ERR_LIMIT_MASK           ((uint16)0xC000U)
#define SBC_FS26_FS_WD_ERR_LIMIT_SHIFT          ((uint16)0x000EU)
#define SBC_FS26_FS_WD_RFR_LIMIT_MASK           ((uint16)0x1800U)
#define SBC_FS26_FS_WD_RFR_LIMIT_SHIFT          ((uint16)0x000BU)
#define SBC_FS26_FS_WD_FS_REACTION_MASK         ((uint16)0x0300U)
#define SBC_FS26_FS_WD_FS_REACTION_SHIFT        ((uint16)0x0008U)

/* FS_I_SAFE_INPUTS - FCCU and ERRMON configuration. */
#define SBC_FS26_FS_FCCU_CFG_MASK               ((uint16)0xE000U)
#define SBC_FS26_FS_FCCU_CFG_SHIFT              ((uint16)0x000DU)
#define SBC_FS26_FS_FCCU12_FLT_POL_MASK         ((uint16)0x1000U)
#define SBC_FS26_FS_FCCU12_FLT_POL_SHIFT        ((uint16)0x000CU)
#define SBC_FS26_FS_FCCU1_FLT_POL_MASK          ((uint16)0x0800U)
#define SBC_FS26_FS_FCCU2_FLT_POL_MASK          ((uint16)0x0400U)
#define SBC_FS26_FS_FCCU12_FS_REACTION_MASK     ((uint16)0x0200U)
#define SBC_FS26_FS_FCCU1_FS_REACTION_MASK      ((uint16)0x0100U)
#define SBC_FS26_FS_FCCU2_FS_REACTION_MASK      ((uint16)0x0080U)
#define SBC_FS26_FS_ERRMON_FS_REACTION_MASK     ((uint16)0x0004U)
#define SBC_FS26_FS_ERRMON_ACK_TIME_MASK        ((uint16)0x0018U)
#define SBC_FS26_FS_ERRMON_FLT_POLARITY_MASK    ((uint16)0x0020U)
#define SBC_FS26_FS_FCCU12_FILT_MASK            ((uint16)0x0003U)

/* FS_I_FSSM - fault error counter and safe state machine setup. */
#define SBC_FS26_FS_FLT_ERR_CNT_LIMIT_MASK      ((uint16)0xC000U)
#define SBC_FS26_FS_FLT_ERR_CNT_LIMIT_SHIFT     ((uint16)0x000EU)
#define SBC_FS26_FS_FLT_ERR_REACTION_MASK       ((uint16)0x1800U)
#define SBC_FS26_FS_FLT_ERR_REACTION_SHIFT      ((uint16)0x000BU)
#define SBC_FS26_FS_RSTB_DUR_MASK               ((uint16)0x0200U)
#define SBC_FS26_FS_RSTB_DUR_SHIFT              ((uint16)0x0009U)
#define SBC_FS26_FS_BACKUP_FS0B_MASK            ((uint16)0x0080U)
#define SBC_FS26_FS_BACKUP_FS0B_SHIFT           ((uint16)0x0007U)
#define SBC_FS26_FS_FLT_ERR_CNT_MASK            ((uint16)0x000FU)
#define SBC_FS26_FS_FLT_ERR_CNT_SHIFT           ((uint16)0x0000U)

/* FS_WDW_DURATION - watchdog window. */
#define SBC_FS26_FS_WDW_PERIOD_MASK             ((uint16)0xF000U)
#define SBC_FS26_FS_WDW_PERIOD_SHIFT            ((uint16)0x000CU)
#define SBC_FS26_FS_WDW_DC_MASK                 ((uint16)0x01C0U)
#define SBC_FS26_FS_WDW_DC_SHIFT                ((uint16)0x0006U)
#define SBC_FS26_FS_WDW_RECOVERY_MASK           ((uint16)0x000FU)
#define SBC_FS26_FS_WDW_RECOVERY_SHIFT          ((uint16)0x0000U)

/* FS_WDW_PERIOD[3:0] values. */
#define SBC_FS26_FS_WDW_PERIOD_1MS              ((uint16)0x0001U)
#define SBC_FS26_FS_WDW_PERIOD_2MS              ((uint16)0x0002U)
#define SBC_FS26_FS_WDW_PERIOD_3MS              ((uint16)0x0003U)
#define SBC_FS26_FS_WDW_PERIOD_4MS              ((uint16)0x0004U)
#define SBC_FS26_FS_WDW_PERIOD_6MS              ((uint16)0x0005U)
#define SBC_FS26_FS_WDW_PERIOD_8MS              ((uint16)0x0006U)
#define SBC_FS26_FS_WDW_PERIOD_12MS             ((uint16)0x0007U)
#define SBC_FS26_FS_WDW_PERIOD_16MS             ((uint16)0x0008U)
#define SBC_FS26_FS_WDW_PERIOD_24MS             ((uint16)0x0009U)
#define SBC_FS26_FS_WDW_PERIOD_32MS             ((uint16)0x000AU)
#define SBC_FS26_FS_WDW_PERIOD_64MS             ((uint16)0x000BU)
#define SBC_FS26_FS_WDW_PERIOD_128MS            ((uint16)0x000CU)
#define SBC_FS26_FS_WDW_PERIOD_256MS            ((uint16)0x000DU)
#define SBC_FS26_FS_WDW_PERIOD_512MS            ((uint16)0x000EU)
#define SBC_FS26_FS_WDW_PERIOD_1024MS           ((uint16)0x000FU)

/* FS_WDW_DC[2:0] values (closed / open duty cycle). */
#define SBC_FS26_FS_WDW_DC_31C_68O              ((uint16)0x0000U)
#define SBC_FS26_FS_WDW_DC_37C_62O              ((uint16)0x0001U)
#define SBC_FS26_FS_WDW_DC_50C_50O              ((uint16)0x0002U)

/* FS_WDW_RECOVERY[3:0] values. */
#define SBC_FS26_FS_WDW_RECOVERY_INFINITE       ((uint16)0x0000U)
#define SBC_FS26_FS_WDW_RECOVERY_32MS           ((uint16)0x000AU)
#define SBC_FS26_FS_WDW_RECOVERY_64MS           ((uint16)0x000BU)

/* FS_ABIST_ON_DEMAND - regulators to be tested. */
#define SBC_FS26_FS_LAUNCH_ABIST2_MASK          ((uint16)0x8000U)
#define SBC_FS26_FS_ABIST2_VPRE_MASK            ((uint16)0x0001U)
#define SBC_FS26_FS_ABIST2_CORE_MASK            ((uint16)0x0002U)
#define SBC_FS26_FS_ABIST2_LDO1_MASK            ((uint16)0x0004U)
#define SBC_FS26_FS_ABIST2_LDO2_MASK            ((uint16)0x0008U)
#define SBC_FS26_FS_ABIST2_TRK1_MASK            ((uint16)0x0010U)
#define SBC_FS26_FS_ABIST2_TRK2_MASK            ((uint16)0x0020U)
#define SBC_FS26_FS_ABIST2_REF_MASK             ((uint16)0x0040U)
#define SBC_FS26_FS_ABIST2_EXT_MASK             ((uint16)0x0080U)

/* FS_OVUV_REG_STATUS - one flag pair per voltage rail, cleared by writing 1. */
#define SBC_FS26_FS_OVUV_ALL_MASK               ((uint16)0xFFFFU)

/* FS_RELEASE_FS0B_FS1B - safety output release code + reversed watchdog token. */
#define SBC_FS26_FS_RELEASE_FS_OUTPUT_MASK      ((uint16)0xE000U)
#define SBC_FS26_FS_RELEASE_FS_OUTPUT_SHIFT     ((uint16)0x000DU)
#define SBC_FS26_FS_RELEASE_WD_TOKEN_MASK       ((uint16)0x1FFFU)
#define SBC_FS26_FS_RELEASE_OUTPUT_FS0B         ((uint16)0x6000U)

/* FS_SAFE_IOS_1 - safety IO request / diagnostic bits. */
#define SBC_FS26_FS_RSTB_DRV_MASK               ((uint16)0x4000U)
#define SBC_FS26_FS_RSTB_SNS_MASK               ((uint16)0x2000U)
#define SBC_FS26_FS_RSTB_EVENT_MASK             ((uint16)0x1000U)
#define SBC_FS26_FS_RSTB_DIAG_MASK              ((uint16)0x0800U)
#define SBC_FS26_FS_RSTB_REQ_MASK               ((uint16)0x0400U)
#define SBC_FS26_FS_FS0B_DRV_MASK               ((uint16)0x0200U)
#define SBC_FS26_FS_FS0B_SNS_MASK               ((uint16)0x0100U)
#define SBC_FS26_FS_FS0B_DIAG_MASK              ((uint16)0x0080U)
#define SBC_FS26_FS_FS0B_REQ_MASK               ((uint16)0x0040U)
#define SBC_FS26_FS_RSTB_EVENT_RESET            ((uint16)0x1000U)
#define SBC_FS26_FS_RSTB_DIAG_SHORT             ((uint16)0x0800U)
#define SBC_FS26_FS_RSTB_REQ_ASSERT             ((uint16)0x0400U)
#define SBC_FS26_FS_FS0B_DIAG_SHORT             ((uint16)0x0080U)
#define SBC_FS26_FS_FS0B_REQ_ASSERT             ((uint16)0x0040U)
#define SBC_FS26_FS_FS0B_SNS_LOW                ((uint16)0x0000U)

/* FS_DIAG_SAFETY1 - BIST, SPI and watchdog refresh diagnostics. */
#define SBC_FS26_FS_LBIST_STATUS_MASK           ((uint16)0x0003U)
#define SBC_FS26_FS_FS_OSC_DRIFT_MASK           ((uint16)0x0004U)
#define SBC_FS26_FS_SPI_FS_CRC_MASK             ((uint16)0x0008U)
#define SBC_FS26_FS_SPI_FS_REQ_MASK             ((uint16)0x0010U)
#define SBC_FS26_FS_SPI_FS_CLK_MASK             ((uint16)0x0020U)
#define SBC_FS26_FS_ABIST2_DONE_MASK            ((uint16)0x0040U)
#define SBC_FS26_FS_ABIST2_PASS_MASK            ((uint16)0x0080U)
#define SBC_FS26_FS_ABIST1_PASS_MASK            ((uint16)0x0100U)
#define SBC_FS26_FS_BAD_WD_TIMING_MASK          ((uint16)0x0200U)
#define SBC_FS26_FS_BAD_WD_DATA_MASK            ((uint16)0x0400U)
#define SBC_FS26_FS_LBIST_STATUS_RESERVED       ((uint16)0x0000U)
#define SBC_FS26_FS_LBIST_STATUS_BYPASSED       ((uint16)0x0001U)
#define SBC_FS26_FS_LBIST_STATUS_FAIL           ((uint16)0x0002U)
#define SBC_FS26_FS_LBIST_STATUS_OK             ((uint16)0x0003U)
#define SBC_FS26_FS_ABIST1_PASS_PASS            ((uint16)0x0100U)
#define SBC_FS26_FS_ABIST2_DONE_PASS            ((uint16)0x0040U)
#define SBC_FS26_FS_ABIST2_PASS_PASS            ((uint16)0x0080U)

/* FS_DIAG_SAFETY2 - FCCU and ERRMON diagnostics (cleared by writing 1). */
#define SBC_FS26_FS_ERRMON_PIN_STATUS_MASK      ((uint16)0x0001U)
#define SBC_FS26_FS_ERRMON_MASK                 ((uint16)0x0002U)
#define SBC_FS26_FS_ERRMON_ACK_MASK             ((uint16)0x0004U)
#define SBC_FS26_FS_FCCU2_RT_MASK               ((uint16)0x0008U)
#define SBC_FS26_FS_FCCU1_RT_MASK               ((uint16)0x0010U)
#define SBC_FS26_FS_FCCU2_MASK                  ((uint16)0x0020U)
#define SBC_FS26_FS_FCCU1_MASK                  ((uint16)0x0040U)
#define SBC_FS26_FS_FCCU12_MASK                 ((uint16)0x0080U)
#define SBC_FS26_FS_FCCU12_ERROR                ((uint16)0x0080U)

/* FS_STATES - fail-safe state machine. */
#define SBC_FS26_FS_FS_STATES_MASK              ((uint16)0x001FU)
#define SBC_FS26_FS_REG_CORRUPT_MASK            ((uint16)0x0800U)
#define SBC_FS26_FS_OTP_CORRUPT_MASK            ((uint16)0x1000U)
#define SBC_FS26_FS_DBG_MODE_MASK               ((uint16)0x2000U)
#define SBC_FS26_FS_EXIT_DBG_MODE_MASK          ((uint16)0x4000U)
#define SBC_FS26_FS_TM_ACTIVE_MASK              ((uint16)0x8000U)
#define SBC_FS26_FS_DBG_MODE_DEBUG              ((uint16)0x2000U)
#define SBC_FS26_FS_FS_STATES_DEBUG_ENTRY       ((uint16)0x0004U)
#define SBC_FS26_FS_FS_STATES_MONITORING        ((uint16)0x0006U)
#define SBC_FS26_FS_FS_STATES_RSTB_RELEASE      ((uint16)0x0008U)
#define SBC_FS26_FS_FS_STATES_INIT_FS           ((uint16)0x0009U)
#define SBC_FS26_FS_FS_STATES_FS0B_ASSERT       ((uint16)0x000AU)
#define SBC_FS26_FS_FS_STATES_NORMAL_FS         ((uint16)0x000BU)

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* SBC_FS26_REGS_H */
