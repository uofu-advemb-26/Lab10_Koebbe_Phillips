/**
 * Copyright (c) 2022 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "FreeRTOS.h"
#include "task.h"

#include "pico/stdlib.h"

#define LED_PIN       15   // GP15, physical pin 20
#define BLINK_DELAY_MS 500

#define BLINK_TASK_PRIORITY   ( tskIDLE_PRIORITY + 1UL )
#define BLINK_TASK_STACK_SIZE configMINIMAL_STACK_SIZE

// FreeRTOS task: toggles the LED every BLINK_DELAY_MS.
static void blink_task( __unused void *params )
{
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    bool on = false;
    while (true) {
        on = !on;
        gpio_put(LED_PIN, on);
        vTaskDelay(pdMS_TO_TICKS(BLINK_DELAY_MS));
    }
}

// Creates the blink thread. Call before vTaskStartScheduler().
void blink_led_with_thread( void )
{
    xTaskCreate(blink_task, "BlinkThread", BLINK_TASK_STACK_SIZE,
                NULL, BLINK_TASK_PRIORITY, NULL);
}

int main( void )
{
    blink_led_with_thread();
    vTaskStartScheduler();
    while (true) { }
}
