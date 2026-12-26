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
    gpio_config_t config = {.pin = {GPIOB, GPIO_PIN_5}, .mode = GPIO_MODE_OUTPUT};

    gpio_init(&config);

    TEST_ASSERT_EQ(GPIO_MODE_OUTPUT, (GPIOB->MODER >> (5 * 2)) & 0x3U);
}

int main(void)
{
    ttest_begin();

    RUN_TEST(test_pass);
    RUN_TEST(test_fail);
    RUN_TEST(test_gpio_init_output);

    ttest_end();
}
