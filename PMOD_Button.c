#include <stdint.h>

#include "TM4C123GH6PM.h"
#include "PMOD_Button.h"

#define PMOD_BUTTON_GPIO_MASK 0x1EU  /* PE1-PE4 */

static uint8_t previous_button_state = 0U;

void PMOD_Button_Init(void)
{
    /* Enable Port E and wait until it is ready. */
    SYSCTL->RCGCGPIO |= 0x10U;

    while ((SYSCTL->PRGPIO & 0x10U) == 0U)
    {
    }

    /* Configure PE1-PE4 as digital GPIO inputs. */
    GPIOE->DIR &= ~PMOD_BUTTON_GPIO_MASK;
    GPIOE->AFSEL &= ~PMOD_BUTTON_GPIO_MASK;
    GPIOE->AMSEL &= ~PMOD_BUTTON_GPIO_MASK;
    GPIOE->PCTL &= ~0x000FFFF0U;
    GPIOE->DEN |= PMOD_BUTTON_GPIO_MASK;

    /* Ignore a button already held during initialization. */
    previous_button_state = PMOD_Button_Read();
}

uint8_t PMOD_Button_Read(void)
{
    /* Shift PE1-PE4 down to bits 0-3. PmodBTN is high when pressed. */
    return (uint8_t)((GPIOE->DATA & PMOD_BUTTON_GPIO_MASK) >> 1U);
}

uint8_t PMOD_Button_Get_Pressed_Events(void)
{
    uint8_t current_state;
    uint8_t newly_pressed;

    current_state = PMOD_Button_Read();
    newly_pressed = (uint8_t)(current_state & (uint8_t)(~previous_button_state));
    previous_button_state = current_state;

    return newly_pressed;
}