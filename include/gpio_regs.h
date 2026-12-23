#ifndef GPIO_REGS_H
#define GPIO_REGS_H

#include <stddef.h>
#include <stdint.h>

/* STM32F4 GPIO register block.
 * Members are in hardware order; every one is 32 bits wide, so the
 * compiler places them 4 bytes apart without padding. */
typedef struct {
    volatile uint32_t MODER;    /* 0x00 */
    volatile uint32_t OTYPER;   /* 0x04 */
    volatile uint32_t OSPEEDR;  /* 0x08 */
    volatile uint32_t PUPDR;    /* 0x0C */
    volatile uint32_t IDR;      /* 0x10 */
    volatile uint32_t ODR;      /* 0x14 */
    volatile uint32_t BSRR;     /* 0x18 */
    volatile uint32_t LCKR;     /* 0x1C */
    volatile uint32_t AFR[2];   /* 0x20, 0x24 */
} gpio_regs_t;

/* Compile-time proof that the layout matches the reference manual. */
_Static_assert(offsetof(gpio_regs_t, MODER) == 0x00U, "MODER offset");
_Static_assert(offsetof(gpio_regs_t, IDR)   == 0x10U, "IDR offset");
_Static_assert(offsetof(gpio_regs_t, ODR)   == 0x14U, "ODR offset");
_Static_assert(offsetof(gpio_regs_t, BSRR)  == 0x18U, "BSRR offset");
_Static_assert(offsetof(gpio_regs_t, AFR)   == 0x20U, "AFR offset");
_Static_assert(sizeof(gpio_regs_t)          == 0x28U, "struct size");

/* STM32F407 base addresses: ports are 0x400 bytes apart. */
#define GPIOA ((gpio_regs_t *)0x40020000UL)
#define GPIOB ((gpio_regs_t *)0x40020400UL)
#define GPIOC ((gpio_regs_t *)0x40020800UL)
#define GPIOD ((gpio_regs_t *)0x40020C00UL)

#endif /* GPIO_REGS_H */