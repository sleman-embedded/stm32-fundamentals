#include <stdio.h>
#include <stdint.h>

static void print_bits(uint32_t value, const char *name)
{
    for(int bit = 31; bit >= 0; bit--)
    {
        printf("%u", (value >> bit) & 1U);
        if(bit % 8 == 0)
        {
            printf(" ");
        }
    }
    printf(" %s\n", name);
}

int main(void)
{
    uint32_t reg = 0xFFFFFFFF;      /* every field is 11 */

    print_bits(reg, "start");

    reg = (0x1U << 26);             /* bug: the other fields are gone */
    print_bits(reg, "only write");

    reg = 0xFFFFFFFF;
    reg |= (0x1U << 26);            /* bug: OR can't turn a 1 into 0 */
    print_bits(reg, "only OR");



    reg &= ~(0x3U << 26);           /* clear the field */
    print_bits(reg, "clear");
    reg |= (0x1U << 26);            /* then write the value */
    print_bits(reg, "set");

    reg = 0xFFFFFFFF;
    reg = (reg & ~(0x3U << 26)) | (0x1U << 26);     /* the same, in one line */
    print_bits(reg, "one line");

    printf("field = %u\n", (reg >> 26) & 0x3U);

    return 0;
}