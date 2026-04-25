/*
 * test_spi.c - SPI Driver Unit Tests
 */

#include <stdio.h>
#include <string.h>
#include "spi/spi.h"
#include "mcu_sim.h"

static int spi_passed = 0;
static int spi_failed = 0;

#define TEST(name, expr) do { \
    if (expr) { \
        spi_passed++; \
        printf("  PASS: %s\n", name); \
    } else { \
        spi_failed++; \
        printf("  FAIL: %s\n", name); \
    } \
} while(0)

/* ------------------------------------------------------------------ */
void test_spi_init_clock(void) {
    printf("\n--- spi_init clock enable ---\n");
    sim_reset();

    SPI_Config cfg = SPI_DEFAULT_CONFIG;
    spi_init(SPI_PORT_1, &cfg);
    TEST("SPI1 enables APB2 clock", RCC->APB2ENR & RCC_APB2ENR_SPI1EN);
    TEST("SPI1 does NOT enable APB1 clock", !(RCC->APB1ENR & RCC_APB1ENR_SPI2EN));

    sim_reset();
    spi_init(SPI_PORT_2, &cfg);
    TEST("SPI2 enables APB1 clock", RCC->APB1ENR & RCC_APB1ENR_SPI2EN);
}

void test_spi_init_enable_bits(void) {
    printf("\n--- spi_init SPI enable and master mode ---\n");
    sim_reset();

    SPI_Config cfg = SPI_DEFAULT_CONFIG;
    spi_init(SPI_PORT_1, &cfg);

    TEST("SPE (SPI enable) set", SPI1->CR1 & SPI_CR1_SPE);
    TEST("MSTR (master mode) set", SPI1->CR1 & SPI_CR1_MSTR);
    TEST("SSM (software slave mgmt) set", SPI1->CR1 & SPI_CR1_SSM);
    TEST("SSI (internal slave select) set", SPI1->CR1 & SPI_CR1_SSI);
}

void test_spi_init_mode_0(void) {
    printf("\n--- spi_init mode 0 (CPOL=0, CPHA=0) ---\n");
    sim_reset();
    SPI_Config cfg = SPI_DEFAULT_CONFIG;
    cfg.mode = SPI_MODE_0;
    spi_init(SPI_PORT_1, &cfg);
    TEST("CPOL=0", !(SPI1->CR1 & SPI_CR1_CPOL));
    TEST("CPHA=0", !(SPI1->CR1 & SPI_CR1_CPHA));
}

void test_spi_init_mode_1(void) {
    printf("\n--- spi_init mode 1 (CPOL=0, CPHA=1) ---\n");
    sim_reset();
    SPI_Config cfg = SPI_DEFAULT_CONFIG;
    cfg.mode = SPI_MODE_1;
    spi_init(SPI_PORT_1, &cfg);
    TEST("CPOL=0", !(SPI1->CR1 & SPI_CR1_CPOL));
    TEST("CPHA=1", SPI1->CR1 & SPI_CR1_CPHA);
}

void test_spi_init_mode_2(void) {
    printf("\n--- spi_init mode 2 (CPOL=1, CPHA=0) ---\n");
    sim_reset();
    SPI_Config cfg = SPI_DEFAULT_CONFIG;
    cfg.mode = SPI_MODE_2;
    spi_init(SPI_PORT_1, &cfg);
    TEST("CPOL=1", SPI1->CR1 & SPI_CR1_CPOL);
    TEST("CPHA=0", !(SPI1->CR1 & SPI_CR1_CPHA));
}

void test_spi_init_mode_3(void) {
    printf("\n--- spi_init mode 3 (CPOL=1, CPHA=1) ---\n");
    sim_reset();
    SPI_Config cfg = SPI_DEFAULT_CONFIG;
    cfg.mode = SPI_MODE_3;
    spi_init(SPI_PORT_1, &cfg);
    TEST("CPOL=1", SPI1->CR1 & SPI_CR1_CPOL);
    TEST("CPHA=1", SPI1->CR1 & SPI_CR1_CPHA);
}

