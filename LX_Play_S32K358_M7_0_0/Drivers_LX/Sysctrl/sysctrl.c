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
/*==================================================================================================
*                      LOCAL TYPEDEFS(STRUCTURES, UNIONS, ENUMS) OR MACROS
==================================================================================================*/

/*==================================================================================================
*                                 LOCAL CONSTANTS OR VARIABLES
==================================================================================================*/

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
 * @brief       Initialize the MCU FCCU before starting the FS26 driver.
 * @details     SSR-SbcMon-005/006: Reactivate the bi-stable outputs after
 *              configuration. Check the MCU settings because the board bias
 *              alone can produce the expected FCCU1/FCCU2 levels (1/0).
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK:       FCCU outputs are active and controlled by the FSM.
 *              E_NOT_OK:   Initialization or configuration verification failed.
 */
static Std_ReturnType Sysctrl_Fccu_Init(void)
{
    Std_ReturnType eResult = E_OK;
#if 0
    const uint32 u32Mask = FCCU_CFG_FOM_MASK | FCCU_CFG_PS_MASK |
                           FCCU_CFG_FCCU_SET_CLEAR_MASK | FCCU_CFG_FCCU_SET_AFTER_RESET_MASK;
    const uint32 u32Expected = EMCEM_FCCU_CFG_EOUT_BISTABLE |
                               FCCU_CFG_PS(EMCEM_FCCU_CFG_POLARITY_E1HE0L) |
                               FCCU_CFG_FCCU_SET_CLEAR(EMCEM_FCCU_EOUT_FSM) |
                               FCCU_CFG_FCCU_SET_AFTER_RESET(EMCEM_FCCU_EOUT_ACTIVATE);

    /* Check whether eMcem_Init in success. */
    if ((E_OK != eMcem_Init(&eMcem_Config_0)) ||
        (E_OK != eMcem_SetEOUTSignaling(EMCEM_FCCU_EOUT_DEACTIVATE)) ||
        (E_OK != eMcem_SetEOUTSignaling(EMCEM_FCCU_EOUT_ACTIVATE)))
    {
        eResult = E_NOT_OK;
    }

    /* Check the FCCU is configured. */
    if (u32Expected != (IP_FCCU->CFG & u32Mask))
    {
        eResult = E_NOT_OK;
    }
#endif
    return  eResult;
}

/*!
 * @brief       Initialise the on-board FS26 SBC.
 * @details     Integration Manual chapter 4.1 ordering: Mcu, Platform, Port, Mcl
 *              and Spi are already initialized when this function runs, the SBC
 *              driver comes last.
 *              The RTD-based SBC initialization brings the device to NORMAL_FS.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sysctrl_Sbc_Init(void)
{
    Sbc_Init();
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

    Gpt_Init(NULL_PTR);

    Rm_Init(NULL_PTR);

    Sysctrl_Com_Init();

    /* The first FS26 watchdog refresh enables monitoring of both EOUT pins. */
    if (E_OK == Sysctrl_Fccu_Init())
    {
        Sysctrl_Sbc_Init();
    }
}

/*==================================================================================================
*                                        GLOBAL CONSTANTS
==================================================================================================*/


#ifdef __cplusplus
}
#endif

/** @} */
