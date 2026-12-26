#include "device.h"
#include "gpio.h"
#include "rcc.h"

#define LED_PORT GPIOD
#define LED_PIN  12U    /* green LED: PD12 */

static device_state_t state;

void device_reset(void)
{
    rcc_enable(RCC_GPIOD);
    gpio_init_output(LED_PORT, LED_PIN);

    device_set_led(false);
    state.blink_ms = 500;
}

const device_state_t *device_get(void)
{
    return &state;
}

void device_set_led(bool on)
{
    gpio_write(LED_PORT, LED_PIN, on);
    state.led_on = on;
}

bool device_set_blink(uint32_t ms)
{
    if (ms < BLINK_MIN_MS || ms > BLINK_MAX_MS) {
        return false;
    }
    state.blink_ms = ms;
    return true;
}