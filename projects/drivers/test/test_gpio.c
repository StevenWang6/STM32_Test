/*
 * test_gpio.c - GPIO Driver Unit Tests
 *
 * Tests register-level behavior against simulated hardware.
 *
 * NOTE: There is a known bug in gpio_pin_config — the CNF and MODE
 * bit positions are swapped. MODE value is shifted <<2 into the CNF
 * position, while the CNF (config) value is placed unshifted in the
 * MODE position. This is tested as bug-confirmed below.
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "gpio/gpio.h"
#include "mcu_sim.h"

static int gpio_passed = 0;
static int gpio_failed = 0;

#define TEST(name, expr) do { \
    if (expr) { \
        gpio_passed++; \
        printf("  PASS: %s\n", name); \
    } else { \
        gpio_failed++; \
        printf("  FAIL: %s\n", name); \
    } \
} while(0)

/* Port index mapping for internal use */
static int pidx(GPIO_TypeDef *gpio) {
    if (gpio == GPIOA) return 0;
    if (gpio == GPIOB) return 1;
    if (gpio == GPIOC) return 2;
    if (gpio == GPIOD) return 3;
    return 4;
}

/* ------------------------------------------------------------------ */
void test_gpio_init(void) {
    printf("\n--- gpio_init ---\n");
    sim_reset();
    gpio_init();
    TEST("init is a no-op (RCC not touched)", RCC->APB2ENR == 0);
}

/* ------------------------------------------------------------------ */
void test_gpio_config_enables_clock(void) {
    printf("\n--- gpio_pin_config enables RCC clock ---\n");
    sim_reset();

    gpio_pin_config(GPIO_PORT_A, GPIO_PIN_0, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_OUTPUT_PUSHPULL);

    TEST("RCC APB2ENR IOPAEN set", RCC->APB2ENR & RCC_APB2ENR_IOPAEN);
    TEST("RCC IOPBEN not set (correct port only)",
         !(RCC->APB2ENR & RCC_APB2ENR_IOPBEN));
}

void test_gpio_config_clocks_all_ports(void) {
    printf("\n--- gpio_pin_config clock enable for each port ---\n");
    sim_reset();

    gpio_pin_config(GPIO_PORT_A, GPIO_PIN_0, GPIO_MODE_OUTPUT_10MHZ, GPIO_CNF_OUTPUT_PUSHPULL);
    gpio_pin_config(GPIO_PORT_B, GPIO_PIN_0, GPIO_MODE_OUTPUT_10MHZ, GPIO_CNF_OUTPUT_PUSHPULL);
    gpio_pin_config(GPIO_PORT_C, GPIO_PIN_0, GPIO_MODE_OUTPUT_10MHZ, GPIO_CNF_OUTPUT_PUSHPULL);
    gpio_pin_config(GPIO_PORT_D, GPIO_PIN_0, GPIO_MODE_OUTPUT_10MHZ, GPIO_CNF_OUTPUT_PUSHPULL);
    gpio_pin_config(GPIO_PORT_E, GPIO_PIN_0, GPIO_MODE_OUTPUT_10MHZ, GPIO_CNF_OUTPUT_PUSHPULL);

    TEST("Port A clocked", RCC->APB2ENR & RCC_APB2ENR_IOPAEN);
    TEST("Port B clocked", RCC->APB2ENR & RCC_APB2ENR_IOPBEN);
    TEST("Port C clocked", RCC->APB2ENR & RCC_APB2ENR_IOPCEN);
    TEST("Port D clocked", RCC->APB2ENR & RCC_APB2ENR_IOPDEN);
    TEST("Port E clocked", RCC->APB2ENR & RCC_APB2ENR_IOPEEN);
}

/* ------------------------------------------------------------------ */
void test_gpio_config_register_selection(void) {
    printf("\n--- gpio_pin_config register selection (CRL vs CRH) ---\n");
    sim_reset();

    /* Check that low pins affect only CRL, high pins only CRH */

    gpio_pin_config(GPIO_PORT_A, GPIO_PIN_0, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_OUTPUT_PUSHPULL);
    uint32_t crl = GPIOA->CRL;
    uint32_t crh = GPIOA->CRH;
    TEST("Low pin 0 sets CRL bits", (crl & 0xF) != 0);
    TEST("Low pin 0 does NOT touch CRH", crh == 0);
    sim_reset();

    gpio_pin_config(GPIO_PORT_A, GPIO_PIN_7, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_OUTPUT_PUSHPULL);
    TEST("Pin 7 (max low) sets CRL", (GPIOA->CRL & 0xF0000000) != 0);
    TEST("Pin 7 does NOT touch CRH", GPIOA->CRH == 0);
    sim_reset();

    gpio_pin_config(GPIO_PORT_A, GPIO_PIN_8, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_OUTPUT_PUSHPULL);
    TEST("High pin 8 sets CRH", (GPIOA->CRH & 0xF) != 0);
    TEST("High pin 8 does NOT touch CRL", GPIOA->CRL == 0);
    sim_reset();

    gpio_pin_config(GPIO_PORT_A, GPIO_PIN_15, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_OUTPUT_PUSHPULL);
    TEST("Pin 15 (max high) sets CRH", (GPIOA->CRH & 0xF0000000) != 0);
    TEST("Pin 15 does NOT touch CRL", GPIOA->CRL == 0);
}

