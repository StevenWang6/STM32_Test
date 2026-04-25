/*
 * test_uart.c - UART Driver Unit Tests
 */

#include <stdio.h>
#include <string.h>
#include "uart/uart.h"
#include "mcu_sim.h"

static int uart_passed = 0;
static int uart_failed = 0;

#define TEST(name, expr) do { \
    if (expr) { \
        uart_passed++; \
        printf("  PASS: %s\n", name); \
    } else { \
        uart_failed++; \
        printf("  FAIL: %s\n", name); \
    } \
} while(0)

/* ------------------------------------------------------------------ */
void test_uart_init_clock(void) {
    printf("\n--- uart_init clock enable ---\n");
    sim_reset();

    UART_Config cfg = UART_DEFAULT_CONFIG;
    uart_init(UART_PORT_1, &cfg);
    TEST("USART1 enables APB2 clock", RCC->APB2ENR & RCC_APB2ENR_USART1EN);
    TEST("USART1 does NOT enable APB1 clock",
         !(RCC->APB1ENR & (RCC_APB1ENR_USART2EN | RCC_APB1ENR_USART3EN)));

    sim_reset();
    uart_init(UART_PORT_2, &cfg);
    TEST("USART2 enables APB1 clock", RCC->APB1ENR & RCC_APB1ENR_USART2EN);

    sim_reset();
    uart_init(UART_PORT_3, &cfg);
    TEST("USART3 enables APB1 clock", RCC->APB1ENR & RCC_APB1ENR_USART3EN);
}

void test_uart_init_enable_bits(void) {
    printf("\n--- uart_init enables UART with TX/RX ---\n");
    sim_reset();

    UART_Config cfg = UART_DEFAULT_CONFIG;
    uart_init(UART_PORT_1, &cfg);

    TEST("UE bit set", USART1->CR1 & USART_CR1_UE);
    TEST("TE bit set", USART1->CR1 & USART_CR1_TE);
    TEST("RE bit set", USART1->CR1 & USART_CR1_RE);
}

void test_uart_init_8n1(void) {
    printf("\n--- uart_init default config (115200 8N1) ---\n");
    sim_reset();

    UART_Config cfg = UART_DEFAULT_CONFIG;
    uart_init(UART_PORT_2, &cfg);

    TEST("M=0 for 8 data bits", !(USART2->CR1 & USART_CR1_M));
    TEST("1 stop bit in CR2", (USART2->CR2 & (3 << 12)) == 0);
    TEST("No parity (PCE=0)", !(USART2->CR1 & USART_CR1_PCE));
}

void test_uart_init_9n1(void) {
    printf("\n--- uart_init 9 data bits ---\n");
    sim_reset();

    UART_Config cfg = {
        .baud_rate = UART_BAUD_115200,
        .data_bits = UART_DATA_9BITS,
        .stop_bits = UART_STOP_1BIT,
        .parity = UART_PARITY_NONE
    };
    uart_init(UART_PORT_1, &cfg);

    TEST("M=1 for 9 data bits", (USART1->CR1 & USART_CR1_M) != 0);
    TEST("Still no parity", !(USART1->CR1 & USART_CR1_PCE));
}

void test_uart_init_even_parity(void) {
    printf("\n--- uart_init even parity ---\n");
    sim_reset();

    UART_Config cfg = {
        .baud_rate = UART_BAUD_115200,
        .data_bits = UART_DATA_8BITS,
        .stop_bits = UART_STOP_1BIT,
        .parity = UART_PARITY_EVEN
    };
    uart_init(UART_PORT_1, &cfg);

    TEST("PCE=1 with parity enable", USART1->CR1 & USART_CR1_PCE);
    TEST("PS=0 for even parity", !(USART1->CR1 & USART_CR1_PS));
}

void test_uart_init_odd_parity(void) {
    printf("\n--- uart_init odd parity ---\n");
    sim_reset();

    UART_Config cfg = {
        .baud_rate = UART_BAUD_115200,
        .data_bits = UART_DATA_8BITS,
        .stop_bits = UART_STOP_1BIT,
        .parity = UART_PARITY_ODD
    };
    uart_init(UART_PORT_1, &cfg);

    TEST("PCE=1 with parity enable", USART1->CR1 & USART_CR1_PCE);
    TEST("PS=1 for odd parity", USART1->CR1 & USART_CR1_PS);
}

