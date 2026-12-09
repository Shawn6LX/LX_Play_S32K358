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
*   @file       sysctrl.c
*   @brief      System Control on Mcal / Hardware Drviers.
*   @author     Shawn.Liu
*   @version    V1.0
*   @date       2026-09-08
*
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                          INCLUDE FILES
==================================================================================================*/
#include "sysctrl.h"
#include "sbc.h"
#include "CDD_Sbc_fs26.h"
#include "CDD_Sbc_fs26_PBcfg.h"
/*==================================================================================================
*                      LOCAL TYPEDEFS(STRUCTURES, UNIONS, ENUMS) OR MACROS
==================================================================================================*/

/*==================================================================================================
*                                 LOCAL CONSTANTS OR VARIABLES
==================================================================================================*/
static uint8 Sysctrl_u8SbcProbe = (uint8)SBC_E_PARAM;

/*==================================================================================================
*                                 GLOBAL CONSTANTS OR VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                         LOCAL FUNCTIONS
==================================================================================================*/
/*!
 * @brief       Initialize MCU Drivers.
 * @details     The function focus on the sequence of MCU Init.
 *
 * @param[in]   void
 * @param[out]  void
 * 
 * @return      void
 */
static void Sysctrl_MCU_Init(void)
{
	/* Init clock */
#if (STD_ON == MCU_PRECOMPILE_SUPPORT)
    Mcu_Init(NULL_PTR);
#else
    Mcu_Init(&Mcu_Config);
#endif

#if (STD_ON == MCU_INIT_CLOCK)
    /* Initialize the clock tree and apply PLL as system clock */
    Mcu_InitClock(McuClockSettingConfig_0);

 #if (STD_OFF == MCU_NO_PLL)
    while (MCU_PLL_LOCKED != Mcu_GetPllStatus()) {
        /* Busy wait until the System PLL is locked */
    }
    Mcu_DistributePllClock();
 #endif

    Mcu_SetMode(McuModeSettingConf_0);

#else
    #error "The Mcu Init Clock API should be enabled from the Mcu driver"
#endif
}

/*!
 * @brief       Initialize Timer Drivers.
 * @details     The system timer is from OsIf.
 *
 * @param[in]   void
 * @param[out]  void
 * 
 * @return      void
 */
static void Sysctrl_Timer_Init(void)
{
    OsIf_Init(NULL_PTR);
    OsIf_Timer_System_Init();
}

/*!
 * @brief       Initialize Icu Drivers.
 * @details     The system timer is from OsIf.
 *
 * @param[in]   void
 * @param[out]  void
 * 
 * @return      void
 */
static void Sysctrl_Icu_Init(void)
{
#if (CONFIG_USE_MCAL == STD_ON)
    Icu_Init(NULL_PTR);
#else
    Siul2_Icu_Ip_Init(0U, &Siul2_Icu_Ip_0_Config_PB);
    Siul2_Icu_Ip_EnableInterrupt(0U, 17U);
    Siul2_Icu_Ip_EnableNotification(0U, 17U);
#endif
}

/*!
 * @brief       Initialize Com Drivers.
 * @details     Uart, Spi, I2C.
 *
 * @param[in]   void
 * @param[out]  void
 * 
 * @return      void
 */
static void Sysctrl_Com_Init(void)
{
	/* Init UART */
    UART_Init();

	/* Init SPI */
#if (STD_ON == SPI_PRECOMPILE_SUPPORT)
    Spi_Init(NULL_PTR);
#else
    Spi_Init(Spi_PBCfgVariantPredefined[0]);
#endif
    (void)Spi_SetAsyncMode(SPI_INTERRUPT_MODE);

}

/*!
 * @brief       Initialise the on-board FS26 SBC.
 * @details     The read-only probe proves two things at once: that LPSPI0 shifts
 *              a 32 bit frame and that the SBC answers with a consistent CRC.
 *              It is safe, it writes nothing.
 *
 *              The full CDD init (Sbc_fs26_Init) is only built in when
 *              SBC_CDD_INIT_AT_BOOT is STD_ON: it closes the INIT_FS window and
 *              enables the 3 ms watchdog, so a service must already exist,
 *              otherwise the SBC asserts RSTB / FS0B and resets the MCU.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sysctrl_Sbc_Init(void)
{
    Sbc_FrameType xFrame;

    Sbc_Init();
    Sysctrl_u8SbcProbe = (uint8)Sbc_Read(FALSE, SBC_ADDR_REG(SBC_REG_MAIN_DEVICEID), &xFrame);

#if (STD_ON == SBC_CDD_INIT_AT_BOOT)
    (void)Sbc_fs26_Init(&Sbc_fs26_xConfig);
#endif
}

/*==================================================================================================
*                                        GLOBAL FUNCTIONS
==================================================================================================*/
/*!
 * @brief       Initialize System related Drivers.
 * @details     Init for MCU, Clock, Platform, IO.
 *
 * @param[in]   void
 * @param[out]  void
 * 
 * @return      void
 */
void Sysctrl_DelayMs(uint32 delayMs)
{
    uint32 cur = OsIf_GetCounter(OSIF_COUNTER_SYSTEM);
    uint32 elapsed = 0U;
    uint32 timeout = OsIf_MicrosToTicks(delayMs * 1000U, OSIF_COUNTER_SYSTEM);
    while (elapsed < timeout) {
        elapsed += OsIf_GetElapsed(&cur, OSIF_COUNTER_SYSTEM);
    }
}

/*!
 * @brief       Initialize System related Drivers.
 * @details     Init for MCU, Clock, Platform, IO.
 *
 * @param[in]   void
 * @param[out]  void
 * 
 * @return      void
 */
void Sysctrl_Init(void)
{
    Sysctrl_MCU_Init();
    /* Initialize Platform Settings */
    Platform_Init(NULL_PTR);

    Port_Init(NULL_PTR);

    Sysctrl_Timer_Init();

    Sysctrl_Icu_Init();

    Mcl_Init(NULL_PTR);

    Rm_Init(NULL_PTR);

    Sysctrl_Com_Init();

    /* The SBC sits behind LPSPI0, so it is probed after the Spi driver. */
    Sysctrl_Sbc_Init();
}

uint8 Sysctrl_Sbc_GetProbeStatus(void)
{
    return Sysctrl_u8SbcProbe;
}

/*==================================================================================================
*                                        GLOBAL CONSTANTS
==================================================================================================*/


#ifdef __cplusplus
}
#endif

/** @} */
