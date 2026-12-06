#include "PMOD_ENC.h"

/**
 * @brief Configures Port D pins PD0-PD3 as PMOD ENC inputs.
 */
void PMOD_ENC_Init(void)
{
    // Enable the Port D clock.
    SYSCTL->RCGCGPIO |= 0x08;

    // Configure PD0-PD3 as digital GPIO inputs.
    GPIOD->DIR &= ~PMOD_ENC_ALL_PINS_MASK;
    GPIOD->AFSEL &= ~PMOD_ENC_ALL_PINS_MASK;
    GPIOD->AMSEL &= ~PMOD_ENC_ALL_PINS_MASK;
    GPIOD->PCTL &= ~0x0000FFFF;
    GPIOD->DEN |= PMOD_ENC_ALL_PINS_MASK;
}

/**
 * @brief Reads the current state of the four PMOD ENC input pins.
 * @return Pin states from PD0-PD3.
 */
uint8_t PMOD_ENC_Get_State(void)
{
    return (uint8_t)(GPIOD->DATA & PMOD_ENC_ALL_PINS_MASK);
}

/**
 * @brief Determines encoder direction from the current and previous states.
 * @param state Current encoder pin states.
 * @param last_state Previous encoder pin states.
 * @return 1 for clockwise, -1 for counterclockwise, or 0 for no step.
 */
int PMOD_ENC_Get_Rotation(uint8_t state, uint8_t last_state)
{
    // Decode rotation on a rising edge of A; B identifies the direction.
    if ((state & PMOD_ENC_PIN_A_MASK) &&
        !(last_state & PMOD_ENC_PIN_A_MASK))
    {
        return (state & PMOD_ENC_PIN_B_MASK) ? 1 : -1;
    }

    return 0;
}

/**
 * @brief Reads the PMOD ENC push-button bit.
 * @param state Current PMOD ENC pin states.
 * @return Button bit; zero means low and nonzero means high.
 */
uint8_t PMOD_ENC_Button_Read(uint8_t state)
{
    return (uint8_t)(state & PMOD_ENC_BUTTON_MASK);
}

/**
 * @brief Reads the PMOD ENC slide-switch bit.
 * @param state Current PMOD ENC pin states.
 * @return Switch bit; zero means low and nonzero means high.
 */
uint8_t PMOD_ENC_Switch_Read(uint8_t state)
{
    return (uint8_t)(state & PMOD_ENC_SWITCH_MASK);
}