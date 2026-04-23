/* 
 * STM32F103C8T6 LED Blink Example
 * PC13 - LED on Blue Pill board
 */

#include <stdint.h>

// Memory addresses for STM32F103C8T6
#define PERIPH_BASE     0x40000000U
#define APB2PERIPH_BASE (PERIPH_BASE + 0x10000U)
#define GPIOC_BASE      (APB2PERIPH_BASE + 0x1000U)

// GPIO registers
typedef struct {
    volatile uint32_t CRL;
    volatile uint32_t CRH;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t BRR;
    volatile uint32_t LCKR;
} GPIO_TypeDef;

#define GPIOC ((GPIO_TypeDef *)GPIOC_BASE)

// RCC registers
#define RCC_BASE        (APB2PERIPH_BASE + 0x9000U)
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

#define RCC ((RCC_TypeDef *)RCC_BASE)

// System Control Block
#define SCB_BASE        0xE000ED00U
typedef struct {
    volatile uint32_t CPUID;
    volatile uint32_t ICSR;
    volatile uint32_t VTOR;
    volatile uint32_t AIRCR;
    volatile uint32_t SCR;
    volatile uint32_t CCR;
    volatile uint32_t SHPR[3];
    volatile uint32_t SHCSR;
    volatile uint32_t CFSR;
    volatile uint32_t HFSR;
    volatile uint32_t DFSR;
    volatile uint32_t MMFAR;
    volatile uint32_t BFAR;
    volatile uint32_t AFSR;
} SCB_TypeDef;

#define SCB ((SCB_TypeDef *)SCB_BASE)

// External symbols from linker script
extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss, _estack;

// Simple delay function
void delay(uint32_t count) {
    for (volatile uint32_t i = 0; i < count; i++) {
        __asm__("nop");
    }
}

// Initialize GPIO for LED (PC13)
void gpio_init(void) {
    // Enable clock for GPIOC
    RCC->APB2ENR |= (1 << 4);  // IOPCEN
    
    // Configure PC13 as output push-pull, max speed 2 MHz
    // CNF13[1:0] = 00: General purpose output push-pull
    // MODE13[1:0] = 10: Output mode, max speed 2 MHz
    GPIOC->CRH &= ~(0xF << 20);  // Clear bits 20-23
    GPIOC->CRH |= (0x2 << 20);   // Set MODE13 = 10
}

// Weak SystemInit function
__attribute__((weak)) void SystemInit(void) {
    // Set vector table offset
    SCB->VTOR = 0x08000000;
}

int main(void) {
    // Initialize GPIO
    gpio_init();
    
    // Main loop
    while (1) {
        // Turn LED on (PC13 low on Blue Pill)
        GPIOC->ODR &= ~(1 << 13);
        delay(500000);
        
        // Turn LED off (PC13 high)
        GPIOC->ODR |= (1 << 13);
        delay(500000);
    }
    
    return 0;
}