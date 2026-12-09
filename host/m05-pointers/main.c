#include <stdio.h>

int main(void)
{
    int x = 10;
    int *p = &x;        /* p holds the address of x */

    printf("x  = %d\n", x);
    printf("&x = %p\n", (void *)&x);
    printf("p  = %p\n", (void *)p);
    printf("*p = %d\n", *p);        /* the value at that address */

    *p = 20;            /* write through the pointer */
    printf("x  = %d\n", x);

    printf("sizeof(int)   = %d\n", (int)sizeof(int));
    printf("sizeof(int *) = %d\n", (int)sizeof(int *));

    int *nothing = NULL;    /* points to nothing */
    printf("nothing = %p\n", (void *)nothing);

    return 0;
}