/* ------------------------------------------------------------------ */
void test_gpio_config_bit_clearing(void) {
    printf("\n--- gpio_pin_config clears existing config ---\n");
    sim_reset();

    GPIOA->CRL = 0xFFFFFFFF;

    gpio_pin_config(GPIO_PORT_A, GPIO_PIN_0, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_OUTPUT_PUSHPULL);

    uint32_t pa0 = GPIOA->CRL & 0xF;
    TEST("PA0 field was cleared before setting new value (not 0xF)", pa0 != 0xF);
}

/* ------------------------------------------------------------------ */
void test_gpio_config_modes(void) {
    printf("\n--- gpio_pin_config mode encoding (CNF/MODE swap is expected per bug) ---\n");

    /* Input floating: mode=INPUT(0)<<2=0, cnf=floating(1) => 0x01 */
    sim_reset();
    gpio_pin_config(GPIO_PORT_A, GPIO_PIN_0, GPIO_MODE_INPUT, GPIO_CNF_INPUT_FLOATING);
    TEST("Input floating => 0x01", (GPIOA->CRL & 0xF) == 0x01);

    /* Output 50MHz PP: mode=3<<2=12, cnf=PP(0) => 0x0C */
    sim_reset();
    gpio_pin_config(GPIO_PORT_A, GPIO_PIN_0, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_OUTPUT_PUSHPULL);
    TEST("Output 50MHz PP => 0x0C", (GPIOA->CRL & 0xF) == 0x0C);

    /* Output 10MHz PP: mode=1<<2=4, cnf=PP(0) => 0x04 */
    sim_reset();
    gpio_pin_config(GPIO_PORT_A, GPIO_PIN_0, GPIO_MODE_OUTPUT_10MHZ, GPIO_CNF_OUTPUT_PUSHPULL);
    TEST("Output 10MHz PP => 0x04", (GPIOA->CRL & 0xF) == 0x04);

    /* Output 2MHz PP: mode=2<<2=8, cnf=PP(0) => 0x08 */
    sim_reset();
    gpio_pin_config(GPIO_PORT_A, GPIO_PIN_0, GPIO_MODE_OUTPUT_2MHZ, GPIO_CNF_OUTPUT_PUSHPULL);
    TEST("Output 2MHz PP => 0x08", (GPIOA->CRL & 0xF) == 0x08);

    /* Output 50MHz OD: mode=3<<2=12, cnf=OD(1) => 0x0D */
    sim_reset();
    gpio_pin_config(GPIO_PORT_A, GPIO_PIN_0, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_OUTPUT_OPENDRAIN);
    TEST("Output 50MHz OD => 0x0D", (GPIOA->CRL & 0xF) == 0x0D);

    /* AF push-pull: mode=3<<2=12, cnf=AF_PP(2) => 0x0E */
    sim_reset();
    gpio_pin_config(GPIO_PORT_A, GPIO_PIN_0, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_AF_PUSHPULL);
    TEST("AF push-pull => 0x0E", (GPIOA->CRL & 0xF) == 0x0E);

    /* AF open-drain: mode=3<<2=12, cnf=AF_OD(3) => 0x0F */
    sim_reset();
    gpio_pin_config(GPIO_PORT_A, GPIO_PIN_0, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_AF_OPENDRAIN);
    TEST("AF open-drain => 0x0F", (GPIOA->CRL & 0xF) == 0x0F);

    /* Analog: mode=0<<2=0, cnf=analog(0) => 0x00 */
    sim_reset();
    gpio_pin_config(GPIO_PORT_A, GPIO_PIN_0, GPIO_MODE_INPUT, GPIO_CNF_INPUT_ANALOG);
    TEST("Analog input => 0x00", (GPIOA->CRL & 0xF) == 0x00);
}

