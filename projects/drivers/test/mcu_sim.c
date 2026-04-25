/*
 * mcu_sim.c - MCU Peripheral Simulation Implementation
 */

#include "mcu_sim.h"

/* Real peripheral instances */
static GPIO_TypeDef gpio_instances[5];
static RCC_TypeDef rcc_instance;
static USART_TypeDef uart_instances[3];
static SPI_TypeDef spi_instances[2];

/* Peripheral pointers */
GPIO_TypeDef * const GPIOA = &gpio_instances[0];
GPIO_TypeDef * const GPIOB = &gpio_instances[1];
GPIO_TypeDef * const GPIOC = &gpio_instances[2];
GPIO_TypeDef * const GPIOD = &gpio_instances[3];
GPIO_TypeDef * const GPIOE = &gpio_instances[4];

RCC_TypeDef * const RCC = &rcc_instance;

USART_TypeDef * const USART1 = &uart_instances[0];
USART_TypeDef * const USART2 = &uart_instances[1];
USART_TypeDef * const USART3 = &uart_instances[2];

SPI_TypeDef * const SPI1 = &spi_instances[0];
SPI_TypeDef * const SPI2 = &spi_instances[1];

/* Tracking state */
unsigned g_gpio_bsrr_writes[5] = {0};
unsigned g_gpio_brr_writes[5] = {0};
uint32_t g_gpio_odr_shadow[5] = {0};
uint32_t g_gpio_idr_stimulus[5] = {0};
uint32_t g_spi_miso_stimulus[2] = {0};

void sim_reset(void) {
    memset(gpio_instances, 0, sizeof(gpio_instances));
    memset(uart_instances, 0, sizeof(uart_instances));
    memset(spi_instances, 0, sizeof(spi_instances));
    memset(&rcc_instance, 0, sizeof(rcc_instance));
    memset(g_gpio_bsrr_writes, 0, sizeof(g_gpio_bsrr_writes));
    memset(g_gpio_brr_writes, 0, sizeof(g_gpio_brr_writes));
    memset(g_gpio_odr_shadow, 0, sizeof(g_gpio_odr_shadow));
    memset(g_gpio_idr_stimulus, 0, sizeof(g_gpio_idr_stimulus));
    memset(g_spi_miso_stimulus, 0, sizeof(g_spi_miso_stimulus));
}

void sim_set_gpio_idr(int port, uint32_t value) {
    if (port >= 0 && port < 5) {
        gpio_instances[port].IDR = value;
        g_gpio_idr_stimulus[port] = value;
    }
}

void sim_set_spi_miso(int port, uint32_t value) {
    if (port >= 0 && port < 2) {
        g_spi_miso_stimulus[port] = value;
        spi_instances[port].DR = value;
    }
}

/* 
 * After a SPI DR write, simulate the full-duplex response:
 * - The written value stays in DR's low byte (MOSI)
 * - The DR is then loaded with the MISO stimulus value
 *   (simulating the shift register exchange)
 */
void sim_spi_transfer_complete(int port, uint8_t mosi_byte) {
    if (port >= 0 && port < 2) {
        /* DR retains the MISO response value */
        spi_instances[port].DR = (spi_instances[port].DR & 0xFFFF0000) |
                                 (g_spi_miso_stimulus[port] & 0xFF);
    }
}

void sim_sync_odr_from_regs(void) {
    for (int i = 0; i < 5; i++) {
        uint32_t odr = gpio_instances[i].ODR;
        odr |= gpio_instances[i].BSRR;
        odr &= ~gpio_instances[i].BRR;
        gpio_instances[i].ODR = odr;
        g_gpio_odr_shadow[i] = odr;
        gpio_instances[i].BSRR = 0;
        gpio_instances[i].BRR = 0;
    }
}
