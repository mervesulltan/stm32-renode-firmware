#include <stddef.h>
#include <sys/stat.h>
#include "uart.h"

/* Symbols defined in linker.ld */
extern char _ebss;
extern char _estack;

#define STACK_RESERVE 4096    /* keep this much RAM free for the stack */

/* printf() ends up here: send every character to the UART */
int _write(int fd, const char *buf, int len)
{
    (void)fd;

    for (int i = 0; i < len; i++) {
        if (buf[i] == '\n') {
            uart_write_char('\r');
        }
        uart_write_char(buf[i]);
    }
    return len;
}

/* The C library asks for heap memory here (it starts after .bss) */
void *_sbrk(ptrdiff_t increment)
{
    static char *heap_end = &_ebss;
    char        *previous = heap_end;

    if (increment > (&_estack - STACK_RESERVE) - heap_end) {
        return (void *)-1;    /* out of memory */
    }
    heap_end += increment;
    return previous;
}

/* There are no files on the chip: the rest only has to exist */
int _read(int fd, char *buf, int len)
{
    (void)fd;
    (void)buf;
    (void)len;
    return 0;
}

int _close(int fd)
{
    (void)fd;
    return -1;
}

int _lseek(int fd, int offset, int whence)
{
    (void)fd;
    (void)offset;
    (void)whence;
    return 0;
}

int _fstat(int fd, struct stat *st)
{
    (void)fd;
    st->st_mode = S_IFCHR;    /* "this is a terminal, not a file" */
    return 0;
}

int _isatty(int fd)
{
    (void)fd;
    return 1;
}