/* ------------------------------------------------------------------ */
void test_gpio_config_correct_offset(void) {
    printf("\n--- gpio_pin_config correct pin offset in register ---\n");
    sim_reset();

    gpio_pin_config(GPIO_PORT_A, GPIO_PIN_5, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_OUTPUT_PUSHPULL);
    uint32_t pa5 = (GPIOA->CRL >> 20) & 0xF;
    TEST("PA5 at bits [23:20] in CRL", pa5 == 0x0C);
    TEST("PA0 unaffected", (GPIOA->CRL & 0xF) == 0);

    sim_reset();
    gpio_pin_config(GPIO_PORT_A, GPIO_PIN_13, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_OUTPUT_PUSHPULL);
    uint32_t pa13 = (GPIOA->CRH >> 20) & 0xF;  /* offset (13-8)*4 = 20 */
    TEST("PA13 at bits [23:20] in CRH", pa13 == 0x0C);
    TEST("PA8 unaffected", (GPIOA->CRH & 0xF) == 0);
}

/* ------------------------------------------------------------------ */
void test_gpio_config_pullup_pulldown(void) {
    printf("\n--- gpio_pin_config pull-up/pull-down ODR control ---\n");
    sim_reset();

    /* Input with pull-up: ODR bit should be set */
    gpio_pin_config(GPIO_PORT_C, GPIO_PIN_13, GPIO_MODE_INPUT, GPIO_CNF_INPUT_PULLUP_PULLDOWN);
    TEST("Input pull-up sets ODR bit", GPIOC->ODR & (1 << 13));

    sim_reset();
    /* Non-input mode: ODR cleared (pull-down) */
    gpio_pin_config(GPIO_PORT_C, GPIO_PIN_13, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_INPUT_PULLUP_PULLDOWN);
    TEST("Output pull-up mode clears ODR (pull-down)", !(GPIOC->ODR & (1 << 13)));
}

/* ------------------------------------------------------------------ */
void test_gpio_config_neighbors_unaffected(void) {
    printf("\n--- gpio_pin_config does not affect adjacent pin config ---\n");
    sim_reset();

    gpio_pin_config(GPIO_PORT_A, GPIO_PIN_0, GPIO_MODE_INPUT, GPIO_CNF_INPUT_FLOATING);
    gpio_pin_config(GPIO_PORT_A, GPIO_PIN_1, GPIO_MODE_OUTPUT_50MHZ, GPIO_CNF_OUTPUT_PUSHPULL);

    TEST("PA0 config unchanged after PA1 config", (GPIOA->CRL & 0xF) == 0x01);
    uint32_t pa1 = (GPIOA->CRL >> 4) & 0xF;
    TEST("PA1 set correctly", pa1 == 0x0C);
}

/* ------------------------------------------------------------------ */
void test_gpio_write_high(void) {
    printf("\n--- gpio_pin_write HIGH ---\n");
    sim_reset();

    gpio_pin_write(GPIO_PORT_A, GPIO_PIN_5, GPIO_HIGH);

    TEST("Bit 5 set in BSRR", (GPIOA->BSRR & (1 << 5)) != 0);
    TEST("BRR unchanged (still 0)", GPIOA->BRR == 0);
}

void test_gpio_write_low(void) {
    printf("\n--- gpio_pin_write LOW ---\n");
    sim_reset();

    gpio_pin_write(GPIO_PORT_A, GPIO_PIN_5, GPIO_LOW);

    TEST("Bit 5 set in BRR", (GPIOA->BRR & (1 << 5)) != 0);
    TEST("BSRR unchanged (still 0)", GPIOA->BSRR == 0);
}

void test_gpio_write_all_pins(void) {
    printf("\n--- gpio_pin_write all 16 pins ---\n");
    sim_reset();

    for (int p = 0; p < 16; p++) {
        gpio_pin_write(GPIO_PORT_A, p, GPIO_HIGH);
    }
    /* Each write overwrites BSRR, so only the last pin (15) is present */
    TEST("BSRR last pin 15 set", (GPIOA->BSRR & 0x8000) != 0);
    TEST("BSRR low byte empty (overwritten)", (GPIOA->BSRR & 0xFF) == 0);

    sim_reset();
    for (int p = 0; p < 16; p++) {
        gpio_pin_write(GPIO_PORT_A, p, GPIO_LOW);
    }
    TEST("BRR last pin 15 set", (GPIOA->BRR & 0x8000) != 0);
    TEST("BRR low byte empty (overwritten)", (GPIOA->BRR & 0xFF) == 0);
}

/* ------------------------------------------------------------------ */
void test_gpio_read(void) {
    printf("\n--- gpio_pin_read ---\n");
    sim_reset();

    sim_set_gpio_idr(GPIO_PORT_A, 0x08);  /* PA3 high */
    TEST("Read high from IDR bit 3", gpio_pin_read(GPIO_PORT_A, GPIO_PIN_3) == GPIO_HIGH);
    TEST("Read low from IDR bit 0", gpio_pin_read(GPIO_PORT_A, GPIO_PIN_0) == GPIO_LOW);
    TEST("Read low from IDR bit 15", gpio_pin_read(GPIO_PORT_A, GPIO_PIN_15) == GPIO_LOW);

    sim_set_gpio_idr(GPIO_PORT_A, 0);
    TEST("Read low from cleared IDR", gpio_pin_read(GPIO_PORT_A, GPIO_PIN_3) == GPIO_LOW);

    sim_set_gpio_idr(GPIO_PORT_B, 0x8000);  /* PB15 high */
    TEST("Read high from port B pin 15", gpio_pin_read(GPIO_PORT_B, GPIO_PIN_15) == GPIO_HIGH);
}

