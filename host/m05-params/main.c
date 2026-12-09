#include <stdio.h>

static void swap(int *a, int *b);
static void divide(int a, int b, int *quotient, int *remainder);
static void show(const int *p);

int main(void)
{
    int a = 3;
    int b = 7;
    int q;
    int r;

    swap(&a, &b);
    printf("after swap: a = %d, b = %d\n", a, b);

    divide(17, 5, &q, &r);
    printf("17 / 5 = %d, remainder %d\n", q, r);

    show(&a);

    return 0;
}

static void swap(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

static void divide(int a, int b, int *quotient, int *remainder)
{
    *quotient = a / b;
    *remainder = a % b ;
}

static void show(const int *p)
{
    printf("value = %d\n", *p);
}