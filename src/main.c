#include <stdint.h>

/* RCC: clock control */
#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830U)

/* GPIOD: the board LEDs are connected to this port */
#define GPIOD_MODER   (*(volatile uint32_t *)0x40020C00U)
#define GPIOD_ODR     (*(volatile uint32_t *)0x40020C14U)
#define GPIOD_BSRR    (*(volatile uint32_t *)0x40020C18U)

#define LED_PIN       12U    /* green LED: PD12 */

static void delay(volatile uint32_t count)
{
    while (count > 0U) {
        count--;
    }
}

int main(void)
{
    /* 1) Turn on the GPIOD clock */
    RCC_AHB1ENR |= (1U << 3);
    (void)RCC_AHB1ENR;

    /* 2) Make PD12 an output */
    GPIOD_MODER &= ~(3U << (LED_PIN * 2U));
    GPIOD_MODER |=  (1U << (LED_PIN * 2U));

    /* 3) Blink forever */
    while (1) {
        GPIOD_BSRR = (1U << LED_PIN);            /* LED on  */
        delay(1000000U);
        GPIOD_BSRR = (1U << (LED_PIN + 16U));    /* LED off */
        delay(1000000U);
    }
}