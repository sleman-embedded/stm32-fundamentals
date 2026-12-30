#include "ttest.h"
#include "driver_gpio.h"

#define GPIOB_MODER_RESET   0x00000280U     // PB3, PB4 used by JTAG (RM0383 8.4.1)

static const gpio_pin_t pb5 = {GPIOB, GPIO_PIN_5};      // free on the Blackpill
static const gpio_pin_t pb13 = {GPIOB, GPIO_PIN_13};

// every test starts with the clocks of all ports off (reset value)
static void setup(void)
{
    RCC->AHB1ENR = 0;
}

// port B with its clock on and its registers at their reset values
static void setup_gpiob(void)
{
    RCC->AHB1ENR = RCC_AHB1ENR_GPIOBEN;
    RCC->AHB1RSTR = RCC_AHB1RSTR_GPIOBRST;      // hold port B in reset
    RCC->AHB1RSTR = 0;                          // release it
}

// a field of 2 bits per pin
static uint32_t field2(uint32_t reg, uint32_t n)
{
    return (reg >> (n * 2)) & 0x3U;
}

static void test_clock_enable_gpiob(void)
{
    setup();

    gpio_clock_enable(GPIOB);

    TEST_ASSERT_EQ(RCC_AHB1ENR_GPIOBEN, RCC->AHB1ENR);
}

static void test_clock_enable_gpioh(void)
{
    setup();

    gpio_clock_enable(GPIOH);

    TEST_ASSERT_EQ(RCC_AHB1ENR_GPIOHEN, RCC->AHB1ENR);
}

static void test_clock_enable_two_ports(void)
{
    setup();

    gpio_clock_enable(GPIOB);
    gpio_clock_enable(GPIOC);

    TEST_ASSERT_EQ(RCC_AHB1ENR_GPIOBEN | RCC_AHB1ENR_GPIOCEN, RCC->AHB1ENR);
}

static void test_clock_disable(void)
{
    setup();
    gpio_clock_enable(GPIOB);
    gpio_clock_enable(GPIOC);

    gpio_clock_disable(GPIOB);

    TEST_ASSERT_EQ(RCC_AHB1ENR_GPIOCEN, RCC->AHB1ENR);      // only C is left
}

static void test_set_mode_output(void)
{
    setup_gpiob();

    gpio_set_mode(pb5, GPIO_MODE_OUTPUT);

    TEST_ASSERT_EQ(GPIO_MODE_OUTPUT, field2(GPIOB->MODER, 5));
}

static void test_set_mode_high_pin(void)
{
    setup_gpiob();

    gpio_set_mode(pb13, GPIO_MODE_OUTPUT);

    TEST_ASSERT_EQ(GPIO_MODE_OUTPUT, field2(GPIOB->MODER, 13));
}

static void test_set_mode_overwrites(void)
{
    setup_gpiob();

    gpio_set_mode(pb5, GPIO_MODE_ANALOG);       // 11
    gpio_set_mode(pb5, GPIO_MODE_OUTPUT);       // 01

    TEST_ASSERT_EQ(GPIO_MODE_OUTPUT, field2(GPIOB->MODER, 5));
}

static void test_set_mode_keeps_neighbors(void)
{
    setup_gpiob();

    gpio_set_mode(pb5, GPIO_MODE_OUTPUT);

    // the whole register: the reset value plus our bit
    TEST_ASSERT_EQ(GPIOB_MODER_RESET | (0x1U << 10), GPIOB->MODER);
}

static void test_set_otype(void)
{
    setup_gpiob();

    gpio_set_otype(pb13, GPIO_OTYPE_OD);

    TEST_ASSERT_EQ(1U << 13, GPIOB->OTYPER);
}

static void test_set_speed(void)
{
    setup_gpiob();

    gpio_set_speed(pb13, GPIO_SPEED_FAST);

    TEST_ASSERT_EQ(GPIO_SPEED_FAST, field2(GPIOB->OSPEEDR, 13));
}

