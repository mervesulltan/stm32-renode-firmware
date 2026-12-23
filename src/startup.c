#include <stdint.h>

/* Symbols defined in linker.ld */
extern uint32_t _estack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

int main(void);

void Reset_Handler(void);
void Default_Handler(void);

/* Vector table: placed at the very start of Flash */
__attribute__((section(".isr_vector"), used))
static const uintptr_t vector_table[16] = {
    (uintptr_t)&_estack,          /*  0: initial stack pointer */
    (uintptr_t)Reset_Handler,     /*  1: Reset                 */
    (uintptr_t)Default_Handler,   /*  2: NMI                   */
    (uintptr_t)Default_Handler,   /*  3: HardFault             */
    (uintptr_t)Default_Handler,   /*  4: MemManage             */
    (uintptr_t)Default_Handler,   /*  5: BusFault              */
    (uintptr_t)Default_Handler,   /*  6: UsageFault            */
    0, 0, 0, 0,                   /*  7-10: reserved           */
    (uintptr_t)Default_Handler,   /* 11: SVCall                */
    (uintptr_t)Default_Handler,   /* 12: Debug monitor         */
    0,                            /* 13: reserved              */
    (uintptr_t)Default_Handler,   /* 14: PendSV                */
    (uintptr_t)Default_Handler    /* 15: SysTick               */
};

void Reset_Handler(void)
{
    /* 1) Copy .data initial values from Flash to RAM */
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) {
        *dst = *src;
        dst++;
        src++;
    }

    /* 2) Clear .bss */
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst = 0U;
        dst++;
    }

    /* 3) Start the application */
    main();

    /* 4) main() should never return; stop here if it does */
    while (1) {
    }
}

void Default_Handler(void)
{
    while (1) {
    }
}