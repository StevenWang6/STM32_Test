/* 
 * spi.c - SPI Driver Implementation for STM32F103
 */

#include "spi/spi.h"

/* Get SPI pointer from port */
static SPI_TypeDef* get_spi_port(SPI_Port port) {
    switch (port) {
        case SPI_PORT_1: return SPI1;
        case SPI_PORT_2: return SPI2;
        default: return SPI1;
    }
}

/* Get RCC enable bit for SPI port */
static uint32_t get_spi_rcc_bit(SPI_Port port) {
    switch (port) {
        case SPI_PORT_1: return RCC_APB2ENR_SPI1EN;
        case SPI_PORT_2: return RCC_APB1ENR_SPI2EN;
        default: return RCC_APB2ENR_SPI1EN;
    }
}

/* Configure GPIO pins for SPI */
static void spi_configure_pins(SPI_Port port) {
    switch (port) {
        case SPI_PORT_1:
            /* SPI1: 
             * PA4 - NSS (CS) 
             * PA5 - SCK
             * PA6 - MISO
             * PA7 - MOSI
             */
            gpio_pin_config(GPIO_PORT_A, GPIO_PIN_4, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_OUTPUT_PUSHPULL);
            gpio_pin_config(GPIO_PORT_A, GPIO_PIN_5, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_AF_PUSHPULL);
            gpio_pin_config(GPIO_PORT_A, GPIO_PIN_6, GPIO_MODE_INPUT, GPIO_CNF_INPUT_FLOATING);
            gpio_pin_config(GPIO_PORT_A, GPIO_PIN_7, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_AF_PUSHPULL);
            
            /* Set CS high initially */
            GPIO_SET(GPIO_PORT_A, GPIO_PIN_4);
            break;
            
        case SPI_PORT_2:
            /* SPI2:
             * PB12 - NSS (CS)
             * PB13 - SCK
             * PB14 - MISO
             * PB15 - MOSI
             */
            gpio_pin_config(GPIO_PORT_B, GPIO_PIN_12, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_OUTPUT_PUSHPULL);
            gpio_pin_config(GPIO_PORT_B, GPIO_PIN_13, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_AF_PUSHPULL);
            gpio_pin_config(GPIO_PORT_B, GPIO_PIN_14, GPIO_MODE_INPUT, GPIO_CNF_INPUT_FLOATING);
            gpio_pin_config(GPIO_PORT_B, GPIO_PIN_15, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_AF_PUSHPULL);
            
            /* Set CS high initially */
            GPIO_SET(GPIO_PORT_B, GPIO_PIN_12);
            break;
    }
}

/* Get CS pin for SPI port */
static void spi_get_cs_pin(SPI_Port port, GPIO_Port* gpio_port, GPIO_Pin* gpio_pin) {
    switch (port) {
        case SPI_PORT_1:
            *gpio_port = GPIO_PORT_A;
            *gpio_pin = GPIO_PIN_4;
            break;
        case SPI_PORT_2:
            *gpio_port = GPIO_PORT_B;
            *gpio_pin = GPIO_PIN_12;
            break;
        default:
            *gpio_port = GPIO_PORT_A;
            *gpio_pin = GPIO_PIN_4;
            break;
    }
}

