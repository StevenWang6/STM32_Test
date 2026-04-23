# Makefile for STM32 Driver Test Project
PREFIX = arm-none-eabi-
CC = $(PREFIX)gcc
OBJCOPY = $(PREFIX)objcopy
SIZE = $(PREFIX)size

CFLAGS = -mcpu=cortex-m3 -mthumb \
         -Og -g \
         -Wall -Wextra \
         -ffunction-sections -fdata-sections \
         -DSTM32F103x8 \
         -Iinc \
         -I../drivers/inc

LDFLAGS = -mcpu=cortex-m3 -mthumb \
          -Tstm32f103c8t6.ld \
          -Wl,--gc-sections \
          --specs=nano.specs \
          --specs=nosys.specs

# Source files
SRC_DIR = src
DRIVERS_DIR = ../drivers/src
BUILD_DIR = build

# Application sources
APP_SRCS = $(SRC_DIR)/main.c

# Driver sources
DRIVER_SRCS = \
    $(DRIVERS_DIR)/gpio/gpio.c \
    $(DRIVERS_DIR)/uart/uart.c \
    $(DRIVERS_DIR)/spi/spi.c

# Assembly sources
ASM_SRCS = ../blink/src/startup_stm32f103xb.s

# All sources
ALL_SRCS = $(APP_SRCS) $(DRIVER_SRCS) $(ASM_SRCS)

# Object files
OBJS = $(ALL_SRCS:%.c=$(BUILD_DIR)/%.o) $(ASM_SRCS:%.s=$(BUILD_DIR)/%.o)

# Target
TARGET = build/driver-test

all: $(TARGET).elf $(TARGET).bin $(TARGET).hex

$(TARGET).elf: $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $(OBJS)
	$(SIZE) $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

# Compile C files
$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

# Compile assembly files
$(BUILD_DIR)/%.o: %.s
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)

flash: $(TARGET).bin
	@echo "Flashing to STM32..."
	st-flash write $< 0x8000000

.PHONY: all clean flash