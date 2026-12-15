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
*   @file       cli_cmd.c
*   @brief      Command Line Interface on the asynchronous UART (DMA + FreeRTOS).
*   @author     Shawn.Liu
*   @version    V1.0
*   @date       2026-12-04
*
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                          INCLUDE FILES
==================================================================================================*/
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "cli.h"
#include "sbc_cli.h"
#include "Power_Ip_MC_ME.h"
/*==================================================================================================
*                      LOCAL TYPEDEFS(STRUCTURES, UNIONS, ENUMS) OR MACROS
==================================================================================================*/

/*==================================================================================================
*                                 LOCAL CONSTANTS OR VARIABLES
==================================================================================================*/
boolean Cli_IsRebootPending = false;
uint16 Cli_RebootCycles = 0U;
/*==================================================================================================
*                            LOCAL FUNCTION DECLARATIONS
==================================================================================================*/
static void Cli_Cmd_Help(const char *argStr);
static void Cli_Cmd_Ver(const char *argStr);
static void Cli_Cmd_Led(const char *argStr);
static void Cli_Cmd_Uptime(const char *argStr);
static void Cli_Cmd_Reboot(const char *argStr);
/*==================================================================================================
*                                        GLOBAL VARIABLES
==================================================================================================*/
/* Command table, terminated by a NULL row. */
const Cli_CmdType Cli_CmdTable[] =
{
    { "?",   "list all commands",                           Cli_Cmd_Help   },
    { "help",   "list all commands",                        Cli_Cmd_Help   },
    { "ver",    "show firmware and core clock",             Cli_Cmd_Ver    },
    { "led",    "led <red|green|blue> <on|off|toggle>",     Cli_Cmd_Led    },
    { "uptime", "show up time and free RTOS heap",          Cli_Cmd_Uptime },
#if (STD_ON == SBC_CLI_ENABLE)
    { "sbc",    "sbc <info|status|flags|wd|fault|reset|rd|help>", Sbc_Cli_Cmd },
#endif
    { "reboot", "reset the MCU",                            Cli_Cmd_Reboot },
    { NULL_PTR, NULL_PTR,                                   NULL_PTR       }
};
/*==================================================================================================
*                                         LOCAL FUNCTIONS
==================================================================================================*/
/*!
 * @brief       Command "help": list every registered command.
 *
 * @param[in]   argStr: Raw argument string, unused.
 * @param[out]  void
 *
 * @return      void
 */
static void Cli_Cmd_Help(const char *argStr)
{
    (void)argStr;

    (void)CLI_Printf("Available commands:\r\n");
    Cli_ListCommands(NULL_PTR);
}

/*!
 * @brief       Command "ver": show firmware and core clock information.
 *
 * @param[in]   argStr: Raw argument string, unused.
 * @param[out]  void
 *
 * @return      void
 */
static void Cli_Cmd_Ver(const char *argStr)
{
    (void)argStr;

    (void)CLI_Printf("Firmware : LX_Play_S32K358 M7_0_0 CLI V1.0\r\n");
    (void)CLI_Printf("Build    : %s %s\r\n", __DATE__, __TIME__);
    (void)CLI_Printf("Core     : Cortex-M7 @ %lu MHz\r\n",
                     (unsigned long)(configCPU_CLOCK_HZ / 1000000U));
}

/*!
 * @brief       Command "led": drive one on-board RGB LED.
 * @details     Usage: led <red|green|blue> <on|off|toggle>
 *
 * @param[in]   argStr: Raw argument string.
 * @param[out]  void
 *
 * @return      void
 */
static void Cli_Cmd_Led(const char *argStr)
{
    char acColor[CLI_ARG_MAX];
    char acAction[CLI_ARG_MAX];
    uint16 channel = 0U;
    boolean isColorOk = true;

    if((false == Cli_ArgGet(argStr, 0U, acColor, (uint16)CLI_ARG_MAX)) ||
       (false == Cli_ArgGet(argStr, 1U, acAction, (uint16)CLI_ARG_MAX)))
    {
        (void)CLI_Printf("Usage: led <red|green|blue> <on|off|toggle>\r\n");
        return;
    }

    if(true == Cli_IsPrefix("green", acColor))
    {
        channel = (uint16)DioConf_DioChannel_LED0_GREEN;
    }
    else if(true == Cli_IsPrefix("red", acColor))
    {
        channel = (uint16)DioConf_DioChannel_LED0_RED;
    }
    else if(true == Cli_IsPrefix("blue", acColor))
    {
        channel = (uint16)DioConf_DioChannel_LED0_BLUE;
    }
    else
    {
        isColorOk = false;
        (void)CLI_Printf("Unknown LED: %s\r\n", acColor);
    }

    if(true == isColorOk)
    {
        if(true == Cli_IsEqual("on", acAction))
        {
            Dio_WriteChannel((Dio_ChannelType)channel, STD_HIGH);
        }
        else if(true == Cli_IsEqual("off", acAction))
        {
            Dio_WriteChannel((Dio_ChannelType)channel, STD_LOW);
        }
        else if(true == Cli_IsEqual("toggle", acAction))
        {
            (void)Dio_FlipChannel((Dio_ChannelType)channel);
        }
        else
        {
            (void)CLI_Printf("Unknown action: %s\r\n", acAction);
        }
    }
}

/*!
 * @brief       Command "uptime": show system up time and free RTOS heap.
 *
 * @param[in]   argStr: Raw argument string, unused.
 * @param[out]  void
 *
 * @return      void
 */
static void Cli_Cmd_Uptime(const char *argStr)
{
    TickType_t ticks = xTaskGetTickCount();
    unsigned long upMs = (unsigned long)((ticks * 1000U) / (TickType_t)configTICK_RATE_HZ);

    (void)argStr;

    (void)CLI_Printf("Uptime  : %lu ms (%lu s)\r\n", upMs, upMs / 1000U);
    (void)CLI_Printf("FreeRam : %lu bytes\r\n", (unsigned long)xPortGetFreeHeapSize());
}

/*!
 * @brief       Command "reboot": request a functional reset.
 * @details     The reset is deferred, so the confirmation text already queued
 *              is sent out before the MCU restarts.
 *
 * @param[in]   argStr: Raw argument string, unused.
 * @param[out]  void
 *
 * @return      void
 */
static void Cli_Cmd_Reboot(const char *argStr)
{
    (void)argStr;

    (void)CLI_Printf("Rebooting...\r\n");
    Cli_RebootCycles = (uint16)CLI_REBOOT_DELAY_CYCLES;
    Cli_IsRebootPending = true;
}

/*==================================================================================================
*                                        GLOBAL FUNCTIONS
==================================================================================================*/


#ifdef __cplusplus
}
#endif

/** @} */
