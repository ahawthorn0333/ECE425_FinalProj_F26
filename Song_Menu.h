#ifndef SONG_MENU_H
#define SONG_MENU_H

#include <stdint.h>

#define SONG_MENU_COUNT 3U

void Song_Menu_Init(void);
void Song_Menu_Display(uint8_t song_index);
void Song_Menu_Play(uint8_t song_index);
void Song_Menu_Tick_1ms(void);
void Song_Menu_Update(void);

#endif