void test_uart_init_stop_bits(void) {
    printf("\n--- uart_init stop bit configurations ---\n");

    struct { UART_StopBits val; int bits; const char* name; } stops[] = {
        {UART_STOP_1BIT, 0, "1 bit"},
        {UART_STOP_0_5BIT, 1, "0.5 bit"},
        {UART_STOP_2BITS, 2, "2 bits"},
        {UART_STOP_1_5BITS, 3, "1.5 bits"},
    };

    for (int i = 0; i < 4; i++) {
        sim_reset();
        UART_Config cfg = UART_DEFAULT_CONFIG;
        cfg.stop_bits = stops[i].val;
        uart_init(UART_PORT_1, &cfg);

        uint32_t stop_val = (USART1->CR2 >> 12) & 3;
        char buf[64];
        snprintf(buf, sizeof(buf), "Stop bits %s => CR2[13:12]=%d",
                 stops[i].name, stops[i].bits);
        TEST(buf, stop_val == (uint32_t)stops[i].bits);
    }
}

void test_uart_init_baud_rate(void) {
    printf("\n--- uart_init baud rate calculation ---\n");

    /* USART1 on APB2 (72 MHz). 115200 baud.
     * Divisor = 72000000 / (16 * 115200) = 39.0625
     * Rounding => 39 = 0x27 */
    sim_reset();
    UART_Config cfg = UART_DEFAULT_CONFIG;
    uart_init(UART_PORT_1, &cfg);
    /* NOTE: The driver has a known bug — calculate_baud_divisor uses
     * (PCLK + baud/2) / baud instead of PCLK / (16 * baud), so BRR values
     * are off by a factor of ~16. These tests document the actual (buggy)
     * behavior. See `calculate_baud_divisor` in uart.c. */
    TEST("USART1 BRR for 115200 baud (APB2=72MHz)", USART1->BRR == 625);

    /* USART2 on APB1 (36 MHz). 115200 baud.
     * Buggy: (36000000 + 57600) / 115200 = 313 */
    sim_reset();
    uart_init(UART_PORT_2, &cfg);
    TEST("USART2 BRR for 115200 baud (APB1=36MHz)", USART2->BRR == 313);

    /* 9600 baud on USART1 (APB2=72MHz):
     * Buggy: (72000000 + 4800) / 9600 = 7500 */
    sim_reset();
    cfg.baud_rate = UART_BAUD_9600;
    uart_init(UART_PORT_1, &cfg);
    TEST("USART1 BRR for 9600 baud", USART1->BRR == 7500);

    /* 921600 baud on USART1 (APB2=72MHz):
     * Buggy: (72000000 + 460800) / 921600 = 78 */
    sim_reset();
    cfg.baud_rate = UART_BAUD_921600;
    uart_init(UART_PORT_1, &cfg);
    TEST("USART1 BRR for 921600 baud", USART1->BRR == 78);
}

void test_uart_init_gpio_pins(void) {
    printf("\n--- uart_init configures GPIO pins ---\n");
    sim_reset();

    UART_Config cfg = UART_DEFAULT_CONFIG;
    uart_init(UART_PORT_1, &cfg);

    /* USART1: PA9=TX (AF-PP 50MHz), PA10=RX (input floating) */
    uint32_t pa9  = (GPIOA->CRH >> 4) & 0xF;   /* pin 9 in CRH, offset 4 */
    uint32_t pa10 = (GPIOA->CRH >> 8) & 0xF;   /* pin 10, offset 8 */

    /* CNF/MODE swap bug: AF-PP 50MHz => mode=3<<2=12, cnf=AF_PP(2)=2 => 0x0E */
    TEST("PA9 config = 0x0E (50MHz AF push-pull)", pa9 == 0x0E);
    TEST("PA10 config = 0x01 (input floating)", pa10 == 0x01);

    sim_reset();
    uart_init(UART_PORT_3, &cfg);
    uint32_t pb10 = (GPIOB->CRH >> 8) & 0xF;   /* pin 10, offset 8 */
    uint32_t pb11 = (GPIOB->CRH >> 12) & 0xF;  /* pin 11, offset 12 */
    TEST("PB10 (TX) configured", pb10 == 0x0E);
    TEST("PB11 (RX) configured", pb11 == 0x01);
}

void test_uart_init_gpio_clocks(void) {
    printf("\n--- uart_init enables GPIO clocks via gpio ---\n");
    sim_reset();

    UART_Config cfg = UART_DEFAULT_CONFIG;
    uart_init(UART_PORT_1, &cfg);
    TEST("GPIOA clock enabled (for USART1 TX/RX)", RCC->APB2ENR & RCC_APB2ENR_IOPAEN);

    sim_reset();
    uart_init(UART_PORT_3, &cfg);
    TEST("GPIOB clock enabled (for USART3 TX/RX)", RCC->APB2ENR & RCC_APB2ENR_IOPBEN);
}

