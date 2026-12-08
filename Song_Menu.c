#include <stdint.h>

#include "TM4C123GH6PM.h"
#include "EduBase_LCD.h"
#include "LED.h"
#include "PMOD_ENC.h"
#include "Song_Menu.h"

#define LCD_COLUMNS 16U

static const char top_line[SONG_MENU_COUNT][LCD_COLUMNS + 1U] = {
    "1/3 Jingle Bells",
    "2/3 Christmas",
    "3/3 Feliz"
};

static const char bottom_line[SONG_MENU_COUNT][LCD_COLUMNS + 1U] = {
    "",
    "Time is Here",
    "Navidad"
};

/* The timer callback writes this; the main loop reads and clears it. */
static volatile int16_t pending_rotation = 0;

/* These are accessed from the main loop. */
static uint8_t selected_song = 0U;
static uint8_t display_pending = 0U;

static void Song_Menu_Display(uint8_t song_index)
{
    uint8_t row;
    uint8_t column;

    if (song_index >= SONG_MENU_COUNT)
    {
        return;
    }

    EduBase_LCD_Clear_Display();

    for (row = 0U; row < 2U; row++)
    {
        const char *text = (row == 0U)
            ? top_line[song_index]
            : bottom_line[song_index];
        uint8_t end_reached = 0U;

        EduBase_LCD_Set_Cursor(0U, row);

        for (column = 0U; column < LCD_COLUMNS; column++)
        {
            uint8_t character = (uint8_t)' ';

            if (end_reached == 0U)
            {
                character = (uint8_t)text[column];

                if (character == (uint8_t)'\0')
                {
                    end_reached = 1U;
                    character = (uint8_t)' ';
                }
            }

            EduBase_LCD_Send_Data(character);
        }
    }
}

void Song_Menu_Init(void)
{
    PMOD_ENC_Init();
    LED_Init();

    selected_song = 0U;
    pending_rotation = 0;
    display_pending = 0U;

    Song_Menu_Display(selected_song);
}

/*
 * Call this from the 1 ms Timer 0A task.
 * It reads the rotary encoder and advances the LED pulse timer.
 * It does not read or process the PMOD button.
 */
void Song_Menu_Timer_ISR(void)
{
    static uint8_t last_encoder_state = 0U;
    uint8_t encoder_state;
    int rotation;

    encoder_state = PMOD_ENC_Get_State();

    rotation = PMOD_ENC_Get_Rotation(
        encoder_state,
        last_encoder_state);

    if (rotation > 0 && pending_rotation < 32767)
    {
        pending_rotation++;
    }
    else if (rotation < 0 && pending_rotation > -32767)
    {
        pending_rotation--;
    }

    last_encoder_state = encoder_state;

    /* Ends LED pulses; music code starts them with LED_Ctl(). */
    LED_Tick_1ms();
}

void Song_Menu_Update(void)
{
    int16_t rotation;
    int new_selection;
    uint32_t previous_interrupt_state;

    /* Copy the rotation count safely while the timer interrupt is paused. */
    previous_interrupt_state = __get_PRIMASK();
    __disable_irq();

    rotation = pending_rotation;
    pending_rotation = 0;

    if (previous_interrupt_state == 0U)
    {
        __enable_irq();
    }

    if (rotation != 0)
    {
        new_selection = (int)selected_song + (int)rotation;

        new_selection = ((new_selection % (int)SONG_MENU_COUNT) +
                         (int)SONG_MENU_COUNT) % (int)SONG_MENU_COUNT;

        selected_song = (uint8_t)new_selection;
        display_pending = 1U;
    }

    if (display_pending != 0U)
    {
        display_pending = 0U;
        Song_Menu_Display(selected_song);
    }
}

uint8_t Song_Menu_Get_Selected(void)
{
    return selected_song;
}

uint8_t Song_Menu_Advance(void)
{
    selected_song++;

    if (selected_song >= SONG_MENU_COUNT)
    {
        selected_song = 0U;
    }

    display_pending = 1U;
    return selected_song;
}