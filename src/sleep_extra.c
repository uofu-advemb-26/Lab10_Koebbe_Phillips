#include "hardware/clocks.h"
#include "hardware/structs/rosc.h"
#include "hardware/structs/scb.h"
#include "hardware/sync.h"
#include "pico/runtime_init.h"
#include "pico/stdlib.h"
#include "sleep_extra.h"

static volatile bool alarm_fired;

/** @brief Record that the wake alarm fired. */
static void on_alarm(uint alarm_num)
{
    (void)alarm_num;
    alarm_fired = true;
}

/**
 * @brief Enter deep sleep until the hardware alarm fires.
 * @param delay_ms Time until the alarm in milliseconds.
 * @return True after the alarm fires, or false if the alarm deadline was missed.
 */
bool lab_sleep_goto_sleep_for(uint32_t delay_ms)
{
    uint alarm_num = hardware_alarm_claim_unused(true);
    alarm_fired = false;
    hardware_alarm_set_callback(alarm_num, on_alarm);

    uint32_t saved_sleep_en0 = clocks_hw->sleep_en0;
    uint32_t saved_sleep_en1 = clocks_hw->sleep_en1;
    uint32_t saved_scr = scb_hw->scr;
    clocks_hw->sleep_en0 = 0;
    clocks_hw->sleep_en1 = CLOCKS_SLEEP_EN1_CLK_SYS_TIMER_BITS;
    scb_hw->scr = saved_scr | M0PLUS_SCR_SLEEPDEEP_BITS;

    bool missed = hardware_alarm_set_target(alarm_num, make_timeout_time_ms(delay_ms));
    while (!missed) {
        // A pending IRQ wakes WFI even while interrupts are masked.
        uint32_t irq_state = save_and_disable_interrupts();
        if (!alarm_fired) {
            __wfi();
        }
        restore_interrupts(irq_state);
        if (alarm_fired) {
            break;
        }
    }

    scb_hw->scr = saved_scr;
    clocks_hw->sleep_en0 = saved_sleep_en0;
    clocks_hw->sleep_en1 = saved_sleep_en1;
    hardware_alarm_cancel(alarm_num);
    hardware_alarm_set_callback(alarm_num, NULL);
    hardware_alarm_unclaim(alarm_num);
    return !missed;
}

/** @brief Restart the oscillator and restore the run clocks and UART. */
void lab_sleep_power_up(void)
{
    rosc_hw->ctrl = (rosc_hw->ctrl & ROSC_CTRL_FREQ_RANGE_BITS) |
                    (ROSC_CTRL_ENABLE_VALUE_ENABLE << ROSC_CTRL_ENABLE_LSB);
    while (!(rosc_hw->status & ROSC_STATUS_STABLE_BITS)) {
        tight_loop_contents();
    }
    clocks_init();
    setup_default_uart();
}
