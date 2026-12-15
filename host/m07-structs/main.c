#include <stdio.h>
#include <stdint.h>

struct led
{
    char port;          /* 'A', 'B', 'C', .... */
    uint8_t pin;        /* 0 to 15 */
    uint8_t active_low; /* 1: on when the pin is low */
};

typedef struct led led_t;

static void move_copy(led_t led)
{
    led.pin = 5;            /* changes the copy only */
    printf("in the copy: pin %d\n", led.pin);
}

static void move(led_t *led)
{
    led->pin = 5;           /* the same as (*led).pin = 5 */
}

int main(void)
{
    struct led blue = {'C', 13, 1};
    printf("blue:  P%c%d, active_low = %d\n", blue.port, blue.pin, blue.active_low);

    led_t green = { .port = 'A', .pin = 5 };
    printf("green: P%c%d, active_low = %d\n", green.port, green.pin, green.active_low);

    move_copy(blue);
    printf("after move_copy: pin %d\n", blue.pin);

    move(&blue);
    printf("after move:      pin %d\n", blue.pin);

    return 0;
}
