/* 
 * gpio.c - GPIO Driver Implementation for STM32F103
 */

#include "gpio/gpio.h"

/* Get GPIO pointer from port */
static GPIO_TypeDef* get_gpio_port(GPIO_Port port) {
    switch (port) {
        case GPIO_PORT_A: return GPIOA;
        case GPIO_PORT_B: return GPIOB;
        case GPIO_PORT_C: return GPIOC;
        case GPIO_PORT_D: return GPIOD;
        case GPIO_PORT_E: return GPIOE;
        default: return GPIOA;
    }
}

/* Get RCC enable bit for GPIO port */
static uint32_t get_gpio_rcc_bit(GPIO_Port port) {
    switch (port) {
        case GPIO_PORT_A: return RCC_APB2ENR_IOPAEN;
        case GPIO_PORT_B: return RCC_APB2ENR_IOPBEN;
        case GPIO_PORT_C: return RCC_APB2ENR_IOPCEN;
        case GPIO_PORT_D: return RCC_APB2ENR_IOPDEN;
        case GPIO_PORT_E: return RCC_APB2ENR_IOPEEN;
        default: return RCC_APB2ENR_IOPAEN;
    }
}

/* Initialize GPIO subsystem */
void gpio_init(void) {
    /* GPIO clocks are enabled on-demand in gpio_pin_config */
}

/* Configure a GPIO pin */
void gpio_pin_config(GPIO_Port port, GPIO_Pin pin, GPIO_Mode mode, GPIO_Config config) {
    GPIO_TypeDef* gpio = get_gpio_port(port);
    
    /* Enable GPIO clock */
    RCC->APB2ENR |= get_gpio_rcc_bit(port);
    
    /* Determine which register to use (CRL for pins 0-7, CRH for pins 8-15) */
    volatile uint32_t* config_reg;
    uint32_t pin_offset;
    
    if (pin < GPIO_PIN_8) {
        config_reg = &gpio->CRL;
        pin_offset = pin * 4;  /* 4 bits per pin in CRL */
    } else {
        config_reg = &gpio->CRH;
        pin_offset = (pin - 8) * 4;  /* 4 bits per pin in CRH */
    }
    
    /* Clear existing configuration */
    *config_reg &= ~(0xF << pin_offset);
    
    /* Build configuration value — STM32 CRL/CRH per-pin format:
     *   bits [1:0] = MODE
     *   bits [3:2] = CNF (configuration) */
    uint32_t config_value = 0;

    /* Set mode bits (low 2 bits) */
    switch (mode) {
        case GPIO_MODE_INPUT:
            config_value |= GPIO_REG_MODE_INPUT;
            break;
        case GPIO_MODE_OUTPUT_10MHZ:
            config_value |= GPIO_REG_MODE_OUTPUT_10MHZ;
            break;
        case GPIO_MODE_OUTPUT_2MHZ:
            config_value |= GPIO_REG_MODE_OUTPUT_2MHZ;
            break;
        case GPIO_MODE_OUTPUT_50MHZ:
            config_value |= GPIO_REG_MODE_OUTPUT_50MHZ;
            break;
    }

    /* Set configuration bits (high 2 bits) — shifted left 2 */
    switch (config) {
        case GPIO_CNF_INPUT_ANALOG:
            config_value |= GPIO_REG_CNF_INPUT_ANALOG << 2;
            break;
        case GPIO_CNF_INPUT_FLOATING:
            config_value |= GPIO_REG_CNF_INPUT_FLOATING << 2;
            break;
        case GPIO_CNF_INPUT_PULLUP_PULLDOWN:
            config_value |= GPIO_REG_CNF_INPUT_PULLUP << 2;
            /* Set ODR for pull-up/pull-down */
            if (mode == GPIO_MODE_INPUT) {
                gpio->ODR |= (1 << pin);  /* Pull-up */
            } else {
                gpio->ODR &= ~(1 << pin); /* Pull-down */
            }
            break;
        case GPIO_CNF_OUTPUT_PUSHPULL:
            config_value |= GPIO_REG_CNF_OUTPUT_PP << 2;
            break;
        case GPIO_CNF_OUTPUT_OPENDRAIN:
            config_value |= GPIO_REG_CNF_OUTPUT_OD << 2;
            break;
        case GPIO_CNF_AF_PUSHPULL:
            config_value |= GPIO_REG_CNF_AF_PP << 2;
            break;
        case GPIO_CNF_AF_OPENDRAIN:
            config_value |= GPIO_REG_CNF_AF_OD << 2;
            break;
    }
    
    /* Apply configuration */
    *config_reg |= (config_value << pin_offset);
}

/* Write to a GPIO pin */
void gpio_pin_write(GPIO_Port port, GPIO_Pin pin, GPIO_State state) {
    GPIO_TypeDef* gpio = get_gpio_port(port);
    
    if (state == GPIO_HIGH) {
        gpio->BSRR = (1 << pin);  /* Set bit */
    } else {
        gpio->BRR = (1 << pin);   /* Reset bit */
    }
}

/* Read from a GPIO pin */
GPIO_State gpio_pin_read(GPIO_Port port, GPIO_Pin pin) {
    GPIO_TypeDef* gpio = get_gpio_port(port);
    
    if (gpio->IDR & (1 << pin)) {
        return GPIO_HIGH;
    } else {
        return GPIO_LOW;
    }
}

/* Toggle a GPIO pin */
void gpio_pin_toggle(GPIO_Port port, GPIO_Pin pin) {
    GPIO_TypeDef* gpio = get_gpio_port(port);
    
    if (gpio->ODR & (1 << pin)) {
        gpio->BRR = (1 << pin);   /* Reset if high */
    } else {
        gpio->BSRR = (1 << pin);  /* Set if low */
    }
}