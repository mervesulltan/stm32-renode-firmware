#include <stdbool.h>
#include "gpio.h"
#include "rcc.h"
#include "uart.h"

#define LED_PORT  GPIOD
#define LED_PIN   12U    /* green LED: PD12 */

int main(void)
{
    char c;

    rcc_enable(RCC_GPIOD);
    gpio_init_output(LED_PORT, LED_PIN);

    uart_init();
    uart_write_string("1 = LED yak, 0 = LED sondur\r\n");

    while (1) {
        if (!uart_read_char(&c)) {
            continue;                 /* no key yet, look again */
        }

        if (c == '1') {
            gpio_write(LED_PORT, LED_PIN, true);
            uart_write_string("LED yandi\r\n");
        } else if (c == '0') {
            gpio_write(LED_PORT, LED_PIN, false);
            uart_write_string("LED sondu\r\n");
        } else {
            uart_write_string("Bilinmeyen tus: ");
            uart_write_char(c);
            uart_write_string("\r\n");
        }
    }
}