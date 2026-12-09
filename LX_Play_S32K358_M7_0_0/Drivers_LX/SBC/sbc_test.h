/*==================================================================================================
*   Project              : LX_Play_S32K358
*   Platform             : Cortex-M7
*   Board                : FRDM-A-S32K358
*   Peripheral           : SBC, OpenSDA, J-Tag, Buttons, LED, SD Card, Type-C USB...
*
*   Toolchain            : S32 Design Studio 3.6.10
*   RTD Version          : S32K3_RTD_7_0_0_QLP03_D2512
*   SW  Version          : V0.0.1
==================================================================================================*/
/**
*   @file       sbc.h
*   @brief      FS26 register access over LPSPI0, synchronous, bring-up oriented.
*   @details    A thin layer on top of the AUTOSAR Spi driver. It owns the 32 bit
*               frame layout and the CRC-8, so a register can be read or written
*               without the NXP CDD state machine. Use it to prove the wiring
*               first, then enable the CDD (Sbc_fs26_Init) for the functional
*               work.
*   @author     Shawn.Liu
*   @version    V1.0
*   @date       2026-12-09
*
*   @{
*/

#ifndef  __SBC_TEST_H
#define  __SBC_TEST_H

#ifdef __cplusplus
extern "C" {
#endif
/*==================================================================================================
*                                         INCLUDE FILES
==================================================================================================*/
#include "Global_Cfg.h"
/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/
/**
* @brief   Build the historical hand written probe module.
* @details STD_OFF by default: sbc.c (RTD CDD_Sbc_fs26 based) is the module used
*          by the application. Switch it on only to compare the old hand written
*          transport with the CDD.
*/
#ifndef SBC_TEST_ENABLE
#define SBC_TEST_ENABLE                 (STD_OFF)
#endif

#if (STD_ON == SBC_TEST_ENABLE)
/* ----- SPI mapping: EB channel and sequence that drive the on-board FS26 ----- */
#define SBC_SPI_CHANNEL                 ((Spi_ChannelType)SpiConf_SpiChannel_SpiChannel_0)
#define SBC_SPI_SEQUENCE                ((Spi_SequenceType)SpiConf_SpiSequence_SpiSequence_0)

/* ----- Frame -----
 * MOSI : [31] M/FS | [30:25] ADDR[5:0] | [24] R/W (0 read, 1 write) | [23:8] DATA | [7:0] CRC8
 * MISO : [31:24] status | [23:8] data | [7:0] CRC8 of the returned frame
 */
#define SBC_FRAME_SIZE_U8               (4U)
#define SBC_FRAME_CMD_READ              (0U)
#define SBC_FRAME_CMD_WRITE             (1U)
#define SBC_CRC_INIT_U8                 (0xFFU)
#define SBC_CRC_POLY_U8                 (0x1DU)
#define SBC_ADDR_MAX_U8                 (0x3FU)

/* Datasheet address form: bit6 selects the fail-safe register map. */
#define SBC_ADDR_IS_FAILSAFE(u8Addr)    (0U != ((u8Addr) & 0x40U))
#define SBC_ADDR_REG(u8Addr)            ((uint8)((u8Addr) & SBC_ADDR_MAX_U8))

/* ----- Registers used by the debug commands (datasheet addresses) ----- */
#define SBC_REG_MAIN_DEVICEID           (0x00U)     /* Main 0x00 : DEV_ID[5:0], FAM_ID[9:6] */
#define SBC_REG_MAIN_PROGID             (0x01U)     /* Main 0x01 */
#define SBC_REG_MAIN_COM_FLG            (0x0BU)     /* Main 0x0B : SPI CRC / clock / request flags */
#define SBC_REG_FS_GRL_FLAGS            (0x40U)     /* FS   0x00 : global fault flags */
#define SBC_REG_FS_I_FSSM               (0x49U)     /* FS   0x09 : fault error counter limit */
#define SBC_REG_FS_STATES               (0x57U)     /* FS   0x17 : [4:0] state */

#define SBC_DEV_ID_FS2613D              (0x10U)     /* DEV_ID[5:0] of PFS2613HMDGVAD. */

/*!
 * @brief   Run the NXP CDD init (Sbc_fs26_Init) inside Sysctrl_Init.
 * @details Keep it STD_OFF until a watchdog service exists. The generated
 *          configuration uses a 3 ms window (FS_WDW_PERIOD_3MS); once the init
 *          has closed the INIT_FS window, the SBC asserts RSTB / FS0B if the
 *          watchdog is not refreshed in time, which resets the MCU in a loop.
 */
#define SBC_CDD_INIT_AT_BOOT            (STD_OFF)
/*==================================================================================================
*                              TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
/*!
 * @brief   Result of one register access.
 */
typedef enum
{
    SBC_OK = 0U,        /*!< Frame exchanged and CRC of the reply is valid. */
    SBC_E_SPI,          /*!< Spi_SetupEB / Spi_SyncTransmit refused or failed. */
    SBC_E_CRC,          /*!< Reply CRC mismatch, the bit stream is corrupted. */
    SBC_E_PARAM         /*!< Bad argument. */
} Sbc_StatusType;

/*!
 * @brief   Decoded reply frame.
 */
typedef struct
{
    uint8   u8Status;   /*!< MISO[31:24]: device status byte. */
    uint16  u16Data;    /*!< MISO[23:8] : register content. */
    uint8   u8Crc;      /*!< MISO[7:0]  : CRC carried by the reply. */
    boolean bCrcOk;     /*!< TRUE when the reply CRC is consistent. */
} Sbc_FrameType;
/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/
/*!
 * @brief       Initialise the layer, clear the statistics.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
void Sbc_Init(void);

/*!
 * @brief       Exchange one raw 32 bit frame, no CRC check, no register logic.
 * @details     Debug hook: an all 0x00 or all 0xFF reply means the MISO line is
 *              not driven at all.
 *
 * @param[in]   pTxFrame: 4 bytes to shift out (MSB first).
 * @param[out]  pRxFrame: 4 bytes received.
 *
 * @return      SBC_OK or SBC_E_SPI.
 */
Sbc_StatusType Sbc_RawTransfer(const uint8 *pTxFrame, uint8 *pRxFrame);

/*!
 * @brief       Read one register.
 *
 * @param[in]   bIsFailSafe: TRUE selects the fail-safe map, FALSE the main map.
 * @param[in]   u8Addr: register address, 0x00 .. 0x3F.
 * @param[out]  pRx: decoded reply.
 *
 * @return      SBC_OK, SBC_E_SPI, SBC_E_CRC or SBC_E_PARAM.
 */
Sbc_StatusType Sbc_Read(boolean bIsFailSafe, uint8 u8Addr, Sbc_FrameType *pRx);

/*!
 * @brief       Write one register.
 *
 * @param[in]   bIsFailSafe: TRUE selects the fail-safe map, FALSE the main map.
 * @param[in]   u8Addr: register address, 0x00 .. 0x3F.
 * @param[in]   u16Data: value shifted out in MOSI[23:8].
 *
 * @return      SBC_OK, SBC_E_SPI, SBC_E_CRC or SBC_E_PARAM.
 */
Sbc_StatusType Sbc_Write(boolean bIsFailSafe, uint8 u8Addr, uint16 u16Data);

/*!
 * @brief       CRC-8 of the FS26 SPI frame, polynomial 0x1D, seed 0xFF.
 *
 * @param[in]   pData: bytes to cover.
 * @param[in]   u8Len: number of bytes.
 *
 * @return      CRC value.
 */
uint8 Sbc_CalcCrc(const uint8 *pData, uint8 u8Len);

/*!
 * @brief       Read the transfer statistics.
 *
 * @param[out]  pXferNum:   completed transfers, NULL_PTR to skip.
 * @param[out]  pSpiErrNum: transfers refused by the Spi driver, NULL_PTR to skip.
 * @param[out]  pCrcErrNum: replies with a bad CRC, NULL_PTR to skip.
 *
 * @return      void
 */
void Sbc_GetStats(uint32 *pXferNum, uint32 *pSpiErrNum, uint32 *pCrcErrNum);

#endif /* (STD_ON == SBC_TEST_ENABLE) */

#ifdef __cplusplus
}
#endif

/** @} */

#endif /*  __SBC_TEST_H */
