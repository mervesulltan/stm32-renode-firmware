#ifndef UART_H
#define UART_H

#include <stdbool.h>

void uart_init(void);
void uart_write_char(char c);
void uart_write_string(const char *s);
bool uart_read_char(char *c);

#endif /* UART_H */