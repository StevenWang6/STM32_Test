/* 
 * uart.h - UART Driver for STM32F103
 */

#ifndef UART_H
#define UART_H

#include "stm32f103xb.h"
#include "gpio/gpio.h"

/* UART Ports */
typedef enum {
    UART_PORT_1 = 0,  /* USART1 - APB2 */
    UART_PORT_2,      /* USART2 - APB1 */
    UART_PORT_3       /* USART3 - APB1 */
} UART_Port;

/* Baud Rates */
typedef enum {
    UART_BAUD_9600 = 9600,
    UART_BAUD_19200 = 19200,
    UART_BAUD_38400 = 38400,
    UART_BAUD_57600 = 57600,
    UART_BAUD_115200 = 115200,
    UART_BAUD_230400 = 230400,
    UART_BAUD_460800 = 460800,
    UART_BAUD_921600 = 921600
} UART_BaudRate;

/* Data Bits */
typedef enum {
    UART_DATA_8BITS = 0,
    UART_DATA_9BITS = 1
} UART_DataBits;

/* Stop Bits */
typedef enum {
    UART_STOP_1BIT = 0,
    UART_STOP_0_5BIT = 1,
    UART_STOP_2BITS = 2,
    UART_STOP_1_5BITS = 3
} UART_StopBits;

/* Parity */
typedef enum {
    UART_PARITY_NONE = 0,
    UART_PARITY_EVEN = 1,
    UART_PARITY_ODD = 2
} UART_Parity;

/* UART Configuration Structure */
typedef struct {
    UART_BaudRate baud_rate;
    UART_DataBits data_bits;
    UART_StopBits stop_bits;
    UART_Parity parity;
} UART_Config;

/* Function Prototypes */
void uart_init(UART_Port port, UART_Config* config);
void uart_deinit(UART_Port port);
void uart_send_byte(UART_Port port, uint8_t data);
void uart_send_string(UART_Port port, const char* str);
uint8_t uart_receive_byte(UART_Port port);
int uart_receive_ready(UART_Port port);
void uart_set_baudrate(UART_Port port, UART_BaudRate baud_rate);

/* Helper Macros */
#define UART_SEND(port, data)      uart_send_byte(port, data)
#define UART_SEND_STR(port, str)   uart_send_string(port, str)
#define UART_RECV(port)            uart_receive_byte(port)
#define UART_AVAILABLE(port)       uart_receive_ready(port)

/* Default Configuration */
#define UART_DEFAULT_CONFIG { \
    .baud_rate = UART_BAUD_115200, \
    .data_bits = UART_DATA_8BITS, \
    .stop_bits = UART_STOP_1BIT, \
    .parity = UART_PARITY_NONE \
}

#endif /* UART_H */