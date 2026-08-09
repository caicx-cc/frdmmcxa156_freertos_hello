/*
 * adc_dma.c
 *
 *  Created on: 2026 Aug 9
 *      Author: caicx
 */


#include "FreeRTOS.h"
#include "task.h"

#include "peripherals.h"
#include "board.h"
#

#define MODULE_NAME "apps"
#define LOG_FILTER_LEVEL LOG_LEVEL_DEBUG
#include "log.h"

TaskHandle_t adcTaskHandle = NULL;

void appTask(void *pvParameters)
{
    __INFO("App running");
    while (1)
    {
        GPIO_PortToggle(BOARD_LED_BLUE_GPIO, (1U << BOARD_LED_BLUE_GPIO_PIN));
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

void appInit(void)
{
    static StaticTask_t adcTaskBuffer;
    static StackType_t adcTaskStack[configMINIMAL_STACK_SIZE + 100];

    adcTaskHandle = xTaskCreateStatic(appTask, "ADC_Task", configMINIMAL_STACK_SIZE + 100, NULL, tskIDLE_PRIORITY + 1, adcTaskStack, &adcTaskBuffer);
    __ASSERT(adcTaskHandle != NULL);
}
