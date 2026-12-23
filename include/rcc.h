#ifndef RCC_H
#define RCC_H

#include <stdint.h>
#include "bits.h"

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830UL)

/* Bit positions in RCC_AHB1ENR */
#define RCC_GPIOA     0U
#define RCC_GPIOB     1U
#define RCC_GPIOC     2U
#define RCC_GPIOD     3U

static inline void rcc_enable(uint32_t bit)
{
    SET_BIT(RCC_AHB1ENR, bit);
    (void)RCC_AHB1ENR;    /* read back: wait until the clock is on */
}

#endif /* RCC_H */