static void test_set_pull(void)
{
    setup_gpiob();

    gpio_set_pull(pb13, GPIO_PULL_DOWN);

    TEST_ASSERT_EQ(GPIO_PULL_DOWN, field2(GPIOB->PUPDR, 13));
}

static void test_set_af(void)
{
    setup_gpiob();

    gpio_set_af(pb5, GPIO_AF5);
    gpio_set_af(pb13, GPIO_AF7);

    TEST_ASSERT_EQ((uint32_t)GPIO_AF5 << 20, GPIOB->AFR[0]);    // pin 5: bits 20 to 23
    TEST_ASSERT_EQ((uint32_t)GPIO_AF7 << 20, GPIOB->AFR[1]);    // pin 13: the same bits, AFR[1]
}

static void test_init_writes_all_fields(void)
{
    setup_gpiob();
    const gpio_config_t config = {.pin = pb13, .mode = GPIO_MODE_ALTFN, .otype = GPIO_OTYPE_OD,
                                  .speed = GPIO_SPEED_FAST, .pull = GPIO_PULL_UP, .af = GPIO_AF7};

    gpio_init(&config);

    TEST_ASSERT_EQ(GPIO_MODE_ALTFN, field2(GPIOB->MODER, 13));
    TEST_ASSERT_EQ(1U << 13, GPIOB->OTYPER);
    TEST_ASSERT_EQ(GPIO_SPEED_FAST, field2(GPIOB->OSPEEDR, 13));
    TEST_ASSERT_EQ(GPIO_PULL_UP, field2(GPIOB->PUPDR, 13));
    TEST_ASSERT_EQ((uint32_t)GPIO_AF7 << 20, GPIOB->AFR[1]);
}

static void test_init_enables_clock(void)
{
    setup();                                        // all clocks off
    const gpio_config_t config = {.pin = pb5, .mode = GPIO_MODE_OUTPUT};

    gpio_init(&config);

    TEST_ASSERT_EQ(RCC_AHB1ENR_GPIOBEN, RCC->AHB1ENR);
}

static void test_init_state_high(void)
{
    setup_gpiob();
    const gpio_config_t config = {.pin = pb5, .mode = GPIO_MODE_OUTPUT,
                                  .init_state = GPIO_STATE_HIGH};

    gpio_init(&config);

    TEST_ASSERT_EQ(1U << 5, GPIOB->ODR);
}

// what is the level on the pin? A pull resistor needs a moment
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
    gpio_set_mode(pb5, GPIO_MODE_OUTPUT);

    gpio_set(pb5);
    TEST_ASSERT_EQ(GPIO_STATE_HIGH, level(pb5));

    gpio_clear(pb5);
    TEST_ASSERT_EQ(GPIO_STATE_LOW, level(pb5));
}

static void test_toggle(void)
{
    setup_gpiob();
    gpio_set_mode(pb5, GPIO_MODE_OUTPUT);

    gpio_toggle(pb5);
    TEST_ASSERT_EQ(GPIO_STATE_HIGH, level(pb5));

    gpio_toggle(pb5);
    TEST_ASSERT_EQ(GPIO_STATE_LOW, level(pb5));
}

static void test_read_pulls(void)
{
    setup_gpiob();                              // PB5 is an input

    gpio_set_pull(pb5, GPIO_PULL_UP);
    TEST_ASSERT_EQ(GPIO_STATE_HIGH, level(pb5));

    gpio_set_pull(pb5, GPIO_PULL_DOWN);
    TEST_ASSERT_EQ(GPIO_STATE_LOW, level(pb5));
}