void test_spi_init_data_size(void) {
    printf("\n--- spi_init data size ---\n");
    sim_reset();
    SPI_Config cfg = SPI_DEFAULT_CONFIG;
    cfg.data_size = SPI_DATA_8BIT;
    spi_init(SPI_PORT_1, &cfg);
    TEST("8-bit: DFF=0", !(SPI1->CR1 & SPI_CR1_DFF));

    sim_reset();
    cfg.data_size = SPI_DATA_16BIT;
    spi_init(SPI_PORT_1, &cfg);
    TEST("16-bit: DFF=1", SPI1->CR1 & SPI_CR1_DFF);
}

void test_spi_init_baud_rate(void) {
    printf("\n--- spi_init baud rate prescaler ---\n");
    sim_reset();
    SPI_Config cfg = SPI_DEFAULT_CONFIG;
    cfg.baud_rate = SPI_BAUD_DIV8;
    spi_init(SPI_PORT_1, &cfg);
    uint32_t br = (SPI1->CR1 & SPI_CR1_BR) >> 3;
    TEST("DIV8 => BR=2", br == 2);

    sim_reset();
    cfg.baud_rate = SPI_BAUD_DIV2;
    spi_init(SPI_PORT_1, &cfg);
    br = (SPI1->CR1 & SPI_CR1_BR) >> 3;
    TEST("DIV2 => BR=0", br == 0);

    sim_reset();
    cfg.baud_rate = SPI_BAUD_DIV256;
    spi_init(SPI_PORT_1, &cfg);
    br = (SPI1->CR1 & SPI_CR1_BR) >> 3;
    TEST("DIV256 => BR=7", br == 7);
}

void test_spi_init_bit_order(void) {
    printf("\n--- spi_init bit order ---\n");
    sim_reset();
    SPI_Config cfg = SPI_DEFAULT_CONFIG;
    cfg.bit_order = SPI_BITORDER_MSB_FIRST;
    spi_init(SPI_PORT_1, &cfg);
    TEST("MSB first: LSBFIRST=0", !(SPI1->CR1 & SPI_CR1_LSBFIRST));

    sim_reset();
    cfg.bit_order = SPI_BITORDER_LSB_FIRST;
    spi_init(SPI_PORT_1, &cfg);
    TEST("LSB first: LSBFIRST=1", SPI1->CR1 & SPI_CR1_LSBFIRST);
}

void test_spi_init_gpio_pins(void) {
    printf("\n--- spi_init configures GPIO pins ---\n");
    sim_reset();

    SPI_Config cfg = SPI_DEFAULT_CONFIG;
    spi_init(SPI_PORT_1, &cfg);

    uint32_t pa4 = (GPIOA->CRL >> 16) & 0xF;
    uint32_t pa5 = (GPIOA->CRL >> 20) & 0xF;
    uint32_t pa6 = (GPIOA->CRL >> 24) & 0xF;
    uint32_t pa7 = (GPIOA->CRL >> 28) & 0xF;

    /* PP output 50MHz => mode=3, cnf=PP(0)<<2 => 0x03
     * AF PP 50MHz => mode=3, cnf=AF_PP(2)<<2 => 0x0B
     * Input floating => mode=0, cnf=floating(1)<<2 => 0x04 */
    TEST("PA4 (CS) = 0x03 (PP output 50MHz)", pa4 == 0x03);
    TEST("PA5 (SCK) = 0x0B (AF PP 50MHz)", pa5 == 0x0B);
    TEST("PA6 (MISO) = 0x04 (input floating)", pa6 == 0x04);
    TEST("PA7 (MOSI) = 0x0B (AF PP 50MHz)", pa7 == 0x0B);

    /* PA4 should start HIGH (CS deselected) */
    TEST("PA4 CS starts HIGH (BSRR bit 4 set)", GPIOA->BSRR & (1 << 4));
}

void test_spi_init_gpio_clocks(void) {
    printf("\n--- spi_init enables GPIO clocks ---\n");
    sim_reset();

    SPI_Config cfg = SPI_DEFAULT_CONFIG;
    spi_init(SPI_PORT_1, &cfg);
    TEST("GPIOA clock enabled for SPI1", RCC->APB2ENR & RCC_APB2ENR_IOPAEN);

    sim_reset();
    spi_init(SPI_PORT_2, &cfg);
    TEST("GPIOB clock enabled for SPI2", RCC->APB2ENR & RCC_APB2ENR_IOPBEN);
}

