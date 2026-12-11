#include <stdio.h>
#include <stdint.h>

static void copy(uint32_t *dst, const uint32_t *src, uint32_t size);

int main(void)
{
    uint32_t values[4] = {10, 20, 30, 40};
    uint32_t backup[4];
    uint32_t *p = values;   /* same as &values[0] */

    printf("p     = %p\n", (void *)p);
    printf("p + 1 = %p\n", (void *)(p + 1));

    printf("p[2]     = %u\n", p[2]);
    printf("*(p + 2) = %u\n", *(p + 2));

    printf("sizeof(values) = %d\n", (int)sizeof(values));

    copy(backup, values, 4);
    printf("backup[3] = %u\n", backup[3]);

    return 0;
}

static void copy(uint32_t *dst, const uint32_t *src, uint32_t size)
{
    for(uint32_t i = 0; i < size; i++)
    {
        dst[i] = src[i];
    }
}
