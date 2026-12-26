#include "ttest.h"
#include "driver_gpio.h"

static void test_pass(void)
{
    TEST_ASSERT_EQ(4, 2 + 2);
}

static void test_fail(void)
{
    TEST_ASSERT_EQ(5, 2 + 2);
}

static void test_gpio_init_output(void)
{
    gpio_config_t config = {.pin = {GPIOB, GPIO_PIN_5}, .mode = GPIO_MODE_OUTPUT_2MHZ};

    gpio_init(&config);

    /* CRL, 4 bits per pin: CNF = 00 (push-pull), MODE = 10 */
    TEST_ASSERT_EQ(GPIO_MODE_OUTPUT_2MHZ, (GPIOB->CRL >> (5 * 4)) & 0xFU);
}

int main(void)
{
    ttest_begin();

    RUN_TEST(test_pass);
    RUN_TEST(test_fail);
    RUN_TEST(test_gpio_init_output);

    ttest_end();
}
