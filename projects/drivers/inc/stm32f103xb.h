/* 
 * stm32f103xb.h - STM32F103xB Register Definitions
 * Based on CMSIS for STM32F103xB
 */

#ifndef STM32F103XB_H
#define STM32F103XB_H

#include <stdint.h>

/* Memory map */
#define PERIPH_BASE            0x40000000U
#define APB1PERIPH_BASE        PERIPH_BASE
#define APB2PERIPH_BASE        (PERIPH_BASE + 0x10000U)
#define AHBPERIPH_BASE         (PERIPH_BASE + 0x20000U)

/* GPIO Ports */
#define GPIOA_BASE             (APB2PERIPH_BASE + 0x0800U)
#define GPIOB_BASE             (APB2PERIPH_BASE + 0x0C00U)
#define GPIOC_BASE             (APB2PERIPH_BASE + 0x1000U)
#define GPIOD_BASE             (APB2PERIPH_BASE + 0x1400U)
#define GPIOE_BASE             (APB2PERIPH_BASE + 0x1800U)
#define GPIOF_BASE             (APB2PERIPH_BASE + 0x1C00U)
#define GPIOG_BASE             (APB2PERIPH_BASE + 0x2000U)

/* USART */
#define USART1_BASE            (APB2PERIPH_BASE + 0x3800U)
#define USART2_BASE            (APB1PERIPH_BASE + 0x4400U)
#define USART3_BASE            (APB1PERIPH_BASE + 0x4800U)

/* SPI */
#define SPI1_BASE              (APB2PERIPH_BASE + 0x3000U)
#define SPI2_BASE              (APB1PERIPH_BASE + 0x3800U)

/* RCC */
#define RCC_BASE               (APB2PERIPH_BASE + 0x9000U)

/* GPIO Register Structure */
typedef struct {
    volatile uint32_t CRL;     /* GPIO port configuration register low */
    volatile uint32_t CRH;     /* GPIO port configuration register high */
    volatile uint32_t IDR;     /* GPIO port input data register */
    volatile uint32_t ODR;     /* GPIO port output data register */
    volatile uint32_t BSRR;    /* GPIO port bit set/reset register */
    volatile uint32_t BRR;     /* GPIO port bit reset register */
    volatile uint32_t LCKR;    /* GPIO port configuration lock register */
} GPIO_TypeDef;

/* USART Register Structure */
typedef struct {
    volatile uint32_t SR;      /* Status register */
    volatile uint32_t DR;      /* Data register */
    volatile uint32_t BRR;     /* Baud rate register */
    volatile uint32_t CR1;     /* Control register 1 */
    volatile uint32_t CR2;     /* Control register 2 */
    volatile uint32_t CR3;     /* Control register 3 */
    volatile uint32_t GTPR;    /* Guard time and prescaler register */
} USART_TypeDef;

/* SPI Register Structure */
typedef struct {
    volatile uint32_t CR1;     /* Control register 1 */
    volatile uint32_t CR2;     /* Control register 2 */
    volatile uint32_t SR;      /* Status register */
    volatile uint32_t DR;      /* Data register */
    volatile uint32_t CRCPR;   /* CRC polynomial register */
    volatile uint32_t RXCRCR;  /* RX CRC register */
    volatile uint32_t TXCRCR;  /* TX CRC register */
    volatile uint32_t I2SCFGR; /* I2S configuration register */
    volatile uint32_t I2SPR;   /* I2S prescaler register */
} SPI_TypeDef;

/* RCC Register Structure */
typedef struct {
    volatile uint32_t CR;      /* Clock control register */
    volatile uint32_t CFGR;    /* Clock configuration register */
    volatile uint32_t CIR;     /* Clock interrupt register */
    volatile uint32_t APB2RSTR;/* APB2 peripheral reset register */
    volatile uint32_t APB1RSTR;/* APB1 peripheral reset register */
    volatile uint32_t AHBENR;  /* AHB peripheral clock enable register */
    volatile uint32_t APB2ENR; /* APB2 peripheral clock enable register */
    volatile uint32_t APB1ENR; /* APB1 peripheral clock enable register */
    volatile uint32_t BDCR;    /* Backup domain control register */
    volatile uint32_t CSR;     /* Control/status register */
} RCC_TypeDef;

/* Peripheral pointers */
#define GPIOA                 ((GPIO_TypeDef *)GPIOA_BASE)
#define GPIOB                 ((GPIO_TypeDef *)GPIOB_BASE)
#define GPIOC                 ((GPIO_TypeDef *)GPIOC_BASE)
#define GPIOD                 ((GPIO_TypeDef *)GPIOD_BASE)
#define GPIOE                 ((GPIO_TypeDef *)GPIOE_BASE)

