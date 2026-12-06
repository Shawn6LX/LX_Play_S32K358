/*==================================================================================================
*   Project              : LX_Play_S32K358
*   Platform             : Cortex-M7
*   Board                : FRDM-A-S32K358
*   Peripheral           : LPSPI (SBC transport)
*
*   Toolchain            : S32 Design Studio 3.6.10
*   RTD Version          : S32K3_RTD_7_0_0_QLP03_D2512
*   SW  Version          : V1.0
==================================================================================================*/
/**
*   @file       sbc_spi.h
*   @brief      LPSPI master used as transport of the SBC (FS26) module.
*   @author     Shawn.Liu
*   @version    V1.0
*   @date       2026-12-06
*
*   @details    Minimal blocking LPSPI driver: one 32-bit frame per FS26 SPI transaction.
*               The FS26 requires exactly 32 SCLK cycles per command, so a single 32-bit
*               frame keeps PCS asserted for the whole frame without any FIFO/continuity
*               handling.
*
*   @note       The driver configures the LPSPI clock gate and the pin mux itself. When the
*               project later moves to an EB configured Spi/CDD driver, only sbc_spi.c has to
*               be replaced; sbc_fs26.c works on a 32-bit frame API.
*
*   @{
*/

#ifndef SBC_SPI_H
#define SBC_SPI_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
*                                         INCLUDE FILES
==================================================================================================*/
#include "Global_Cfg.h"
#include "sbc_cfg.h"

/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/
/*!
 * @brief       Initialize the LPSPI master used by the SBC.
 * @details     Enables the LPSPI clock gate, configures the SCK/SOUT/SIN/PCS0 pads and
 *              programs the LPSPI for 32-bit, mode 0 frames at SBC_CFG_LPSPI_BAUDRATE.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK     : The LPSPI is ready.
 *              E_NOT_OK : Clock/pin configuration failed.
 */
Std_ReturnType SBC_Spi_Init(void);

/*!
 * @brief       Transfer one 32-bit frame on the SBC SPI bus (blocking).
 * @details     Sends MSB first and keeps PCS asserted for the complete frame.
 *
 * @param[in]   txData  : Frame to send.
 * @param[out]  pRxData : Received frame, may be NULL_PTR if the response is not needed.
 *
 * @return      E_OK     : Frame transferred and response received.
 *              E_NOT_OK : Timeout or invalid parameter.
 */
Std_ReturnType SBC_Spi_Transfer32(uint32 txData, uint32 *pRxData);

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* SBC_SPI_H */
