#include <stdint.h>

volatile uint32_t x = 5;    /* .data */
volatile uint32_t y;        /* .bss  */

int main(void)
{
    while (1) {
        y = y + x;
    }
}