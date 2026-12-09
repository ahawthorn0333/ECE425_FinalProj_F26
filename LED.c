#include "LED.h"
#include "GPIO.h"

#define LED_PULSE_MS 80U

static volatile uint16_t led_pulse_remaining_ms = 0U;

void LED_Init(void)
{
    EduBase_LEDs_Init();
    LED_Off();
}

/* Call once whenever the song sequencer reaches a beat. */
void LED_Ctl(uint8_t led_mask)
{
    led_mask &= 0x0FU;

    if (led_mask == 0U)
    {
        LED_Off();
        return;
    }

    EduBase_LEDs_Output(led_mask);
    led_pulse_remaining_ms = LED_PULSE_MS;
}

/* Call from the existing 1 ms Timer 0A callback. */
void LED_Tick_1ms(void)
{
    if (led_pulse_remaining_ms > 0U)
    {
        led_pulse_remaining_ms--;

        if (led_pulse_remaining_ms == 0U)
        {
            EduBase_LEDs_Output(EDUBASE_LED_ALL_OFF);
        }
    }
}

void LED_Off(void)
{
    led_pulse_remaining_ms = 0U;
    EduBase_LEDs_Output(EDUBASE_LED_ALL_OFF);
}