/* Initialize SPI */
void spi_init(SPI_Port port, SPI_Config* config) {
    SPI_TypeDef* spi = get_spi_port(port);
    
    /* Enable SPI clock */
    if (port == SPI_PORT_1) {
        RCC->APB2ENR |= get_spi_rcc_bit(port);
    } else {
        RCC->APB1ENR |= get_spi_rcc_bit(port);
    }
    
    /* Configure GPIO pins */
    spi_configure_pins(port);
    
    /* Disable SPI before configuration */
    spi->CR1 &= ~SPI_CR1_SPE;
    
    /* Configure as master */
    spi->CR1 |= SPI_CR1_MSTR;
    
    /* Configure mode (CPOL and CPHA) */
    spi->CR1 &= ~(SPI_CR1_CPOL | SPI_CR1_CPHA);
    switch (config->mode) {
        case SPI_MODE_0:  /* CPOL=0, CPHA=0 */
            break;
        case SPI_MODE_1:  /* CPOL=0, CPHA=1 */
            spi->CR1 |= SPI_CR1_CPHA;
            break;
        case SPI_MODE_2:  /* CPOL=1, CPHA=0 */
            spi->CR1 |= SPI_CR1_CPOL;
            break;
        case SPI_MODE_3:  /* CPOL=1, CPHA=1 */
            spi->CR1 |= SPI_CR1_CPOL | SPI_CR1_CPHA;
            break;
    }
    
    /* Configure data size */
    if (config->data_size == SPI_DATA_16BIT) {
        spi->CR1 |= SPI_CR1_DFF;  /* 16-bit data frame */
    } else {
        spi->CR1 &= ~SPI_CR1_DFF; /* 8-bit data frame */
    }
    
    /* Configure baud rate */
    spi->CR1 &= ~SPI_CR1_BR;  /* Clear baud rate bits */
    spi->CR1 |= (config->baud_rate << 3);
    
    /* Configure bit order */
    if (config->bit_order == SPI_BITORDER_LSB_FIRST) {
        spi->CR1 |= SPI_CR1_LSBFIRST;
    } else {
        spi->CR1 &= ~SPI_CR1_LSBFIRST;
    }
    
    /* Software slave management */
    spi->CR1 |= SPI_CR1_SSM | SPI_CR1_SSI;
    
    /* Enable SPI */
    spi->CR1 |= SPI_CR1_SPE;
}

/* Deinitialize SPI */
void spi_deinit(SPI_Port port) {
    SPI_TypeDef* spi = get_spi_port(port);
    
    /* Disable SPI */
    spi->CR1 &= ~SPI_CR1_SPE;
    
    /* Disable clock */
    if (port == SPI_PORT_1) {
        RCC->APB2ENR &= ~get_spi_rcc_bit(port);
    } else {
        RCC->APB1ENR &= ~get_spi_rcc_bit(port);
    }
}

/* Transfer a byte (8-bit) */
uint8_t spi_transfer_byte(SPI_Port port, uint8_t data) {
    SPI_TypeDef* spi = get_spi_port(port);
    
    /* Wait for transmit buffer to be empty */
    while (!(spi->SR & SPI_SR_TXE));
    
    /* Send data */
    *((volatile uint8_t*)&spi->DR) = data;
    
    /* Wait for receive buffer to be not empty */
    while (!(spi->SR & SPI_SR_RXNE));
    
    /* Read received data */
    return *((volatile uint8_t*)&spi->DR);
}

/* Transfer a word (16-bit) */
uint16_t spi_transfer_word(SPI_Port port, uint16_t data) {
    SPI_TypeDef* spi = get_spi_port(port);
    
    /* Wait for transmit buffer to be empty */
    while (!(spi->SR & SPI_SR_TXE));
    
    /* Send data */
    spi->DR = data;
    
    /* Wait for receive buffer to be not empty */
    while (!(spi->SR & SPI_SR_RXNE));
    
    /* Read received data */
    return spi->DR;
}

/* Transfer a buffer */
void spi_transfer_buffer(SPI_Port port, uint8_t* tx_buffer, uint8_t* rx_buffer, uint32_t length) {
    SPI_TypeDef* spi = get_spi_port(port);
    
    for (uint32_t i = 0; i < length; i++) {
        /* Wait for transmit buffer to be empty */
        while (!(spi->SR & SPI_SR_TXE));
        
        /* Send data */
        *((volatile uint8_t*)&spi->DR) = tx_buffer ? tx_buffer[i] : 0xFF;
        
        /* Wait for receive buffer to be not empty */
        while (!(spi->SR & SPI_SR_RXNE));
        
        /* Read received data */
        if (rx_buffer) {
            rx_buffer[i] = *((volatile uint8_t*)&spi->DR);
        } else {
            (void)*((volatile uint8_t*)&spi->DR);  /* Discard */
        }
    }
}

/* Set CS low (select device) */
void spi_cs_low(SPI_Port port) {
    GPIO_Port gpio_port;
    GPIO_Pin gpio_pin;
    
    spi_get_cs_pin(port, &gpio_port, &gpio_pin);
    GPIO_RESET(gpio_port, gpio_pin);
}

/* Set CS high (deselect device) */
void spi_cs_high(SPI_Port port) {
    GPIO_Port gpio_port;
    GPIO_Pin gpio_pin;
    
    spi_get_cs_pin(port, &gpio_port, &gpio_pin);
    GPIO_SET(gpio_port, gpio_pin);
}