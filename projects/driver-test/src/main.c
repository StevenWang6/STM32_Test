/* 
 * main.c - UART and SPI Driver Test
 * Tests UART communication and SPI functionality
 */

#include "stm32f103xb.h"
#include "gpio/gpio.h"
#include "uart/uart.h"
#include "spi/spi.h"

/* External symbols from linker script */
extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss, _estack;

/* Simple delay function */
static void delay(uint32_t count) {
    for (volatile uint32_t i = 0; i < count; i++) {
        __asm__("nop");
    }
}

/* Weak SystemInit function */
__attribute__((weak)) void SystemInit(void) {
    /* Set vector table offset */
    extern uint32_t _estack;
    (void)_estack;  /* Reference to avoid unused warning */
    /* In a real implementation, we would set SCB->VTOR here */
}

/* Test GPIO functionality */
static void test_gpio(void) {
    /* Configure LED pin (PC13 on Blue Pill) */
    gpio_pin_config(GPIO_PORT_C, GPIO_PIN_13, GPIO_MODE_OUTPUT_2MHZ, GPIO_CNF_OUTPUT_PUSHPULL);
    
    /* Blink LED 3 times */
    for (int i = 0; i < 3; i++) {
        GPIO_RESET(GPIO_PORT_C, GPIO_PIN_13);  /* LED on */
        delay(500000);
        GPIO_SET(GPIO_PORT_C, GPIO_PIN_13);    /* LED off */
        delay(500000);
    }
}

/* Test UART functionality */
static void test_uart(void) {
    UART_Config uart_config = UART_DEFAULT_CONFIG;
    
    /* Initialize UART1 */
    uart_init(UART_PORT_1, &uart_config);
    
    /* Send test message */
    uart_send_string(UART_PORT_1, "\r\nUART Test: Hello from STM32!\r\n");
    
    /* Send numbers 0-9 */
    uart_send_string(UART_PORT_1, "Counting: ");
    for (int i = 0; i < 10; i++) {
        uart_send_byte(UART_PORT_1, '0' + i);
        uart_send_byte(UART_PORT_1, ' ');
    }
    uart_send_string(UART_PORT_1, "\r\n");
    
    /* Echo test (if connected) */
    uart_send_string(UART_PORT_1, "Echo test - type characters (they will be echoed back):\r\n");
}

/* Test SPI functionality */
static void test_spi(void) {
    SPI_Config spi_config = SPI_DEFAULT_CONFIG;
    
    /* Initialize SPI1 */
    spi_init(SPI_PORT_1, &spi_config);
    
    /* Simple SPI test - send and receive test pattern */
    uint8_t test_data[] = {0xAA, 0x55, 0x01, 0x80, 0xFF};
    uint8_t rx_buffer[5];
    
    /* Select device */
    spi_cs_low(SPI_PORT_1);
    
    /* Transfer test data */
    for (int i = 0; i < 5; i++) {
        rx_buffer[i] = spi_transfer_byte(SPI_PORT_1, test_data[i]);
    }
    
    /* Deselect device */
    spi_cs_high(SPI_PORT_1);
    
    /* The actual verification would depend on connected SPI device */
    /* For now, we just verify the driver works without errors */
}

/* Main function */
int main(void) {
    /* Initialize system */
    SystemInit();
    
    /* Test GPIO (LED blinking) */
    test_gpio();
    
    /* Test UART */
    test_uart();
    
    /* Test SPI */
    test_spi();
    
    /* Main loop */
    while (1) {
        /* Echo received characters */
        if (uart_receive_ready(UART_PORT_1)) {
            uint8_t ch = uart_receive_byte(UART_PORT_1);
            uart_send_byte(UART_PORT_1, ch);
            
            /* Toggle LED on each character */
            GPIO_TOGGLE(GPIO_PORT_C, GPIO_PIN_13);
        }
        
        /* Simple delay */
        delay(10000);
    }
    
    return 0;
}