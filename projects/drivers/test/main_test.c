/*
 * main_test.c - Driver Unit Tests Runner
 *
 * Compile: make -f Makefile.test
 * Run:     ./run_tests
 */

#include <stdio.h>

extern int run_gpio_tests(void);
extern int run_uart_tests(void);
extern int run_spi_tests(void);

int main(void) {
    int total_failed = 0;

    /* sim_reset() is called by each test suite's first test */

    total_failed += run_gpio_tests();
    total_failed += run_uart_tests();
    total_failed += run_spi_tests();

    printf("\n========================================\n");
    printf("  SUMMARY\n");
    printf("========================================\n");
    if (total_failed == 0) {
        printf("  ALL TESTS PASSED\n");
    } else {
        printf("  %d TEST(S) FAILED\n", total_failed);
    }
    printf("========================================\n");

    return total_failed > 0 ? 1 : 0;
}
