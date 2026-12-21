#ifndef DRIVER_GPIO_H
#define DRIVER_GPIO_H

// what the driver offers to the application
void led_init(void);
void led_on(void);
void led_off(void);
void led_toggle(void);

void button_init(void);
int button_pressed(void);

#endif
