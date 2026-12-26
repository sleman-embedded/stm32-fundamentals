#include "ttest.h"
#include "driver_gpio.h"

#define GPIOB_MODER_RESET   0x00000280U     // PB3, PB4 used by JTAG (RM0383 8.4.1)
#define GPIOB_PUPDR_RESET   0x00000100U     // PB4 pull-up (RM0383 8.4.4)

static const gpio_pin_t pb5 = {GPIOB, GPIO_PIN_5};     // free on the Blackpill

// every test starts from the reset values
static void setup(void)
{
    gpio_clock_enable(GPIOB);
    gpio_port_reset(GPIOB);
}

// a field of 2 bits per pin
static uint32_t field2(uint32_t reg, uint32_t n)
{
    return (reg >> (n * 2)) & 0x3U;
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

    TEST_ASSERT_EQ(GPIOB_MODER_RESET, GPIOB->MODER);
    TEST_ASSERT_EQ(GPIOB_PUPDR_RESET, GPIOB->PUPDR);
}

static void test_init_output(void)
{
    setup();
    gpio_config_t config = {.pin = pb5, .mode = GPIO_MODE_OUTPUT};

    gpio_init(&config);

    TEST_ASSERT_EQ(GPIO_MODE_OUTPUT, field2(GPIOB->MODER, 5));
}

static void test_init_pull_up(void)
{
    setup();
    gpio_config_t config = {.pin = pb5, .mode = GPIO_MODE_INPUT, .pull = GPIO_PULL_UP};

    gpio_init(&config);

    TEST_ASSERT_EQ(GPIO_PULL_UP, field2(GPIOB->PUPDR, 5));
}

static void test_init_af(void)
{
    setup();
    gpio_config_t config = {.pin = {GPIOB, GPIO_PIN_9}, .mode = GPIO_MODE_ALTFN, .af = GPIO_AF7};

    gpio_init(&config);

    TEST_ASSERT_EQ(GPIO_AF7, (GPIOB->AFR[1] >> 4) & 0xFU);     // pin 9: AFR[1], bits 4..7
}

static void test_set_and_clear(void)
{
    setup();
    gpio_config_t config = {.pin = pb5, .mode = GPIO_MODE_OUTPUT};
    gpio_init(&config);

    gpio_set(pb5);
    TEST_ASSERT_EQ(1U << 5, GPIOB->ODR & (1U << 5));

    gpio_clear(pb5);
    TEST_ASSERT_EQ(0, GPIOB->ODR & (1U << 5));
}

static void test_read_pull_up_and_down(void)
{
    setup();
    gpio_config_t config = {.pin = pb5, .mode = GPIO_MODE_INPUT, .pull = GPIO_PULL_UP};

    gpio_init(&config);
    wait_a_little();                        // the pull needs a moment
    TEST_ASSERT_EQ(GPIO_STATE_HIGH, gpio_read(pb5));

    config.pull = GPIO_PULL_DOWN;
    gpio_init(&config);
    wait_a_little();
    TEST_ASSERT_EQ(GPIO_STATE_LOW, gpio_read(pb5));
}

static void test_get_mode(void)
{
    setup();
    gpio_config_t config = {.pin = pb5, .mode = GPIO_MODE_OUTPUT};
    gpio_init(&config);

    TEST_ASSERT_EQ(GPIO_MODE_OUTPUT, gpio_get_mode(pb5));
}

void test_gpio_suite(void)
{
    RUN_TEST(test_port_reset);
    RUN_TEST(test_init_output);
    RUN_TEST(test_init_pull_up);
    RUN_TEST(test_init_af);
    RUN_TEST(test_set_and_clear);
    RUN_TEST(test_read_pull_up_and_down);
    RUN_TEST(test_get_mode);
}