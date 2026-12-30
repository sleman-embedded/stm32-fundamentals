#include "ttest.h"
#include "driver_gpio.h"

#define GPIO_CR_RESET       0x44444444U     /* CRL and CRH: all floating inputs (RM0008 9.2.1, 9.2.2) */

static const gpio_pin_t pb5 = {GPIOB, GPIO_PIN_5};      /* free on the Bluepill */
static const gpio_pin_t pb13 = {GPIOB, GPIO_PIN_13};

/* every test starts with the clocks of all ports off (reset value) */
static void setup(void)
{
    RCC->APB2ENR = 0;
}

/* port B with its clock on and its registers at their reset values */
static void setup_gpiob(void)
{
    RCC->APB2ENR = RCC_APB2ENR_IOPBEN;
    RCC->APB2RSTR = RCC_APB2RSTR_IOPBRST;       /* hold port B in reset */
    RCC->APB2RSTR = 0;                          /* release it */
}

/* the MODE field of a pin: the low 2 bits of its 4 */
static uint32_t field_mode(uint32_t reg, uint32_t n)
{
    return (reg >> ((n % 8) * 4)) & 0x3U;
}

/* the CNF field of a pin: the high 2 bits of its 4 */
static uint32_t field_cnf(uint32_t reg, uint32_t n)
{
    return (reg >> ((n % 8) * 4 + 2)) & 0x3U;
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

static void test_set_mode_output(void)
{
    setup_gpiob();

    gpio_set_mode(pb5, GPIO_MODE_OUTPUT_2MHZ);

    TEST_ASSERT_EQ(GPIO_MODE_OUTPUT_2MHZ, field_mode(GPIOB->CRL, 5));
}

static void test_set_mode_high_pin(void)
{
    setup_gpiob();

    gpio_set_mode(pb13, GPIO_MODE_OUTPUT_2MHZ);

    TEST_ASSERT_EQ(GPIO_MODE_OUTPUT_2MHZ, field_mode(GPIOB->CRH, 13));      /* pin 13: CRH */
}

static void test_set_mode_overwrites(void)
{
    setup_gpiob();

    gpio_set_mode(pb5, GPIO_MODE_OUTPUT_50MHZ);     /* 11 */
    gpio_set_mode(pb5, GPIO_MODE_OUTPUT_2MHZ);      /* 10 */

    TEST_ASSERT_EQ(GPIO_MODE_OUTPUT_2MHZ, field_mode(GPIOB->CRL, 5));
}

static void test_set_mode_keeps_neighbors(void)
{
    setup_gpiob();

    gpio_set_mode(pb5, GPIO_MODE_OUTPUT_2MHZ);

    /* the whole register: the reset value plus our bit */
    TEST_ASSERT_EQ(GPIO_CR_RESET | (0x2U << 20), GPIOB->CRL);
}

static void test_set_cnf(void)
{
    setup_gpiob();

    gpio_set_cnf(pb5, GPIO_CNF_OUT_AF_PP);
    gpio_set_cnf(pb13, GPIO_CNF_OUT_AF_OD);

    TEST_ASSERT_EQ(GPIO_CNF_OUT_AF_PP, field_cnf(GPIOB->CRL, 5));       /* pin 5: CRL */
    TEST_ASSERT_EQ(GPIO_CNF_OUT_AF_OD, field_cnf(GPIOB->CRH, 13));      /* pin 13: the same bits, CRH */
}

/* MODE and CNF share the register: one must not change the other */
static void test_set_cnf_keeps_mode(void)
{
    setup_gpiob();
    gpio_set_mode(pb5, GPIO_MODE_OUTPUT_2MHZ);

    gpio_set_cnf(pb5, GPIO_CNF_OUT_PP);

    TEST_ASSERT_EQ(0x44244444U, GPIOB->CRL);    /* pin 5: CNF = 00, MODE = 10 */
}

static void test_init_writes_all_fields(void)
{
    setup_gpiob();
    const gpio_config_t config = {.pin = pb13, .mode = GPIO_MODE_OUTPUT_2MHZ, .cnf = GPIO_CNF_OUT_AF_OD};

    gpio_init(&config);

    TEST_ASSERT_EQ(GPIO_MODE_OUTPUT_2MHZ, field_mode(GPIOB->CRH, 13));
    TEST_ASSERT_EQ(GPIO_CNF_OUT_AF_OD, field_cnf(GPIOB->CRH, 13));
}

static void test_init_enables_clock(void)
{
    setup();                                        /* all clocks off */
    const gpio_config_t config = {.pin = pb5, .mode = GPIO_MODE_OUTPUT_2MHZ};

    gpio_init(&config);

    TEST_ASSERT_EQ(RCC_APB2ENR_IOPBEN, RCC->APB2ENR);
}

static void test_init_state_high(void)
{
    setup_gpiob();
    const gpio_config_t config = {.pin = pb5, .mode = GPIO_MODE_OUTPUT_2MHZ,
                                  .init_state = GPIO_STATE_HIGH};

    gpio_init(&config);

    TEST_ASSERT_EQ(1U << 5, GPIOB->ODR);
}

/* what is the level on the pin? It needs a moment */
static gpio_state_e level(gpio_pin_t pin)
{
    for(volatile uint32_t i = 0; i < 100; i++)
    {
    }
    return gpio_read(pin);
}

static void test_set_and_clear(void)
{
    setup_gpiob();
    gpio_set_cnf(pb5, GPIO_CNF_OUT_PP);
    gpio_set_mode(pb5, GPIO_MODE_OUTPUT_2MHZ);

    gpio_set(pb5);
    TEST_ASSERT_EQ(GPIO_STATE_HIGH, level(pb5));

    gpio_clear(pb5);
    TEST_ASSERT_EQ(GPIO_STATE_LOW, level(pb5));
}

static void test_toggle(void)
{
    setup_gpiob();
    gpio_set_cnf(pb5, GPIO_CNF_OUT_PP);
    gpio_set_mode(pb5, GPIO_MODE_OUTPUT_2MHZ);

    gpio_toggle(pb5);
    TEST_ASSERT_EQ(GPIO_STATE_HIGH, level(pb5));

    gpio_toggle(pb5);
    TEST_ASSERT_EQ(GPIO_STATE_LOW, level(pb5));
}

/* gpio_read must read the pin (IDR), not what we asked for (ODR).
   On the F103 the pulls use ODR too, so they can't tell the two apart. An analog pin can:
   its digital input is off and IDR always reads 0 (RM0008 9.1, analog configuration) */
static void test_read_is_not_odr(void)
{
    setup_gpiob();                              /* PB5 is an input */
    gpio_set_cnf(pb5, GPIO_CNF_OUT_PP);         /* 00: in input mode, analog */

    gpio_set(pb5);

    TEST_ASSERT_EQ(1U << 5, GPIOB->ODR);
    TEST_ASSERT_EQ(GPIO_STATE_LOW, level(pb5));
}

static void test_deinit(void)
{
    setup_gpiob();
    const gpio_config_t config = {.pin = pb13, .mode = GPIO_MODE_OUTPUT_2MHZ, .cnf = GPIO_CNF_OUT_AF_PP,
                                  .init_state = GPIO_STATE_HIGH};
    gpio_init(&config);

    gpio_deinit(pb13);

    TEST_ASSERT_EQ(GPIO_CR_RESET, GPIOB->CRH);
    TEST_ASSERT_EQ(0, GPIOB->ODR);
}

static void test_deinit_keeps_the_port(void)
{
    setup_gpiob();
    gpio_set_mode(pb5, GPIO_MODE_OUTPUT_2MHZ);
    gpio_set_mode(pb13, GPIO_MODE_OUTPUT_2MHZ);

    gpio_deinit(pb13);

    TEST_ASSERT_EQ(RCC_APB2ENR_IOPBEN, RCC->APB2ENR);                   /* clock still on */
    TEST_ASSERT_EQ(GPIO_MODE_OUTPUT_2MHZ, field_mode(GPIOB->CRL, 5));   /* PB5 still an output */
}

static void test_init_table(void)
{
    setup_gpiob();
    static const gpio_config_t table[] = {
        {.pin = {GPIOB, GPIO_PIN_5},  .mode = GPIO_MODE_OUTPUT_2MHZ},
        {.pin = {GPIOB, GPIO_PIN_13}, .mode = GPIO_MODE_OUTPUT_2MHZ},
        {.pin = {GPIOB, GPIO_PIN_14}, .mode = GPIO_MODE_OUTPUT_2MHZ},
    };

    gpio_init_table(table, 2);                  /* only two of the three */

    TEST_ASSERT_EQ(GPIO_MODE_OUTPUT_2MHZ, field_mode(GPIOB->CRL, 5));
    TEST_ASSERT_EQ(GPIO_MODE_OUTPUT_2MHZ, field_mode(GPIOB->CRH, 13));
    TEST_ASSERT_EQ(GPIO_MODE_INPUT, field_mode(GPIOB->CRH, 14));
}

void test_gpio_suite(void)
{
    RUN_TEST(test_clock_enable_gpiob);
    RUN_TEST(test_clock_enable_gpiod);
    RUN_TEST(test_clock_enable_two_ports);
    RUN_TEST(test_clock_disable);
    RUN_TEST(test_set_mode_output);
    RUN_TEST(test_set_mode_high_pin);
    RUN_TEST(test_set_mode_overwrites);
    RUN_TEST(test_set_mode_keeps_neighbors);
    RUN_TEST(test_set_cnf);
    RUN_TEST(test_set_cnf_keeps_mode);
    RUN_TEST(test_init_writes_all_fields);
    RUN_TEST(test_init_enables_clock);
    RUN_TEST(test_init_state_high);
    RUN_TEST(test_set_and_clear);
    RUN_TEST(test_toggle);
    RUN_TEST(test_read_is_not_odr);
    RUN_TEST(test_deinit);
    RUN_TEST(test_deinit_keeps_the_port);
    RUN_TEST(test_init_table);
}
