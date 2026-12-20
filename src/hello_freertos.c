/**
 * Copyright (c) 2022 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#pragma GCC optimize ("O0")

#include "FreeRTOS.h"
#include "task.h"

#include "pico/stdlib.h"

#define LED_PIN       15   // GP15, physical pin 20
#define OUT_PIN       LED_PIN
#define IN_PIN        14   // GP14, physical pin 19
#define BLINK_DELAY_MS 500

#define BLINK_TASK_PRIORITY   ( tskIDLE_PRIORITY + 1UL )
#define BLINK_TASK_STACK_SIZE configMINIMAL_STACK_SIZE

#define BUSY_TASK_PRIORITY    ( tskIDLE_PRIORITY + 1UL )
#define BUSY_TASK_STACK_SIZE  configMINIMAL_STACK_SIZE

/** @brief Toggle the LED every BLINK_DELAY_MS from a FreeRTOS task. */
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

/** @brief Create the blink task before starting the scheduler. */
void blink_led_with_thread( void )
{
    xTaskCreate(blink_task, "BlinkThread", BLINK_TASK_STACK_SIZE,
                NULL, BLINK_TASK_PRIORITY, NULL);
}

/** @brief Keep the CPU busy with a continuous arithmetic loop. */
void busy_loop( void )
{
    while (1) {
        uint32_t k;
        for (int i = 0; i < 30; i++) {
            uint32_t j = 0;
            j = ((~j >> i) + 1) * 27644437;
            k = j;
        }
        (void)k;
    }
}

/** @brief Run the busy loop as a FreeRTOS task. */
static void busy_task( __unused void *params )
{
    busy_loop();
}

/** @brief Create the busy loop task before starting the scheduler. */
void busy_loop_with_thread( void )
{
    xTaskCreate(busy_task, "BusyThread", BUSY_TASK_STACK_SIZE,
                NULL, BUSY_TASK_PRIORITY, NULL);
}

/** @brief Update the output pin when the input pin changes. */
static void irq_callback( uint gpio, uint32_t event_mask )
{
    if (gpio != IN_PIN) return;
    if (event_mask & GPIO_IRQ_EDGE_RISE) {
        gpio_put(OUT_PIN, true);
    } else if (event_mask & GPIO_IRQ_EDGE_FALL) {
        gpio_put(OUT_PIN, false);
    }
}

/** @brief Set up the GPIO pins and enable input edge interrupts. */
void setup_gpio_interrupt( void )
{
    gpio_init(IN_PIN);
    gpio_set_dir(IN_PIN, GPIO_IN);

    gpio_init(OUT_PIN);
    gpio_set_dir(OUT_PIN, GPIO_OUT);
    gpio_put(OUT_PIN, gpio_get(IN_PIN));

    gpio_set_irq_enabled_with_callback(IN_PIN,
        GPIO_IRQ_EDGE_RISE | GPIO_IRQ_EDGE_FALL, true, irq_callback);
}

/** @brief Set up the GPIO demo and wait for interrupts. */
int main( void )
{
    // Previous activities:
    // blink_led_with_thread();
    // busy_loop_with_thread();
    // vTaskStartScheduler();

    setup_gpio_interrupt();
    while (true) {
        __wfi();   // sleep until the next interrupt
    }
}
