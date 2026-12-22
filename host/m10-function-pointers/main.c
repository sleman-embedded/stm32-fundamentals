#include <stdio.h>
#include <stddef.h>

static int add(int a, int b)
{
    return a + b;
}

static int sub(int a, int b)
{
    return a - b;
}

static int mul(int a, int b)
{
    return a * b;
}

typedef int (*operation_t)(int a, int b);       // a pointer to a function like add

static void apply(operation_t op, int a, int b)
{
    if(op == NULL)
    {
        printf("No operation\n");
        return;
    }
    printf("result: %d\n", op(a, b));
}

int main(void)
{
    int (*f)(int, int) = add;
    printf("add at %p, f(2, 3) = %d\n", (void *)f, f(2, 3));

    operation_t menu[] = {add, sub, mul};
    for(int i = 0; i < 3; i++)
    {
        printf("menu[%d](6, 2) = %d\n", i, menu[i](6, 2));
    }

    apply(mul, 4, 5);       // a callback
    apply(NULL, 4, 5);

    return 0;
}