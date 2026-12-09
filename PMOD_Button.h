#ifndef PMOD_BUTTON_H
#define PMOD_BUTTON_H

#include <stdint.h>

#define PMOD_BUTTON_PLAY_EVENT     0x01U  /* BTN0 / PE1 */
#define PMOD_BUTTON_PAUSE_EVENT    0x02U  /* BTN1 / PE2 */
#define PMOD_BUTTON_NEXT_EVENT     0x04U  /* BTN2 / PE3 */
#define PMOD_BUTTON_RESTART_EVENT  0x08U  /* BTN3 / PE4 */

void PMOD_Button_Init(void);

/* Returns a bitmask of buttons newly pressed since the last call. */
uint8_t PMOD_Button_Get_Pressed_Events(void);

/* Returns the current state: bit 0=BTN0 through bit 3=BTN3. */
uint8_t PMOD_Button_Read(void);

#endif