#include <stdio.h>
#include <stdint.h>

static void print_bits(uint32_t value, const char *name)
{
    for(int bit = 31; bit >= 0; bit--)
    {
        printf("%u", (value >> bit) & 1U);
        if((bit % 8) == 0)
        {
            printf(" ");
        }
    }
    printf(" %s\n", name);
}

int main(void)
{
    uint32_t reg = 0;

    reg |= (1U << 13);
    print_bits(reg, "set bit 13");
    reg |= (1U << 2);
    print_bits(reg, "set bit 2");
    reg &= ~(1U << 13);
    print_bits(reg, "clear bit 13");
    reg ^= (1U << 2);
    print_bits(reg, "toggle bit 2");
    reg ^= (1U << 2);
    print_bits(reg, "toggle bit 2");

    if(reg & (1U << 2))
    {
        printf("bit 2 is 1\n");
    }else
    {
        printf("bit 2 is 0\n");
    }

    printf("1 << 31 = %d\n", 1 << 31);
    printf("1U << 31 = %u\n", 1U << 31);

    return 0;
}