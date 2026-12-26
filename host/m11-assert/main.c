#include <stdio.h>

// #x turns the argument into a string: x == 5 becomes "x == 5"
#define ASSERT(x) \
    do { if(!(x)) { printf("%s:%d: failed: %s\n", __FILE__, __LINE__, #x); } } while(0)

static int add(int a, int b)
{
    return a + b;
}

int main(void)
{
    printf("this is %s, line %d\n", __FILE__, __LINE__);

    ASSERT(add(2, 2) == 4);         // passes: prints nothing
    ASSERT(add(2, 2) == 5);         // fails: printes where and what

    return 0;
}