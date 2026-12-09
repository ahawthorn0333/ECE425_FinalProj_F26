#ifndef SONG_MENU_H
#define SONG_MENU_H

#include <stdint.h>

#define SONG_MENU_COUNT 3U

/* Call after initializing SysTick and the LCD. */
void Song_Menu_Init(void);

/* Register as the task for the 1 ms Timer 0A callback. */
void Song_Menu_Timer_ISR(void);

/* Call repeatedly from the main loop to update the LCD. */
void Song_Menu_Update(void);

/* Use these from the button handling code in the main loop. */
uint8_t Song_Menu_Get_Selected(void);
uint8_t Song_Menu_Advance(void);

#endif