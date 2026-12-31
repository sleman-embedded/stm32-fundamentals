#include "ttest.h"
#include "driver_systick.h"

#define CORE_CLOCK_HZ   8000000U            /* HSI */
#define CYCLES_PER_MS   8000U               /* 8 MHz */

/* count CPU cycles from now, in DWT->CYCCNT (ARMv7-M manual C1.8) */
static void cycles_start(void)
{
    DCB->DEMCR |= DCB_DEMCR_TRCENA_Msk;         /* turn on the DWT */
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;        /* count */
}

/* wait until the next tick is close: less than 10 % of the ms left */
static void wait_late_in_tick(void)
{
    while(SysTick->VAL > CYCLES_PER_MS / 10)    /* VAL counts down */
    {
    }
}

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

static void test_delay_at_least_1ms(void)
{
    setup();
    systick_init(CORE_CLOCK_HZ);
    wait_late_in_tick();                        /* the worst case */

    cycles_start();
    systick_delay_ms(1);
    uint32_t cycles = DWT->CYCCNT;

    TEST_ASSERT_AT_LEAST(CYCLES_PER_MS, cycles);
}

static void test_delay_at_most_2ms(void)
{
    setup();
    systick_init(CORE_CLOCK_HZ);                /* a new tick starts here: the longest wait */

    cycles_start();
    systick_delay_ms(1);
    uint32_t cycles = DWT->CYCCNT;

    TEST_ASSERT_AT_MOST(2 * CYCLES_PER_MS + 500, cycles);   /* 500: the code around it */
}

static void test_timeout_not_early(void)
{
    setup();
    systick_init(CORE_CLOCK_HZ);
    systick_timeout_t timeout;
    wait_late_in_tick();                        /* the worst case */

    cycles_start();
    systick_timeout_start(&timeout, 1);
    while(!systick_timeout_expired(&timeout))
    {
    }
    uint32_t cycles = DWT->CYCCNT;

    TEST_ASSERT_AT_LEAST(CYCLES_PER_MS, cycles);
}

static void test_timeout_over_the_wrap(void)
{
    setup();
    systick_init(CORE_CLOCK_HZ);                /* now: 0 ms, just after the wrap */

    /* both started 5 ms before the wrap */
    systick_timeout_t short_one = {.start_ms = 0U - 5U, .duration_ms = 3};
    systick_timeout_t long_one = {.start_ms = 0U - 5U, .duration_ms = 100};

    TEST_ASSERT_EQ(true, systick_timeout_expired(&short_one));
    TEST_ASSERT_EQ(false, systick_timeout_expired(&long_one));
}

void test_systick_suite(void)
{
    RUN_TEST(test_init_load_1ms);
    RUN_TEST(test_delay_waits);
    RUN_TEST(test_timeout_expires);
    RUN_TEST(test_init_ctrl);
    RUN_TEST(test_init_restarts_from_zero);
    RUN_TEST(test_deinit_stops);
    RUN_TEST(test_delay_at_least_1ms);
    RUN_TEST(test_delay_at_most_2ms);
    RUN_TEST(test_timeout_not_early);
    RUN_TEST(test_timeout_over_the_wrap);
}
