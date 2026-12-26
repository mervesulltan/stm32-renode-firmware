CC      = arm-none-eabi-gcc
RENODE ?= C:/renode/renode_1.17.1-portable/renode.exe

CPU     = -mcpu=cortex-m4 -mthumb
CFLAGS  = $(CPU) -std=c11 -Wall -Wextra -O0 -g -ffreestanding -Iinclude
LDFLAGS = $(CPU) -nostartfiles --specs=nano.specs -T linker.ld

OBJS    = $(patsubst src/%.c,%.o,$(wildcard src/*.c))
HEADERS = $(wildcard include/*.h)

ifeq ($(OS),Windows_NT)
    RM_FILES = del /q $(OBJS) firmware.elf
else
    RM_FILES = rm -f $(OBJS) firmware.elf
endif

all: firmware.elf

firmware.elf: $(OBJS) linker.ld
	$(CC) $(LDFLAGS) $(OBJS) -o $@

%.o: src/%.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

run: firmware.elf
	$(RENODE) blink.resc

clean:
	$(RM_FILES)

.PHONY: all run clean