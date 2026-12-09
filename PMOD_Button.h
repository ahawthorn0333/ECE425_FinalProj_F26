#ifndef PMOD_BUTTON_H
#define PMOD_BUTTON_H

#include <stdint.h>

/* Returned event bits: bit 0 = BTN0, bit 1 = BTN1, etc. */
#define PMOD_BUTTON_BTN0_MASK     0x01U
#define PMOD_BUTTON_BTN1_MASK     0x02U
#define PMOD_BUTTON_BTN2_MASK     0x04U
#define PMOD_BUTTON_BTN3_MASK     0x08U

/* Optional action names for your planned button assignments. */
#define PMOD_BUTTON_PLAY_MASK     PMOD_BUTTON_BTN0_MASK
#define PMOD_BUTTON_PAUSE_MASK    PMOD_BUTTON_BTN1_MASK
#define PMOD_BUTTON_NEXT_MASK     PMOD_BUTTON_BTN2_MASK
#define PMOD_BUTTON_RESTART_MASK  PMOD_BUTTON_BTN3_MASK

void PMOD_Button_Init(void);
uint8_t PMOD_Button_Read(void);
uint8_t PMOD_Button_Get_Pressed_Events(void);

#endif