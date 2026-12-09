#ifndef LED_H
#define LED_H

#include <stdint.h>

#define LED0_MASK  0x01U  /* PB0 */
#define LED1_MASK  0x02U  /* PB1 */
#define LED2_MASK  0x04U  /* PB2 */
#define LED3_MASK  0x08U  /* PB3 */

void LED_Init(void);
void LED_Ctl(uint8_t led_mask);
void LED_Tick_1ms(void);
void LED_Off(void);

#endif