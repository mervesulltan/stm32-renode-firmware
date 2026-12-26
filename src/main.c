#include <stdint.h>
#include "gpio.h"
#include "rcc.h"
#include "uart.h"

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

    uart_init();
    uart_write_string("Merhaba, ben sanal STM32!\r\n");

    while (1) {
        gpio_toggle(LED_PORT, LED_PIN);
        uart_write_string("LED degisti\r\n");
        delay(1000000U);
    }
}