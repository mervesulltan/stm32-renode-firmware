#include <stdint.h>
#include "gpio.h"
#include "rcc.h"

#define LED_PORT  GPIOD
#define LED_PIN   12U    /* green LED: PD12 */

static void delay(volatile uint32_t count)
{
    while (count > 0U) {
        count--;
    }
}

int main(void)
{
    rcc_enable(RCC_GPIOD);
    gpio_init_output(LED_PORT, LED_PIN);

    while (1) {
        gpio_toggle(LED_PORT, LED_PIN);
        delay(1000000U);
    }
}