/* 
 * uart.c - UART Driver Implementation for STM32F103
 */

#include "uart/uart.h"

/* Get USART pointer from port */
static USART_TypeDef* get_uart_port(UART_Port port) {
    switch (port) {
        case UART_PORT_1: return USART1;
        case UART_PORT_2: return USART2;
        case UART_PORT_3: return USART3;
        default: return USART1;
    }
}

/* Get RCC enable bit for UART port */
static uint32_t get_uart_rcc_bit(UART_Port port) {
    switch (port) {
        case UART_PORT_1: return RCC_APB2ENR_USART1EN;
        case UART_PORT_2: return RCC_APB1ENR_USART2EN;
        case UART_PORT_3: return RCC_APB1ENR_USART3EN;
        default: return RCC_APB2ENR_USART1EN;
    }
}

/* Get APB bus number for UART port (1 for APB1, 2 for APB2) */
static int get_uart_apb_bus(UART_Port port) {
    switch (port) {
        case UART_PORT_1: return 2;  /* APB2 */
        case UART_PORT_2: return 1;  /* APB1 */
        case UART_PORT_3: return 1;  /* APB1 */
        default: return 2;
    }
}

/* Configure GPIO pins for UART
 *
 * Pin Mapping:
 *   USART1: PA9  (TX)  --  PA10 (RX)     [APB2, 72MHz]
 *     - ST-Link VCP usually mapped to USART1
 *     - Connect USB-TTL: TXD->PA10(RX), RXD->PA9(TX), GND->GND
 *
 *   USART2: PA2  (TX)  --  PA3  (RX)     [APB1, 36MHz]
 *     - Alternative: PD5(TX)/PD6(RX) on some STM32 variants
 *
 *   USART3: PB10 (TX)  --  PB11 (RX)     [APB1, 36MHz]
 *     - Alternative: PC10(TX)/PC11(RX) on some STM32 variants
 *
 * Connection guide (Blue Pill STM32F103C8T6):
 *   Debug/Serial Console -> USART1 (PA9/PA10)
 *   Bluetooth Module      -> USART2 (PA2/PA3) or USART3 (PB10/PB11)
 *   RS485/Modbus          -> USART2 or USART3
 *   GPS Module            -> USART2 or USART3
 */
static void uart_configure_pins(UART_Port port) {
    switch (port) {
        case UART_PORT_1:
            /* USART1: PA9 (TX), PA10 (RX) — default serial console */
            gpio_pin_config(GPIO_PORT_A, GPIO_PIN_9, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_AF_PUSHPULL);
            gpio_pin_config(GPIO_PORT_A, GPIO_PIN_10, GPIO_MODE_INPUT, GPIO_CNF_INPUT_FLOATING);
            break;
        case UART_PORT_2:
            /* USART2: PA2 (TX), PA3 (RX) */
            gpio_pin_config(GPIO_PORT_A, GPIO_PIN_2, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_AF_PUSHPULL);
            gpio_pin_config(GPIO_PORT_A, GPIO_PIN_3, GPIO_MODE_INPUT, GPIO_CNF_INPUT_FLOATING);
            break;
        case UART_PORT_3:
            /* USART3: PB10 (TX), PB11 (RX) */
            gpio_pin_config(GPIO_PORT_B, GPIO_PIN_10, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_AF_PUSHPULL);
            gpio_pin_config(GPIO_PORT_B, GPIO_PIN_11, GPIO_MODE_INPUT, GPIO_CNF_INPUT_FLOATING);
            break;
    }
}

/* Calculate baud rate divisor */
static uint32_t calculate_baud_divisor(UART_Port port, UART_BaudRate baud_rate) {
    int apb_bus = get_uart_apb_bus(port);
    uint32_t pclk_freq;
    
    /* Get peripheral clock frequency */
    if (apb_bus == 1) {
        pclk_freq = SYSTEM_CLOCK_FREQ / 2;  /* APB1 is half of system clock (36MHz) */
    } else {
        pclk_freq = SYSTEM_CLOCK_FREQ;      /* APB2 is system clock (72MHz) */
    }
    
    /* Calculate divisor (BRR = PCLK / (16 * baud)) */
    return (pclk_freq + (8 * baud_rate)) / (16 * baud_rate);
}

