#include "ttest.h"
#include "driver_gpio.h"

/* every test starts with the clocks of all ports off (reset value) */
static void setup(void)
{
    RCC->APB2ENR = 0;
}

static void test_clock_enable_gpiob(void)
{
    setup();

    gpio_clock_enable(GPIOB);

    TEST_ASSERT_EQ(RCC_APB2ENR_IOPBEN, RCC->APB2ENR);
}

static void test_clock_enable_gpiod(void)
{
    setup();

    gpio_clock_enable(GPIOD);

    TEST_ASSERT_EQ(RCC_APB2ENR_IOPDEN, RCC->APB2ENR);
}

static void test_clock_enable_two_ports(void)
{
    setup();

    gpio_clock_enable(GPIOB);
    gpio_clock_enable(GPIOC);

    TEST_ASSERT_EQ(RCC_APB2ENR_IOPBEN | RCC_APB2ENR_IOPCEN, RCC->APB2ENR);
}

static void test_clock_disable(void)
{
    setup();
    gpio_clock_enable(GPIOB);
    gpio_clock_enable(GPIOC);

    gpio_clock_disable(GPIOB);

    TEST_ASSERT_EQ(RCC_APB2ENR_IOPCEN, RCC->APB2ENR);      /* only C is left */
}

void test_gpio_suite(void)
{
    RUN_TEST(test_clock_enable_gpiob);
    RUN_TEST(test_clock_enable_gpiod);
    RUN_TEST(test_clock_enable_two_ports);
    RUN_TEST(test_clock_disable);
}
