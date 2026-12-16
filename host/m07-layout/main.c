#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

struct mixed
{
    uint8_t a;
    uint32_t b;
    uint8_t c;
};

struct sorted
{
    uint32_t b;
    uint8_t a;
    uint8_t c;
};

struct regs
{
    uint32_t first;     /* offset 0x00 */
    uint32_t second;    /* offset 0x04 */
    uint32_t pair[2];   /* offset 0x08 */
    uint32_t last;      /* offset 0x10 */

};

int main(void)
{
    printf("mixed:  size %d\n", (int)sizeof(struct mixed));
    printf("  a at %d, b at %d, c at %d\n", (int)offsetof(struct mixed, a),
           (int)offsetof(struct mixed, b), (int)offsetof(struct mixed, c));

    printf("sorted: size %d\n", (int)sizeof(struct sorted));
    printf("  b at %d, a at %d, c at %d\n", (int)offsetof(struct sorted, b),
           (int)offsetof(struct sorted, a), (int)offsetof(struct sorted, c));

    printf("regs:   size %d\n", (int)sizeof(struct regs));
    printf("  first 0x%02X, second 0x%02X, pair 0x%02X, last 0x%02X\n",
           (unsigned)offsetof(struct regs, first), (unsigned)offsetof(struct regs, second),
           (unsigned)offsetof(struct regs, pair), (unsigned)offsetof(struct regs, last));
    
    return 0;
}