#include <stdio.h>

#include "pico/sleep.h"
#include "pico/stdlib.h"
#include "sleep_extra.h"

#define INTERVAL_MS 10000

/** @brief Alternate between ten seconds awake and ten seconds in alarm sleep. */
int main(void)
{
    stdio_init_all();

    while (true) {
        puts("Awake for 10 seconds");
        sleep_ms(INTERVAL_MS);
        uart_default_tx_wait_blocking();
        sleep_run_from_xosc();
        puts("Sleeping for 10 seconds");
        uart_default_tx_wait_blocking();

        bool woke_on_alarm = lab_sleep_goto_sleep_for(INTERVAL_MS);
        lab_sleep_power_up();
        puts(woke_on_alarm ? "Alarm woke the board" : "Could not schedule sleep alarm");
    }
}
