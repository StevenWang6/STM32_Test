/* 
 * spi.h - SPI Driver for STM32F103
 */

#ifndef SPI_H
#define SPI_H

#include "stm32f103xb.h"
#include "gpio/gpio.h"

/* SPI Ports */
typedef enum {
    SPI_PORT_1 = 0,  /* SPI1 - APB2 */
    SPI_PORT_2       /* SPI2 - APB1 */
} SPI_Port;

/* SPI Mode */
typedef enum {
    SPI_MODE_0 = 0,  /* CPOL=0, CPHA=0 */
    SPI_MODE_1,      /* CPOL=0, CPHA=1 */
    SPI_MODE_2,      /* CPOL=1, CPHA=0 */
    SPI_MODE_3       /* CPOL=1, CPHA=1 */
} SPI_Mode;

/* SPI Data Size */
typedef enum {
    SPI_DATA_8BIT = 0,
    SPI_DATA_16BIT = 1
} SPI_DataSize;

/* SPI Baud Rate Prescaler */
typedef enum {
    SPI_BAUD_DIV2 = 0,    /* PCLK/2 */
    SPI_BAUD_DIV4,        /* PCLK/4 */
    SPI_BAUD_DIV8,        /* PCLK/8 */
    SPI_BAUD_DIV16,       /* PCLK/16 */
    SPI_BAUD_DIV32,       /* PCLK/32 */
    SPI_BAUD_DIV64,       /* PCLK/64 */
    SPI_BAUD_DIV128,      /* PCLK/128 */
    SPI_BAUD_DIV256       /* PCLK/256 */
} SPI_BaudRate;

/* SPI Bit Order */
typedef enum {
    SPI_BITORDER_MSB_FIRST = 0,
    SPI_BITORDER_LSB_FIRST = 1
} SPI_BitOrder;

/* SPI Configuration Structure */
typedef struct {
    SPI_Mode mode;
    SPI_DataSize data_size;
    SPI_BaudRate baud_rate;
    SPI_BitOrder bit_order;
} SPI_Config;

/* Function Prototypes */
void spi_init(SPI_Port port, SPI_Config* config);
void spi_deinit(SPI_Port port);
uint8_t spi_transfer_byte(SPI_Port port, uint8_t data);
uint16_t spi_transfer_word(SPI_Port port, uint16_t data);
void spi_transfer_buffer(SPI_Port port, uint8_t* tx_buffer, uint8_t* rx_buffer, uint32_t length);
void spi_cs_low(SPI_Port port);
void spi_cs_high(SPI_Port port);

/* Helper Macros */
#define SPI_TRANSFER(port, data)     spi_transfer_byte(port, data)
#define SPI_TRANSFER_WORD(port, data) spi_transfer_word(port, data)
#define SPI_CS_LOW(port)             spi_cs_low(port)
#define SPI_CS_HIGH(port)            spi_cs_high(port)

/* Default Configuration */
#define SPI_DEFAULT_CONFIG { \
    .mode = SPI_MODE_0, \
    .data_size = SPI_DATA_8BIT, \
    .baud_rate = SPI_BAUD_DIV8, \
    .bit_order = SPI_BITORDER_MSB_FIRST \
}

#endif /* SPI_H */