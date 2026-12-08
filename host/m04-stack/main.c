#include <stdio.h>

void second(void)
{
    int b = 2;
    printf("b in second: %p\n", (void *)&b);
}

void first(void)
{
    int a = 1;
    printf("a in first: %p\n", (void *)&a);
    second();
}

void dive(int depth)
{
    int local = depth;
    printf("depth %d: %p\n", local, (void *)&local);
    if(depth < 4)
    {
        dive(depth + 1);
    }
}

int main(void)
{
    int m = 0;

    printf("m in main:  %p\n", (void *)&m);
    first();

    dive(0);

    return 0;
}