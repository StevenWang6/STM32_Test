/*
 * mcu_sim.h - MCU Peripheral Simulation for x86 testing
 *
 * Provides fake register structures that can be written/read
 * by driver code compiled for x86.  No cycle emulation —
 * just verifies register-level protocol.
 *
 * License: Same as drivers/
 */

#ifndef MCU_SIM_H
#define MCU_SIM_H

#include <stdint.h>
#include <string.h>
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>

/* ------------------------------------------------------------------ *
 *  BSRR/BRR tracking helpers (call after driver writes these)         *
 * ------------------------------------------------------------------ */
void sim_track_bsrr(int port, uint32_t val);
void sim_track_brr(int port, uint32_t val);

/* ------------------------------------------------------------------ *
 *  User-controlled input simulation                                   *
 * ------------------------------------------------------------------ */
void sim_set_gpio_idr(int port, uint32_t value);
void sim_reset(void);

/* Helper: after gpio_pin_toggle/gpio_pin_write, sync ODR shadow */
void sim_sync_odr_from_regs(void);

/* ------------------------------------------------------------------ *
 *  GPIO simulation structure                                          *
 * ------------------------------------------------------------------ */
typedef struct {
    volatile uint32_t CRL;
    volatile uint32_t CRH;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;   /* RW — stores last write value */
    volatile uint32_t BRR;    /* RW — stores last write value */
    volatile uint32_t LCKR;
} GPIO_TypeDef;

/* ------------------------------------------------------------------ *
 *  USART simulation structure                                         *
 * ------------------------------------------------------------------ */
typedef struct {
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t BRR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t CR3;
    volatile uint32_t GTPR;
} USART_TypeDef;

/* ------------------------------------------------------------------ *
 *  SPI simulation structure                                           *
 * ------------------------------------------------------------------ */
typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t CRCPR;
    volatile uint32_t RXCRCR;
    volatile uint32_t TXCRCR;
    volatile uint32_t I2SCFGR;
    volatile uint32_t I2SPR;
} SPI_TypeDef;

/* ------------------------------------------------------------------ *
 *  RCC simulation structure                                           *
 * ------------------------------------------------------------------ */
typedef struct {
    volatile uint32_t CR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t APB2RSTR;
    volatile uint32_t APB1RSTR;
    volatile uint32_t AHBENR;
    volatile uint32_t APB2ENR;
    volatile uint32_t APB1ENR;
    volatile uint32_t BDCR;
    volatile uint32_t CSR;
} RCC_TypeDef;

/* Port index helpers for test files */
#define PORT_IDX(gpio_ptr) \
    ((gpio_ptr) == GPIOA ? 0 : \
     (gpio_ptr) == GPIOB ? 1 : \
     (gpio_ptr) == GPIOC ? 2 : \
     (gpio_ptr) == GPIOD ? 3 : 4)

/*
 * Tracking state exposed for test verification.
 * Indexed by port: 0=A, 1=B, 2=C, 3=D, 4=E
 */
extern unsigned g_gpio_bsrr_writes[5];
extern unsigned g_gpio_brr_writes[5];
extern uint32_t g_gpio_odr_shadow[5];   /* synced via sim_sync_odr_from_regs */
extern uint32_t g_gpio_idr_stimulus[5]; /* set via sim_set_gpio_idr */

/*
 * There is no guarantee that the sim syncs ODR during BSRR/BRR writes
 * without intercepting the write operation.  
 * 
 * Call sim_sync_odr_from_regs() in test code between write operations
 * and ODR reads to reflect what the real hardware would have done
 * (BSRR sets ODR bits, BRR clears ODR bits).
 */

#endif /* MCU_SIM_H */
