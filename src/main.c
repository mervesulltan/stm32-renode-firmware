#include <stdio.h>
#include "commands.h"
#include "device.h"
#include "line_reader.h"
#include "tokenizer.h"
#include "uart.h"

static line_reader_t reader;

static void print_prompt(void)
{
    printf("> ");
    fflush(stdout);
}

/* Show the typed character on the terminal */
static void echo(char c)
{
    if (c == '\r') {
        uart_write_string("\r\n");
    } else if (c == '\b' || c == 127) {
        if (reader.length > 0) {
            uart_write_string("\b \b");
        }
    } else {
        uart_write_char(c);
    }
}

static void process_line(char *line)
{
    char  *argv[TOK_MAX_ARGS];
    size_t argc = 0;

    if (tok_split(line, argv, TOK_MAX_ARGS, &argc) != TOK_OK) {
        printf("ERROR: too many arguments (max %d)\n", TOK_MAX_ARGS);
        return;
    }
    if (commands_run(argc, argv) == CLI_ERR_UNKNOWN) {
        printf("ERROR: unknown command '%s' (try 'help')\n", argv[0]);
    }
}

int main(void)
{
    char c;

    uart_init();
    device_reset();
    lr_init(&reader);

    printf("\nembedded-cli-c on STM32F407. Type 'help'.\n");
    print_prompt();

    while (1) {
        const char *line = NULL;
        lr_status_t status;

        if (!uart_read_char(&c)) {
            continue;                 /* no key yet, look again */
        }
        echo(c);
        lr_put_char(&reader, c);

        status = lr_get_line(&reader, &line);
        if (status == LR_LINE_READY) {
            process_line((char *)line);
            print_prompt();
        } else if (status == LR_OVERFLOW) {
            printf("ERROR: line too long (max %d)\n", LR_LINE_MAX);
            print_prompt();
        } else if (c == '\r') {
            print_prompt();           /* empty line: just a new prompt */
        }
    }
}