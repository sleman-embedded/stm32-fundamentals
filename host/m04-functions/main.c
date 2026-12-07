#include <stdio.h>

/* declarations (prototypes) */
static int square(int x);
static void swap(int a, int b);

int main(void)
{
    int a = 3;
    int b = 7;

    printf("square(%d) = %d\n", a, square(a));

    swap(a, b);
    printf("after swap: a = %d, b = %d\n", a, b);

    return 0;
}

static int square(int x)
{
    return x * x;
}

static void swap(int a, int b)
{
    int tmp = a;

    a = b;
    b = tmp;
    printf("inside swap: a = %d, b = %d\n", a, b);
}