/* Initialize UART */
void uart_init(UART_Port port, UART_Config* config) {
    USART_TypeDef* uart = get_uart_port(port);
    
    /* Enable UART clock */
    if (port == UART_PORT_1) {
        RCC->APB2ENR |= get_uart_rcc_bit(port);
    } else {
        RCC->APB1ENR |= get_uart_rcc_bit(port);
    }
    
    /* Configure GPIO pins */
    uart_configure_pins(port);
    
    /* Disable UART before configuration */
    uart->CR1 &= ~USART_CR1_UE;
    
    /* Configure baud rate */
    uart_set_baudrate(port, config->baud_rate);
    
    /* Configure word length */
    if (config->data_bits == UART_DATA_9BITS) {
        uart->CR1 |= USART_CR1_M;  /* 9 data bits */
    } else {
        uart->CR1 &= ~USART_CR1_M; /* 8 data bits */
    }
    
    /* Configure stop bits */
    uart->CR2 &= ~(3 << 12);  /* Clear stop bits */
    uart->CR2 |= (config->stop_bits << 12);
    
    /* Configure parity */
    if (config->parity != UART_PARITY_NONE) {
        uart->CR1 |= USART_CR1_PCE;  /* Parity control enable */
        if (config->parity == UART_PARITY_ODD) {
            uart->CR1 |= USART_CR1_PS;  /* Odd parity */
        } else {
            uart->CR1 &= ~USART_CR1_PS; /* Even parity */
        }
    } else {
        uart->CR1 &= ~USART_CR1_PCE;    /* No parity */
    }
    
    /* Enable transmitter and receiver */
    uart->CR1 |= USART_CR1_TE | USART_CR1_RE;
    
    /* Enable UART */
    uart->CR1 |= USART_CR1_UE;
}

/* Deinitialize UART */
void uart_deinit(UART_Port port) {
    USART_TypeDef* uart = get_uart_port(port);
    
    /* Disable UART */
    uart->CR1 &= ~USART_CR1_UE;
    
    /* Disable clock */
    if (port == UART_PORT_1) {
        RCC->APB2ENR &= ~get_uart_rcc_bit(port);
    } else {
        RCC->APB1ENR &= ~get_uart_rcc_bit(port);
    }
}

/* Send a byte */
void uart_send_byte(UART_Port port, uint8_t data) {
    USART_TypeDef* uart = get_uart_port(port);
    
    /* Wait for transmit buffer to be empty */
    while (!(uart->SR & USART_SR_TXE));
    
    /* Send data */
    uart->DR = data;
    
    /* Wait for transmission to complete */
    while (!(uart->SR & USART_SR_TC));
}

/* Send a string */
void uart_send_string(UART_Port port, const char* str) {
    while (*str) {
        uart_send_byte(port, *str++);
    }
}

/* Receive a byte */
uint8_t uart_receive_byte(UART_Port port) {
    USART_TypeDef* uart = get_uart_port(port);
    
    /* Wait for data to be available */
    while (!(uart->SR & USART_SR_RXNE));
    
    /* Read data */
    return (uint8_t)(uart->DR & 0xFF);
}

/* Check if data is available */
int uart_receive_ready(UART_Port port) {
    USART_TypeDef* uart = get_uart_port(port);
    return (uart->SR & USART_SR_RXNE) != 0;
}

/* Set baud rate */
void uart_set_baudrate(UART_Port port, UART_BaudRate baud_rate) {
    USART_TypeDef* uart = get_uart_port(port);
    
    /* Disable UART before changing baud rate */
    uint32_t cr1 = uart->CR1;
    uart->CR1 &= ~USART_CR1_UE;
    
    /* Calculate and set baud rate */
    uint32_t divisor = calculate_baud_divisor(port, baud_rate);
    uart->BRR = divisor;
    
    /* Restore UART enable state */
    uart->CR1 = cr1;
}