#define USART1                ((USART_TypeDef *)USART1_BASE)
#define USART2                ((USART_TypeDef *)USART2_BASE)
#define USART3                ((USART_TypeDef *)USART3_BASE)

#define SPI1                  ((SPI_TypeDef *)SPI1_BASE)
#define SPI2                  ((SPI_TypeDef *)SPI2_BASE)

#define RCC                   ((RCC_TypeDef *)RCC_BASE)

/* RCC Clock Enable Bits */
#define RCC_APB2ENR_IOPAEN    (1 << 2)   /* GPIOA clock enable */
#define RCC_APB2ENR_IOPBEN    (1 << 3)   /* GPIOB clock enable */
#define RCC_APB2ENR_IOPCEN    (1 << 4)   /* GPIOC clock enable */
#define RCC_APB2ENR_IOPDEN    (1 << 5)   /* GPIOD clock enable */
#define RCC_APB2ENR_IOPEEN    (1 << 6)   /* GPIOE clock enable */
#define RCC_APB2ENR_USART1EN  (1 << 14)  /* USART1 clock enable */
#define RCC_APB2ENR_SPI1EN    (1 << 12)  /* SPI1 clock enable */
#define RCC_APB1ENR_USART2EN  (1 << 17)  /* USART2 clock enable */
#define RCC_APB1ENR_USART3EN  (1 << 18)  /* USART3 clock enable */
#define RCC_APB1ENR_SPI2EN    (1 << 14)  /* SPI2 clock enable */

/* GPIO Configuration (raw values for register programming) */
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
#define USART_SR_TXE          (1 << 7)   /* Transmit data register empty */
#define USART_SR_TC           (1 << 6)   /* Transmission complete */
#define USART_SR_RXNE         (1 << 5)   /* Read data register not empty */

/* USART Control Register 1 Bits */
#define USART_CR1_UE          (1 << 13)  /* USART enable */
#define USART_CR1_M           (1 << 12)  /* Word length */
#define USART_CR1_PCE         (1 << 10)  /* Parity control enable */
#define USART_CR1_PS          (1 << 9)   /* Parity selection */
#define USART_CR1_TE          (1 << 3)   /* Transmitter enable */
#define USART_CR1_RE          (1 << 2)   /* Receiver enable */

/* SPI Control Register 1 Bits */
#define SPI_CR1_CPHA          (1 << 0)   /* Clock phase */
#define SPI_CR1_CPOL          (1 << 1)   /* Clock polarity */
#define SPI_CR1_MSTR          (1 << 2)   /* Master selection */
#define SPI_CR1_BR            (7 << 3)   /* Baud rate control */
#define SPI_CR1_SPE           (1 << 6)   /* SPI enable */
#define SPI_CR1_LSBFIRST      (1 << 7)   /* Frame format */
#define SPI_CR1_SSI           (1 << 8)   /* Internal slave select */
#define SPI_CR1_SSM           (1 << 9)   /* Software slave management */
#define SPI_CR1_RXONLY        (1 << 10)  /* Receive only */
#define SPI_CR1_DFF           (1 << 11)  /* Data frame format */
#define SPI_CR1_CRCNEXT       (1 << 12)  /* CRC transfer next */
#define SPI_CR1_CRCEN         (1 << 13)  /* Hardware CRC calculation enable */
#define SPI_CR1_BIDIOE        (1 << 14)  /* Output enable in bidirectional mode */
#define SPI_CR1_BIDIMODE      (1 << 15)  /* Bidirectional data mode enable */

/* SPI Status Register Bits */
#define SPI_SR_RXNE           (1 << 0)   /* Receive buffer not empty */
#define SPI_SR_TXE            (1 << 1)   /* Transmit buffer empty */
#define SPI_SR_CHSIDE         (1 << 2)   /* Channel side */
#define SPI_SR_UDR            (1 << 3)   /* Underrun flag */
#define SPI_SR_CRCERR         (1 << 4)   /* CRC error flag */
#define SPI_SR_MODF           (1 << 5)   /* Mode fault */
#define SPI_SR_OVR            (1 << 6)   /* Overrun flag */
#define SPI_SR_BSY            (1 << 7)   /* Busy flag */

/* System Clock Frequency (Hz) */
#define SYSTEM_CLOCK_FREQ     72000000U  /* 72 MHz for STM32F103 */

#endif /* STM32F103XB_H */