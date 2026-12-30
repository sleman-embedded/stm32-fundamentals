#include "ttest.h"
#include "driver_systick.h"

#define CORE_CLOCK_HZ   8000000U            /* HSI */

/* every test starts with the SysTick stopped */
static void setup(void)
{
    SysTick->CTRL = 0;
}

static void test_init_load_1ms(void)
{
    setup();

    systick_init(CORE_CLOCK_HZ);

    TEST_ASSERT_EQ(8000 - 1, SysTick->LOAD);
}

static void test_delay_waits(void)
{
    setup();
    systick_init(CORE_CLOCK_HZ);
    uint32_t start = systick_get_ms();

    systick_delay_ms(10);

    TEST_ASSERT_EQ(true, systick_get_ms() - start >= 10);
}

static void test_timeout_expires(void)
{
    setup();
    systick_init(CORE_CLOCK_HZ);
    systick_timeout_t timeout;

    systick_timeout_start(&timeout, 5);
    TEST_ASSERT_EQ(false, systick_timeout_expired(&timeout)); /* not yet */

    systick_delay_ms(5);
    TEST_ASSERT_EQ(true, systick_timeout_expired(&timeout));  /* now it is */
}

static void test_init_ctrl(void)
{
    setup();

    systick_init(CORE_CLOCK_HZ);

    TEST_ASSERT_EQ(0x7, SysTick->CTRL & 0x7U);      /* CLKSOURCE, TICKINT and ENABLE */
}

static void test_init_restarts_from_zero(void)
{
    setup();
    systick_init(CORE_CLOCK_HZ);
    systick_delay_ms(5);

    systick_init(CORE_CLOCK_HZ);

    TEST_ASSERT_EQ(0, systick_get_ms());
}

static void test_deinit_stops(void)
{
    setup();
    systick_init(CORE_CLOCK_HZ);

    systick_deinit();

    TEST_ASSERT_EQ(0, SysTick->CTRL & 0x7U);
}

void test_systick_suite(void)
{
    RUN_TEST(test_init_load_1ms);
    RUN_TEST(test_delay_waits);
    RUN_TEST(test_timeout_expires);
    RUN_TEST(test_init_ctrl);
    RUN_TEST(test_init_restarts_from_zero);
    RUN_TEST(test_deinit_stops);
}
