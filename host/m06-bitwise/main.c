#include <stdio.h>
#include <stdint.h>

static void print_binary(uint8_t value, const char *name)
{
    for(int bit = 7; bit >= 0; bit--)
    {
        printf("%d", (value >> bit) & 1);
    }
    printf(" %s\n", name);
}

int main(void)
{
    uint8_t a = 0b00001100;
    uint8_t b = 0b00001010;

    print_binary(a, "a");
    print_binary(b, "b");
    print_binary(a & b, "a & b");
    print_binary(a | b, "a | b");
    print_binary(a ^ b, "a ^ b");
    print_binary(~a, "~a");

    print_binary(1 << 3, "1 << 3");
    print_binary(a >> 2, "a >> 2");
    print_binary(a << 4, "a << 4");
    print_binary(a << 6, "a << 6");

    printf("a & 0b0011  = %d\n", a & 0b0011);
    printf("a && 0b0011 = %d\n", a && 0b0011);

    return 0;
}