#include "ttest.h"
#include "driver_gpio.h"

#define GPIO_CR_RESET       0x44444444U     /* CRL and CRH: all floating inputs (RM0008 9.2.1, 9.2.2) */

static const gpio_pin_t pb5 = {GPIOB, GPIO_PIN_5};     /* free on the Bluepill */

/* every test starts from the reset values */
static void setup(void)
{
    gpio_clock_enable(GPIOB);
    gpio_port_reset(GPIOB);
}

/* a field of 4 bits per pin: CNF (2 bits), MODE (2 bits) */
static uint32_t field4(uint32_t reg, uint32_t n)
{
    return (reg >> ((n % 8) * 4)) & 0xFU;
}

static void wait_a_little(void)
{
    for(volatile uint32_t i = 0; i < 100; i++)
    {
    }
}

static void test_port_reset(void)
{
    setup();

    TEST_ASSERT_EQ(GPIO_CR_RESET, GPIOB->CRL);
    TEST_ASSERT_EQ(GPIO_CR_RESET, GPIOB->CRH);
}

static void test_init_output(void)
{
    setup();
    gpio_config_t config = {.pin = pb5, .mode = GPIO_MODE_OUTPUT_2MHZ};

    gpio_init(&config);

    TEST_ASSERT_EQ(0x2, field4(GPIOB->CRL, 5));     /* CNF = 00, MODE = 10 */
}

static void test_init_open_drain(void)
{
    setup();
    gpio_config_t config = {.pin = pb5, .mode = GPIO_MODE_OUTPUT_2MHZ, .cnf = GPIO_CNF_OUT_OD};

    gpio_init(&config);

    TEST_ASSERT_EQ(0x6, field4(GPIOB->CRL, 5));     /* CNF = 01, MODE = 10 */
}

static void test_init_af(void)
{
    setup();
    gpio_config_t config = {.pin = {GPIOB, GPIO_PIN_9}, .mode = GPIO_MODE_OUTPUT_2MHZ, .cnf = GPIO_CNF_OUT_AF_PP};

    gpio_init(&config);

    TEST_ASSERT_EQ(0xA, field4(GPIOB->CRH, 9));     /* pin 9: CRH. CNF = 10, MODE = 10 */
}

static void test_set_and_clear(void)
{
    setup();
    gpio_config_t config = {.pin = pb5, .mode = GPIO_MODE_OUTPUT_2MHZ};
    gpio_init(&config);

    gpio_set(pb5);
    TEST_ASSERT_EQ(1U << 5, GPIOB->ODR & (1U << 5));

    gpio_clear(pb5);
    TEST_ASSERT_EQ(0, GPIOB->ODR & (1U << 5));
}

/* the driver has no input pulls on the F103: read back the level of an output */
static void test_read_output(void)
{
    setup();
    gpio_config_t config = {.pin = pb5, .mode = GPIO_MODE_OUTPUT_2MHZ};
    gpio_init(&config);

    gpio_set(pb5);
    wait_a_little();                        /* the pin needs a moment */
    TEST_ASSERT_EQ(GPIO_STATE_HIGH, gpio_read(pb5));

    gpio_clear(pb5);
    wait_a_little();
    TEST_ASSERT_EQ(GPIO_STATE_LOW, gpio_read(pb5));
}

static void test_get_mode(void)
{
    setup();
    gpio_config_t config = {.pin = pb5, .mode = GPIO_MODE_OUTPUT_2MHZ};
    gpio_init(&config);

    TEST_ASSERT_EQ(GPIO_MODE_OUTPUT_2MHZ, gpio_get_mode(pb5));
}

void test_gpio_suite(void)
{
    RUN_TEST(test_port_reset);
    RUN_TEST(test_init_output);
    RUN_TEST(test_init_open_drain);
    RUN_TEST(test_init_af);
    RUN_TEST(test_set_and_clear);
    RUN_TEST(test_read_output);
    RUN_TEST(test_get_mode);
}
