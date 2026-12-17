#include <stdio.h>

typedef enum
{
    GPIO_MODE_INPUT  = 0,   /* 00 */
    GPIO_MODE_OUTPUT = 1,   /* 01 */
    GPIO_MODE_ALTFN  = 2,   /* 10 */
    GPIO_MODE_ANALOG = 3    /* 11 */
} gpio_mode_e;

static void print_mode(gpio_mode_e mode)
{
    switch(mode)
    {
        case GPIO_MODE_INPUT:
            printf("%d: input\n", mode);
            break;
        case GPIO_MODE_OUTPUT:
            printf("%d: output\n", mode);
            break;
        default:
            printf("%d: something else\n", mode);
            break;
    }
}

int main(void)
{
    gpio_mode_e led_mode = GPIO_MODE_OUTPUT;

    print_mode(led_mode);
    print_mode(GPIO_MODE_INPUT);
    print_mode(GPIO_MODE_ANALOG);

    printf("size: %d\n", (int)sizeof(gpio_mode_e));

    return 0;
}