static void test_open_drain(void)
{
    setup_gpiob();
    gpio_set_otype(pb5, GPIO_OTYPE_OD);
    gpio_set_mode(pb5, GPIO_MODE_OUTPUT);

    gpio_set(pb5);                              // high: the pin lets go
    gpio_set_pull(pb5, GPIO_PULL_DOWN);
    TEST_ASSERT_EQ(GPIO_STATE_LOW, level(pb5));
    gpio_set_pull(pb5, GPIO_PULL_UP);
    TEST_ASSERT_EQ(GPIO_STATE_HIGH, level(pb5));

    gpio_clear(pb5);                            // low: the pin drives
    TEST_ASSERT_EQ(GPIO_STATE_LOW, level(pb5));
}

static void test_deinit(void)
{
    setup_gpiob();
    const gpio_config_t config = {.pin = pb13, .mode = GPIO_MODE_OUTPUT, .otype = GPIO_OTYPE_OD,
                                  .speed = GPIO_SPEED_FAST, .af = GPIO_AF7,
                                  .init_state = GPIO_STATE_HIGH};
    gpio_init(&config);

    gpio_deinit(pb13);

    TEST_ASSERT_EQ(GPIOB_MODER_RESET, GPIOB->MODER);
    TEST_ASSERT_EQ(0, GPIOB->OTYPER);
    TEST_ASSERT_EQ(0, field2(GPIOB->OSPEEDR, 13));
    TEST_ASSERT_EQ(0, GPIOB->AFR[1]);
    TEST_ASSERT_EQ(0, GPIOB->ODR);
}

static void test_deinit_keeps_the_port(void)
{
    setup_gpiob();
    gpio_set_mode(pb5, GPIO_MODE_OUTPUT);
    gpio_set_mode(pb13, GPIO_MODE_OUTPUT);

    gpio_deinit(pb13);

    TEST_ASSERT_EQ(RCC_AHB1ENR_GPIOBEN, RCC->AHB1ENR);          // clock still on
    TEST_ASSERT_EQ(GPIO_MODE_OUTPUT, field2(GPIOB->MODER, 5));  // PB5 still an output
}

static void test_init_table(void)
{
    setup_gpiob();
    static const gpio_config_t table[] = {
        {.pin = {GPIOB, GPIO_PIN_5},  .mode = GPIO_MODE_OUTPUT},
        {.pin = {GPIOB, GPIO_PIN_13}, .mode = GPIO_MODE_OUTPUT},
        {.pin = {GPIOB, GPIO_PIN_14}, .mode = GPIO_MODE_OUTPUT},
    };

    gpio_init_table(table, 2);                  // only two of the three

    TEST_ASSERT_EQ(GPIO_MODE_OUTPUT, field2(GPIOB->MODER, 5));
    TEST_ASSERT_EQ(GPIO_MODE_OUTPUT, field2(GPIOB->MODER, 13));
    TEST_ASSERT_EQ(GPIO_MODE_INPUT, field2(GPIOB->MODER, 14));
}

void test_gpio_suite(void)
{
    RUN_TEST(test_clock_enable_gpiob);
    RUN_TEST(test_clock_enable_gpioh);
    RUN_TEST(test_clock_enable_two_ports);
    RUN_TEST(test_clock_disable);
    RUN_TEST(test_set_mode_output);
    RUN_TEST(test_set_mode_high_pin);
    RUN_TEST(test_set_mode_overwrites);
    RUN_TEST(test_set_mode_keeps_neighbors);
    RUN_TEST(test_set_otype);
    RUN_TEST(test_set_speed);
    RUN_TEST(test_set_pull);
    RUN_TEST(test_set_af);
    RUN_TEST(test_init_writes_all_fields);
    RUN_TEST(test_init_enables_clock);
    RUN_TEST(test_init_state_high);
    RUN_TEST(test_set_and_clear);
    RUN_TEST(test_toggle);
    RUN_TEST(test_read_pulls);
    RUN_TEST(test_open_drain);
    RUN_TEST(test_deinit);
    RUN_TEST(test_deinit_keeps_the_port);
    RUN_TEST(test_init_table);
}