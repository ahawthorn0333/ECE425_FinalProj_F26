#ifndef LED_H
#define LED_H

#include <stdint.h>

void LED_Init(void);
void LED_Ctl(void);
void LED_Tick_1ms(void);
void LED_Off(void);

#endif