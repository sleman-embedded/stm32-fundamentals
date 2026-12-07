#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint8_t battery = 35;      /* percent */
    char command = 'b';

    if(battery > 80)
    {
        printf("battery: full\n");
    }
    else if(battery > 20)
    {
        printf("battery: ok\n");
    }else
    {
        printf("battery: low\n");
    }

    switch(command)
    {
        case 'a':
            printf("LED on\n");
            break;
        case 'b':
            printf("LED off\n");
            break;
        default:
            printf("unknown command\n");
            break;
    }

    /* while: count down */
    int count = 3;
    while(count > 0)
    {
        printf("%d... ", count);
        count --;
    }
    printf("go!\n");

    for(int i = 0; i < 10; i++)
    {
        if(i == 3)
        {
            continue;       /* go to the next i */
        }
        if(i == 7)
        {
            break;          /* leave the loop */
        }
        printf("%d ", i);
    }
    printf("\n");

    return 0;
}