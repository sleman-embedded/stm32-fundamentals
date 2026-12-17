#include "calc.h"

int calls = 0;          // the variable lives here

static int half(int x)  // private to this file
{
    return x / 2;
}

int add(int a, int b)
{
    calls++;
    return a + b;
}

int average(int a, int b)
{
    calls++;
    return half(a + b);
}