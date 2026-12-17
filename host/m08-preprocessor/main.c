#include <stdio.h>
#include "board.h"

#define SQUARE(x) ((x) * (x))

int main(void)
{
    led_t led = {LED_PORT, LED_PIN};

    printf("led: P%c%d\n", led.port, led.pin);
    printf("square: %d\n", SQUARE(1 + 2));

#ifdef DEBUG
    printf("debug build\n");
#endif

    return 0;
}