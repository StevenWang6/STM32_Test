/*
 * stm32f103xb.h - STM32F103xB Register Definitions (SIMULATION VERSION)
 *
 * This replaces the real stm32f103xb.h for x86 testing.
 *
 * Instead of using the real stm32f103xb.h (which defines peripherals
 * at fixed memory-mapped addresses), this simulation version uses
 * register structures with write-tracking hooks.
 *
 * Key differences from real hardware:
 * - BS/BRR tracks BSRR/BRR writes for verification
 * - BSRR and BRR are self-clearing (read back as 0)
 * - IDR is controlled via sim_set_gpio_idr()
 * - SR is controlled via sim_set_uart_sr() / sim_set_spi_sr()
 * - RCC enable tracking via sim_rcc_enable() callback
 * - U.SART DR writes and reads are tracked
 * - SPI DR writes and reads are tracked
 */

#ifndef STM32F103XB_H
#define STM32F103XB_H

#include <stdint.h>
#include "mcu_sim.h"

/* Peripheral pointers — declared extern, defined in mcu_sim.c */
extern GPIO_TypeDef * const GPIOA;
extern GPIO_TypeDef * const GPIOB;
extern GPIO_TypeDef * const GPIOC;
extern GPIO_TypeDef * const GPIOD;
extern GPIO_TypeDef * const GPIOE;

extern USART_TypeDef * const USART1;
extern USART_TypeDef * const USART2;
extern USART_TypeDef * const USART3;

extern SPI_TypeDef * const SPI1;
extern SPI_TypeDef * const SPI2;

extern RCC_TypeDef * const RCC;

/* RCC Clock Enable Bits */
#define RCC_APB2ENR_IOPAEN    (1 << 2)
#define RCC_APB2ENR_IOPBEN    (1 << 3)
#define RCC_APB2ENR_IOPCEN    (1 << 4)
#define RCC_APB2ENR_IOPDEN    (1 << 5)
#define RCC_APB2ENR_IOPEEN    (1 << 6)
#define RCC_APB2ENR_USART1EN  (1 << 14)
#define RCC_APB2ENR_SPI1EN    (1 << 12)
#define RCC_APB1ENR_USART2EN  (1 << 17)
#define RCC_APB1ENR_USART3EN  (1 << 18)
#define RCC_APB1ENR_SPI2EN    (1 << 14)

/* GPIO Configuration (raw values) */
#define GPIO_REG_MODE_INPUT       0x00
#define GPIO_REG_MODE_OUTPUT_10MHZ 0x01
#define GPIO_REG_MODE_OUTPUT_2MHZ  0x02
#define GPIO_REG_MODE_OUTPUT_50MHZ 0x03

#define GPIO_REG_CNF_INPUT_ANALOG  0x00
#define GPIO_REG_CNF_INPUT_FLOATING 0x01
#define GPIO_REG_CNF_INPUT_PULLUP  0x02
#define GPIO_REG_CNF_OUTPUT_PP      0x00
#define GPIO_REG_CNF_OUTPUT_OD      0x01
#define GPIO_REG_CNF_AF_PP          0x02
#define GPIO_REG_CNF_AF_OD          0x03

/* USART Status Register Bits */
#define USART_SR_TXE          (1 << 7)
#define USART_SR_TC           (1 << 6)
#define USART_SR_RXNE         (1 << 5)

/* USART Control Register 1 Bits */
#define USART_CR1_UE          (1 << 13)
#define USART_CR1_M           (1 << 12)
#define USART_CR1_PCE         (1 << 10)
#define USART_CR1_PS          (1 << 9)
#define USART_CR1_TE          (1 << 3)
#define USART_CR1_RE          (1 << 2)

/* SPI Control Register 1 Bits */
#define SPI_CR1_CPHA          (1 << 0)
#define SPI_CR1_CPOL          (1 << 1)
#define SPI_CR1_MSTR          (1 << 2)
#define SPI_CR1_BR            (7 << 3)
#define SPI_CR1_SPE           (1 << 6)
#define SPI_CR1_LSBFIRST      (1 << 7)
#define SPI_CR1_SSI           (1 << 8)
#define SPI_CR1_SSM           (1 << 9)
#define SPI_CR1_RXONLY        (1 << 10)
#define SPI_CR1_DFF           (1 << 11)
#define SPI_CR1_CRCNEXT       (1 << 12)
#define SPI_CR1_CRCEN         (1 << 13)
#define SPI_CR1_BIDIOE        (1 << 14)
#define SPI_CR1_BIDIMODE      (1 << 15)

/* SPI Status Register Bits */
#define SPI_SR_RXNE           (1 << 0)
#define SPI_SR_TXE            (1 << 1)
#define SPI_SR_CHSIDE         (1 << 2)
#define SPI_SR_UDR            (1 << 3)
#define SPI_SR_CRCERR         (1 << 4)
#define SPI_SR_MODF           (1 << 5)
#define SPI_SR_OVR            (1 << 6)
#define SPI_SR_BSY            (1 << 7)

/* System Clock Frequency (Hz) */
#define SYSTEM_CLOCK_FREQ     72000000U

#endif /* STM32F103XB_H */