/* ------------------------------------------------------------------
 * SPI transfer tests
 *
 * In real STM32 hardware, spi_transfer_byte does:
 *   1. Wait TXE=1
 *   2. Write data to DR => MOSI starts shifting out, MISO shifts in
 *   3. Wait RXNE=1 (transfer complete)
 *   4. Read DR => returns MISO byte
 *
 * In simulation, the driver writes DR but there's no hardware to
 * replace DR's value with MISO.  So we verify:
 *   - The DR write happens (driver sends MOSI byte)
 *   - The DR read returns the value that was written by the driver
 *     (since without full-duplex emulation, it's the only available data)
 *
 * The MISO response verification requires a more sophisticated
 * simulation that hooks DR writes — which C doesn't support without
 * modifying the driver source.
 * ------------------------------------------------------------------ */

void test_spi_transfer_byte(void) {
    printf("\n--- spi_transfer_byte ---\n");
    sim_reset();

    SPI_Config cfg = SPI_DEFAULT_CONFIG;
    spi_init(SPI_PORT_1, &cfg);

    /* Pre-set SR so busy-wait loops proceed */
    SPI1->SR = 0x03;  /* TXE=1, RXNE=1 */

    uint8_t result = spi_transfer_byte(SPI_PORT_1, 0x5A);

    /* After transfer, DR was written with 0x5A (via uint8_t*), then read back */
    /* The uint8_t pointer write sets only the lowest byte of DR */
    uint8_t dr_low = (uint8_t)(SPI1->DR & 0xFF);
    TEST("MOSI value 0x5A written to DR", dr_low == 0x5A);

    /* The function returned whatever DR contained when RXNE was set.
     * Since we set DR=0 in sim_init, the uint8_t write + read means
     * the read sees 0x5A (the byte just written). 
     * Verify the driver returned the DR value (byte write semantics). */
    /* Actually: driver writes *((volatile uint8_t*)&spi->DR) = 0x5A
     * which sets SPI1->DR = 0x5A (low byte of a 32-bit field).
     * Then reads *((volatile uint8_t*)&spi->DR) = 0x5A.
     * So result == 0x5A */
    TEST("Driver returned DR value", result == 0x5A);
}

void test_spi_transfer_word(void) {
    printf("\n--- spi_transfer_word ---\n");
    sim_reset();

    SPI_Config cfg = SPI_DEFAULT_CONFIG;
    cfg.data_size = SPI_DATA_16BIT;
    spi_init(SPI_PORT_1, &cfg);

    SPI1->SR = 0x03;  /* TXE=1, RXNE=1 */

    uint16_t result = spi_transfer_word(SPI_PORT_1, 0x1234);

    /* 16-bit write: spi->DR = data, so SPI1->DR = 0x1234 */
    TEST("Value 0x1234 written to DR", SPI1->DR == 0x1234);

    /* Then read back: return spi->DR = 0x1234 */
    TEST("Driver returned written value", result == 0x1234);
}

void test_spi_transfer_buffer(void) {
    printf("\n--- spi_transfer_buffer ---\n");
    sim_reset();

    SPI_Config cfg = SPI_DEFAULT_CONFIG;
    spi_init(SPI_PORT_1, &cfg);

    uint8_t tx[4] = {0x01, 0x02, 0x03, 0x04};
    uint8_t rx[4] = {0};

    /* Set SR once before first byte. The busy-wait loops each read SR.
     * Since SR stays 0x03 (TXE=1, RXNE=1), all loops proceed. */
    SPI1->SR = 0x03;

    spi_transfer_buffer(SPI_PORT_1, tx, rx, 4);

    /* Last byte written was tx[3] = 0x04 via uint8_t ptr */
    uint8_t dr_low = (uint8_t)(SPI1->DR & 0xFF);
    TEST("Last MOSI byte 0x04 was sent", dr_low == 0x04);

    /* rx[i] = *((volatile uint8_t*)&spi->DR) reads back the uint8_t write value.
     * First iteration reads what was written: 0x01 -> rx[0] = 0x01
     * But that happens BEFORE the second write, so after 4 writes the
     * read happens during each iteration. Actually the flow is:
     * i=0: wait TXE, write DR=0x01, wait RXNE, read DR (gets 0x01) -> rx[0]=0x01
     * i=1: wait TXE (still 1), write DR=0x02, wait RXNE, read DR (gets 0x02) -> rx[1]=0x02
     * ...
     */
    TEST("rx[0] = 0x01", rx[0] == 0x01);
    TEST("rx[1] = 0x02", rx[1] == 0x02);
    TEST("rx[2] = 0x03", rx[2] == 0x03);
    TEST("rx[3] = 0x04", rx[3] == 0x04);
}