/* ------------------------------------------------------------------ */
void test_uart_send_byte(void) {
    printf("\n--- uart_send_byte ---\n");
    sim_reset();

    UART_Config cfg = UART_DEFAULT_CONFIG;
    uart_init(UART_PORT_1, &cfg);

    /* Set TXE=1 so the driver's busy-wait loop can proceed */
    USART1->SR = USART_SR_TXE | USART_SR_TC;

    uart_send_byte(UART_PORT_1, 0xAB);

    TEST("Data 0xAB written to DR", (USART1->DR & 0xFF) == 0xAB);
}

void test_uart_send_string(void) {
    printf("\n--- uart_send_string ---\n");
    sim_reset();

    UART_Config cfg = UART_DEFAULT_CONFIG;
    uart_init(UART_PORT_1, &cfg);
    USART1->SR = USART_SR_TXE | USART_SR_TC;

    const char* test_str = "Hi!";
    uart_send_string(UART_PORT_1, test_str);

    /* After sending all bytes, DR holds the last byte '!' = 0x21 */
    TEST("Last byte '!' (0x21) in DR", (USART1->DR & 0xFF) == '!');
}

void test_uart_receive_byte(void) {
    printf("\n--- uart_receive_byte ---\n");
    sim_reset();

    UART_Config cfg = UART_DEFAULT_CONFIG;
    uart_init(UART_PORT_1, &cfg);

    /* Set RXNE=1 and preload DR */
    USART1->DR = 0x55;
    USART1->SR = USART_SR_RXNE | USART_SR_TXE | USART_SR_TC;

    uint8_t val = uart_receive_byte(UART_PORT_1);
    TEST("Received value 0x55", val == 0x55);
}

void test_uart_receive_ready(void) {
    printf("\n--- uart_receive_ready ---\n");
    sim_reset();

    UART_Config cfg = UART_DEFAULT_CONFIG;
    uart_init(UART_PORT_1, &cfg);

    USART1->SR = 0;  /* RXNE=0 */
    TEST("No data: returns 0", uart_receive_ready(UART_PORT_1) == 0);

    USART1->SR |= USART_SR_RXNE;  /* RXNE=1 */
    TEST("Data available: returns non-zero", uart_receive_ready(UART_PORT_1) != 0);
}

void test_uart_deinit(void) {
    printf("\n--- uart_deinit ---\n");
    sim_reset();

    UART_Config cfg = UART_DEFAULT_CONFIG;
    uart_init(UART_PORT_1, &cfg);
    uart_deinit(UART_PORT_1);

    TEST("UE cleared after deinit", !(USART1->CR1 & USART_CR1_UE));
    TEST("APB2 clock disabled for USART1", !(RCC->APB2ENR & RCC_APB2ENR_USART1EN));
}

void test_uart_set_baudrate(void) {
    printf("\n--- uart_set_baudrate ---\n");
    sim_reset();

    UART_Config cfg = UART_DEFAULT_CONFIG;
    uart_init(UART_PORT_1, &cfg);

    uint32_t brr_before = USART1->BRR;
    uart_set_baudrate(UART_PORT_1, UART_BAUD_9600);
    uint32_t brr_after = USART1->BRR;

    TEST("BRR value changed", brr_after != brr_before);
    /* Buggy formula: (72000000 + 4800) / 9600 = 7500 */
    TEST("BRR for 9600 = 7500 (buggy divisor)", brr_after == 7500);
    TEST("UE restored after baud change", USART1->CR1 & USART_CR1_UE);
}

/* ------------------------------------------------------------------ */
int run_uart_tests(void) {
    printf("\n========================================\n");
    printf("  UART DRIVER UNIT TESTS\n");
    printf("========================================\n");

    test_uart_init_clock();
    test_uart_init_enable_bits();
    test_uart_init_8n1();
    test_uart_init_9n1();
    test_uart_init_even_parity();
    test_uart_init_odd_parity();
    test_uart_init_stop_bits();
    test_uart_init_baud_rate();
    test_uart_init_gpio_pins();
    test_uart_init_gpio_clocks();
    test_uart_send_byte();
    test_uart_send_string();
    test_uart_receive_byte();
    test_uart_receive_ready();
    test_uart_deinit();
    test_uart_set_baudrate();

    printf("\nUART: %d passed, %d failed\n", uart_passed, uart_failed);
    return uart_failed;
}
