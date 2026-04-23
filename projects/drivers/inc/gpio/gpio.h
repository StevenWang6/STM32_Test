/* 
 * gpio.h - GPIO Driver for STM32F103
 */

#ifndef GPIO_H
#define GPIO_H

#include "stm32f103xb.h"

/* GPIO Ports */
typedef enum {
    GPIO_PORT_A = 0,
    GPIO_PORT_B,
    GPIO_PORT_C,
    GPIO_PORT_D,
    GPIO_PORT_E
} GPIO_Port;

/* GPIO Pins */
typedef enum {
    GPIO_PIN_0 = 0,
    GPIO_PIN_1,
    GPIO_PIN_2,
    GPIO_PIN_3,
    GPIO_PIN_4,
    GPIO_PIN_5,
    GPIO_PIN_6,
    GPIO_PIN_7,
    GPIO_PIN_8,
    GPIO_PIN_9,
    GPIO_PIN_10,
    GPIO_PIN_11,
    GPIO_PIN_12,
    GPIO_PIN_13,
    GPIO_PIN_14,
    GPIO_PIN_15
} GPIO_Pin;

/* GPIO Modes */
typedef enum {
    GPIO_MODE_INPUT = 0,
    GPIO_MODE_OUTPUT_10MHZ,
    GPIO_MODE_OUTPUT_2MHZ,
    GPIO_MODE_OUTPUT_50MHZ
} GPIO_Mode;

/* GPIO Configuration */
typedef enum {
    GPIO_CNF_INPUT_ANALOG = 0,
    GPIO_CNF_INPUT_FLOATING,
    GPIO_CNF_INPUT_PULLUP_PULLDOWN,
    GPIO_CNF_OUTPUT_PUSHPULL,
    GPIO_CNF_OUTPUT_OPENDRAIN,
    GPIO_CNF_AF_PUSHPULL,
    GPIO_CNF_AF_OPENDRAIN
} GPIO_Config;

/* GPIO State */
typedef enum {
    GPIO_LOW = 0,
    GPIO_HIGH = 1
} GPIO_State;

/* Function Prototypes */
void gpio_init(void);
void gpio_pin_config(GPIO_Port port, GPIO_Pin pin, GPIO_Mode mode, GPIO_Config config);
void gpio_pin_write(GPIO_Port port, GPIO_Pin pin, GPIO_State state);
GPIO_State gpio_pin_read(GPIO_Port port, GPIO_Pin pin);
void gpio_pin_toggle(GPIO_Port port, GPIO_Pin pin);

/* Helper Macros */
#define GPIO_SET(port, pin)    gpio_pin_write(port, pin, GPIO_HIGH)
#define GPIO_RESET(port, pin)  gpio_pin_write(port, pin, GPIO_LOW)
#define GPIO_TOGGLE(port, pin) gpio_pin_toggle(port, pin)
#define GPIO_READ(port, pin)   gpio_pin_read(port, pin)

#endif /* GPIO_H */