#ifndef RCC_H
#define RCC_H

#include <stdint.h>
#include "bits.h"

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830UL)
#define RCC_APB1ENR   (*(volatile uint32_t *)0x40023840UL)

/* Bit positions in RCC_AHB1ENR */
#define RCC_GPIOA     0U
#define RCC_GPIOB     1U
#define RCC_GPIOC     2U
#define RCC_GPIOD     3U

/* Bit positions in RCC_APB1ENR */
#define RCC_USART2    17U

static inline void rcc_enable(uint32_t bit)
{
    SET_BIT(RCC_AHB1ENR, bit);
    (void)RCC_AHB1ENR;    /* read back: wait until the clock is on */
}

static inline void rcc_enable_apb1(uint32_t bit)
{
    SET_BIT(RCC_APB1ENR, bit);
    (void)RCC_APB1ENR;
}

#endif /* RCC_H */