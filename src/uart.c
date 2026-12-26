#include <stdint.h>
#include "uart.h"
#include "bits.h"
#include "gpio.h"
#include "rcc.h"

/* USART2 registers (STM32F407 reference manual) */
#define USART2_SR     (*(volatile uint32_t *)0x40004400UL)
#define USART2_DR     (*(volatile uint32_t *)0x40004404UL)
#define USART2_BRR    (*(volatile uint32_t *)0x40004408UL)
#define USART2_CR1    (*(volatile uint32_t *)0x4000440CUL)

/* Bit positions */
#define SR_RXNE       5U     /* received data is ready  */
#define SR_TXE        7U     /* transmit register empty */
#define CR1_RE        2U     /* receiver enable         */
#define CR1_TE        3U     /* transmitter enable      */
#define CR1_UE        13U    /* USART enable            */

#define UART_CLOCK    16000000U    /* the chip starts on its 16 MHz clock */
#define UART_BAUD     115200U

#define TX_PIN        2U     /* PA2 */
#define RX_PIN        3U     /* PA3 */
#define UART_AF       7U     /* alternate function 7 = USART2 */

void uart_init(void)
{
    /* 1) Clocks: port A and USART2 */
    rcc_enable(RCC_GPIOA);
    rcc_enable_apb1(RCC_USART2);

    /* 2) Hand PA2 and PA3 over to USART2 */
    gpio_init_alternate(GPIOA, TX_PIN, UART_AF);
    gpio_init_alternate(GPIOA, RX_PIN, UART_AF);

    /* 3) Speed (rounded to the nearest integer) */
    USART2_BRR = (UART_CLOCK + (UART_BAUD / 2U)) / UART_BAUD;

    /* 4) Turn on the USART, its transmitter and its receiver */
    USART2_CR1 = BIT_MASK(CR1_UE) | BIT_MASK(CR1_TE) | BIT_MASK(CR1_RE);
}

void uart_write_char(char c)
{
    while (READ_BIT(USART2_SR, SR_TXE) == 0U) {
        /* wait until there is room for a new character */
    }
    USART2_DR = (uint8_t)c;
}

void uart_write_string(const char *s)
{
    while (*s != '\0') {
        uart_write_char(*s);
        s++;
    }
}

bool uart_read_char(char *c)
{
    if (READ_BIT(USART2_SR, SR_RXNE) == 0U) {
        return false;             /* nothing has arrived */
    }
    *c = (char)USART2_DR;         /* reading DR also clears RXNE */
    return true;
}