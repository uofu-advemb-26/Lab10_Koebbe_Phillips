#include <stdio.h>

#include "pico/sleep.h"
#include "pico/stdlib.h"
#include "sleep_extra.h"

#define WAKE_PIN 10

/** @brief Run the dormant demo and wake on a rising edge on GP10. */
int main(void)
{
    stdio_init_all();
    gpio_init(WAKE_PIN);
    gpio_pull_down(WAKE_PIN);

    while (true) {
        puts("Awake for 10 seconds");
        sleep_ms(10000);
        uart_default_tx_wait_blocking();
        sleep_run_from_xosc();
        puts("Entering dormant mode. Apply a rising edge to GP10 to wake.");
        uart_default_tx_wait_blocking();
        gpio_set_input_enabled(WAKE_PIN, true);
        gpio_acknowledge_irq(WAKE_PIN, GPIO_IRQ_EDGE_RISE);
        sleep_goto_dormant_until_edge_high(WAKE_PIN);
        gpio_set_dormant_irq_enabled(WAKE_PIN, GPIO_IRQ_EDGE_RISE, false);
        lab_sleep_power_up();
        puts("GPIO woke the board");
    }
}