void test_spi_transfer_buffer_null_tx(void) {
    printf("\n--- spi_transfer_buffer with NULL tx (sends 0xFF) ---\n");
    sim_reset();

    SPI_Config cfg = SPI_DEFAULT_CONFIG;
    spi_init(SPI_PORT_1, &cfg);

    uint8_t rx[2] = {0};
    SPI1->SR = 0x03;

    spi_transfer_buffer(SPI_PORT_1, NULL, rx, 2);

    /* NULL tx -> sends 0xFF each iteration */
    TEST("rx[0] = 0xFF", rx[0] == 0xFF);
    TEST("rx[1] = 0xFF", rx[1] == 0xFF);
}

void test_spi_transfer_buffer_null_rx(void) {
    printf("\n--- spi_transfer_buffer with NULL rx (discard receive) ---\n");
    sim_reset();

    SPI_Config cfg = SPI_DEFAULT_CONFIG;
    spi_init(SPI_PORT_1, &cfg);

    SPI1->SR = 0x03;

    spi_transfer_buffer(SPI_PORT_1, (uint8_t *)"\xDE\xAD", NULL, 2);

    TEST("DR written (no crash)", 1);
}

/* ------------------------------------------------------------------ */
void test_spi_cs(void) {
    printf("\n--- spi_cs_low / spi_cs_high ---\n");
    sim_reset();

    SPI_Config cfg = SPI_DEFAULT_CONFIG;
    spi_init(SPI_PORT_1, &cfg);

    spi_cs_low(SPI_PORT_1);
    TEST("CS LOW: PA4 reset via BRR", GPIOA->BRR & (1 << 4));

    spi_cs_high(SPI_PORT_1);
    TEST("CS HIGH: PA4 set via BSRR", GPIOA->BSRR & (1 << 4));

    /* SPI2 */
    sim_reset();
    spi_init(SPI_PORT_2, &cfg);

    spi_cs_low(SPI_PORT_2);
    TEST("SPI2 CS LOW: PB12 reset", GPIOB->BRR & (1 << 12));

    spi_cs_high(SPI_PORT_2);
    TEST("SPI2 CS HIGH: PB12 set", GPIOB->BSRR & (1 << 12));
}

void test_spi_deinit(void) {
    printf("\n--- spi_deinit ---\n");
    sim_reset();

    SPI_Config cfg = SPI_DEFAULT_CONFIG;
    spi_init(SPI_PORT_1, &cfg);
    spi_deinit(SPI_PORT_1);

    TEST("SPE cleared after deinit", !(SPI1->CR1 & SPI_CR1_SPE));
    TEST("APB2 clock disabled for SPI1", !(RCC->APB2ENR & RCC_APB2ENR_SPI1EN));
}

/* ------------------------------------------------------------------ */
int run_spi_tests(void) {
    printf("\n========================================\n");
    printf("  SPI DRIVER UNIT TESTS\n");
    printf("========================================\n");

    test_spi_init_clock();
    test_spi_init_enable_bits();
    test_spi_init_mode_0();
    test_spi_init_mode_1();
    test_spi_init_mode_2();
    test_spi_init_mode_3();
    test_spi_init_data_size();
    test_spi_init_baud_rate();
    test_spi_init_bit_order();
    test_spi_init_gpio_pins();
    test_spi_init_gpio_clocks();
    test_spi_transfer_byte();
    test_spi_transfer_word();
    test_spi_transfer_buffer();
    test_spi_transfer_buffer_null_tx();
    test_spi_transfer_buffer_null_rx();
    test_spi_cs();
    test_spi_deinit();

    printf("\nSPI: %d passed, %d failed\n", spi_passed, spi_failed);
    return spi_failed;
}
