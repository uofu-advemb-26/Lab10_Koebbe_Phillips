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
#define IN_PIN        14   // GP14, physical pin 19 (signal generator input)
#define BLINK_DELAY_MS 500

#define BLINK_TASK_PRIORITY   ( tskIDLE_PRIORITY + 1UL )
#define BLINK_TASK_STACK_SIZE configMINIMAL_STACK_SIZE

#define BUSY_TASK_PRIORITY    ( tskIDLE_PRIORITY + 1UL )
#define BUSY_TASK_STACK_SIZE  configMINIMAL_STACK_SIZE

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

// Tight multiply/add loop that never yields, to keep the CPU at 100%.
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

static void busy_task( __unused void *params )
{
    busy_loop();
}

// Creates the busy-loop thread. Call before vTaskStartScheduler().
void busy_loop_with_thread( void )
{
    xTaskCreate(busy_task, "BusyThread", BUSY_TASK_STACK_SIZE,
                NULL, BUSY_TASK_PRIORITY, NULL);
}

// GPIO interrupt handler: drives OUT_PIN to follow the edges seen on IN_PIN.
static void irq_callback( uint gpio, uint32_t event_mask )
{
    if (gpio != IN_PIN) return;
    if (event_mask & GPIO_IRQ_EDGE_RISE) {
        gpio_put(OUT_PIN, true);
    } else if (event_mask & GPIO_IRQ_EDGE_FALL) {
        gpio_put(OUT_PIN, false);
    }
}

// Configures IN_PIN as an edge-triggered interrupt that toggles OUT_PIN.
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
