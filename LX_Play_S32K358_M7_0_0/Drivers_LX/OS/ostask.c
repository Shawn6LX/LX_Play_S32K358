/* User includes. */
#include "ostask.h"


static void OSTask_Init(void *pvParameters)
{
    (void)pvParameters;

    //if (E_OK == Sysctrl_Fccu_Init())
    {
        Sbc_Init();
    }

    vTaskDelete(NULL);
}

static void OSTask_10ms(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();

    (void)pvParameters;
    while(1)
    {
        UART_MainFunction();
        CLI_MainFunction();
        Spi_MainFunction_Handling();

        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(MTASK_DELAY_10_MS));
    }
}

#if 0
static void OSTask_50ms(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();

    (void)pvParameters;
    while(1)
    {
        /* Do Nothing. */

        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(MTASK_DELAY_50_MS));
    }
}
#endif

static void OSTask_100ms(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();

    (void)pvParameters;
    while(1)
    {
        Sbc_MainFunction();

        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(MTASK_DELAY_100_MS));
    }
}

static void OSTask_500ms(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();

    (void)pvParameters;
    while(1)
    {
        /* LED Flashing to notice Task is running. */
        Dio_FlipChannel(DioConf_DioChannel_LED0_GREEN);

        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(MTASK_DELAY_500_MS));
    }
}

void OSTask_RTOS_Init(void)
{
    /* 
     * BaseType_t xTaskCreate(
     *    TaskFunction_t pvTaskCode,            // 任务函数指针
     *    const char *pcName,                   // 任务名字（调试用）
     *    configSTACK_DEPTH_TYPE usStackDepth,  // 栈大小（字）
     *    void *pvParameters,                   // 传递给任务的参数
     *    UBaseType_t uxPriority,               // 任务优先级（最高9）
     *    TaskHandle_t *pvCreatedTask           // 任务句柄（输出）
     * );
     */
    xTaskCreate(OSTask_Init,    "Init_Task",    MTASK_STACK_1K ,  NULL,   9, NULL);
    xTaskCreate(OSTask_10ms,    "10ms_Task",    MTASK_STACK_1K ,  NULL,   8, NULL);
    // xTaskCreate(OSTask_50ms,    "50ms_Task",    MTASK_STACK_1K ,  NULL,   6, NULL);
    xTaskCreate(OSTask_100ms,   "100ms_Task",   MTASK_STACK_1K ,  NULL,   4, NULL);
    xTaskCreate(OSTask_500ms,   "500ms_Task",   MTASK_STACK_1K ,  NULL,   2, NULL);

    //LOG_PRINT_INFO("Initialization Complete. MCU Freq: %dMhz.", Delay_GetMcuFreq());
}


void OSTask_RTOS_Startup(void)
{
    vTaskStartScheduler();
}



