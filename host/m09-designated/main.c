#include <stdio.h>

typedef struct
{
    int width;
    int height;
    int depth;
} box_t;

static void box_print(const char *name, box_t b)
{
    printf("%s: %d x %d x %d\n", name, b.width, b.height, b.depth);
}

int main(void)
{
    box_t a = {10, 20, 30};                     // by position: the order must match
    box_t b = {.depth = 7, .width = 5};         // by name: any order, the rest is zero
    box_t c = {0}; 

    box_print("a", a);
    box_print("b", b);
    box_print("c", c);

    int squares[5] = {[1] = 1, [3] = 9};        // arrays too: by index
    for(int i = 0; i < 5; i++)
    {
        printf("squares[%d] = %d\n", i, squares[i]);
    }

    return 0;
}