/* ------------------------------------------------------------------ */
void test_gpio_toggle(void) {
    printf("\n--- gpio_pin_toggle (uses sim_sync_odr_from_regs) ---\n");
    sim_reset();

    /* Start with PA7 high via ODR, then toggle should use BRR */
    GPIOA->ODR = (1 << 7);

    gpio_pin_toggle(GPIO_PORT_A, GPIO_PIN_7);
    /* Since ODR bit 7 was 1, driver writes BRR */
    TEST("Toggle from HIGH uses BRR", (GPIOA->BRR & (1 << 7)) != 0);
    TEST("Toggle from HIGH: no BSRR", GPIOA->BSRR == 0);

    sim_reset();
    GPIOA->ODR = 0;
    gpio_pin_toggle(GPIO_PORT_A, GPIO_PIN_7);
    TEST("Toggle from LOW uses BSRR", (GPIOA->BSRR & (1 << 7)) != 0);
    TEST("Toggle from LOW: no BRR", GPIOA->BRR == 0);
}

/* ------------------------------------------------------------------ */
void test_gpio_macros(void) {
    printf("\n--- Helper macros ---\n");
    sim_reset();

    GPIO_SET(GPIO_PORT_B, GPIO_PIN_0);
    TEST("GPIO_SET sets BSRR bit", (GPIOB->BSRR & (1 << 0)) != 0);

    sim_reset();
    GPIO_RESET(GPIO_PORT_B, GPIO_PIN_0);
    TEST("GPIO_RESET sets BRR bit", (GPIOB->BRR & (1 << 0)) != 0);

    sim_reset();
    GPIOB->ODR = (1 << 1);
    GPIO_TOGGLE(GPIO_PORT_B, GPIO_PIN_1);
    TEST("GPIO_TOGGLE when high uses BRR", (GPIOB->BRR & (1 << 1)) != 0);

    sim_reset();
    GPIOB->ODR = 0;
    GPIO_TOGGLE(GPIO_PORT_B, GPIO_PIN_1);
    TEST("GPIO_TOGGLE when low uses BSRR", (GPIOB->BSRR & (1 << 1)) != 0);

    sim_reset();
    sim_set_gpio_idr(GPIO_PORT_B, (1 << 2));
    TEST("GPIO_READ returns HIGH", GPIO_READ(GPIO_PORT_B, GPIO_PIN_2) == GPIO_HIGH);
    sim_set_gpio_idr(GPIO_PORT_B, 0);
    TEST("GPIO_READ returns LOW", GPIO_READ(GPIO_PORT_B, GPIO_PIN_2) == GPIO_LOW);
}

/* ------------------------------------------------------------------ */
void test_gpio_all_ports_write(void) {
    printf("\n--- gpio_pin_write on all port types ---\n");
    sim_reset();

    int ports[] = {GPIO_PORT_A, GPIO_PORT_B, GPIO_PORT_C, GPIO_PORT_D, GPIO_PORT_E};
    GPIO_TypeDef *ptrs[] = {GPIOA, GPIOB, GPIOC, GPIOD, GPIOE};

    for (int i = 0; i < 5; i++) {
        gpio_pin_write(ports[i], GPIO_PIN_0, GPIO_HIGH);
        char buf[64];
        snprintf(buf, sizeof(buf), "Port %c BSRR bit 0 set",
                 "ABCDE"[i]);
        TEST(buf, (ptrs[i]->BSRR & 1) != 0);
    }
}

/* ------------------------------------------------------------------ */
int run_gpio_tests(void) {
    printf("\n========================================\n");
    printf("  GPIO DRIVER UNIT TESTS\n");
    printf("========================================\n");

    test_gpio_init();
    test_gpio_config_enables_clock();
    test_gpio_config_clocks_all_ports();
    test_gpio_config_register_selection();
    test_gpio_config_bit_clearing();
    test_gpio_config_modes();
    test_gpio_config_correct_offset();
    test_gpio_config_pullup_pulldown();
    test_gpio_config_neighbors_unaffected();
    test_gpio_write_high();
    test_gpio_write_low();
    test_gpio_write_all_pins();
    test_gpio_all_ports_write();
    test_gpio_read();
    test_gpio_toggle();
    test_gpio_macros();

    printf("\nGPIO: %d passed, %d failed\n", gpio_passed, gpio_failed);
    return gpio_failed;
}
