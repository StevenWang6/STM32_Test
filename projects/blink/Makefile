# Simple STM32 Makefile
PREFIX = arm-none-eabi-
CC = $(PREFIX)gcc
OBJCOPY = $(PREFIX)objcopy
SIZE = $(PREFIX)size

CFLAGS = -mcpu=cortex-m3 -mthumb \
         -Og -g \
         -Wall -Wextra \
         -ffunction-sections -fdata-sections \
         -DSTM32F103x8

LDFLAGS = -mcpu=cortex-m3 -mthumb \
          -Tstm32f103c8t6.ld \
          -Wl,--gc-sections \
          --specs=nano.specs \
          --specs=nosys.specs

SRCS = src/main.c
ASM_SRCS = src/startup_stm32f103xb.s
OBJS = $(SRCS:src/%.c=build/%.o) $(ASM_SRCS:src/%.s=build/%.o)
TARGET = build/blink

all: $(TARGET).elf $(TARGET).bin $(TARGET).hex

$(TARGET).elf: $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $(OBJS)
	$(SIZE) $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

build/%.o: src/%.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

build/%.o: src/%.s
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build

.PHONY: all clean