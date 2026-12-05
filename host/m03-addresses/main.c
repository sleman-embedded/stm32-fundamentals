#include <stdio.h>

int init_var = 10;              /* global with a value  */
int zero_var;                   /* global, no value     */
const int const_var = 20;       /* global const         */

int main(void)
{
    static int static_var = 30; /* static local */
    int local_var = 40;         /* local        */
    char *text = "hello";       /* string       */

    printf("init_var    %p\n",   (void *)&init_var);
    printf("zero_var    %p\n",   (void *)&zero_var);
    printf("const_var   %p\n",   (void *)&const_var);
    printf("static_var  %p\n",   (void *)&static_var);
    printf("\"hello\"     %p\n", (void *)text);
    printf("local_var   %p\n",   (void *)&local_var);

    return 0;
}