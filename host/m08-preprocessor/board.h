#ifndef BOARD_H
#define BOARD_H

// blackpill
#define LED_PORT 'C'
#define LED_PIN 13

typedef struct
{
    char port;
    int pin;
}led_t;

#endif