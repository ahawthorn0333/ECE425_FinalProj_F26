#include <stdint.h>

#include "TM4C123GH6PM.h"
#include "SysTick_Delay.h"
#include "EduBase_LCD.h"
#include "Song_Menu.h"
#include "Timer_0A_Interrupt.h"
#include "PMOD_Button.h"
#include "LED.h"
#include "Speaker_Player.h"
#include "Music.h"

#define BEAT_EPSILON  0.001f

static volatile uint8_t pending_button_events = 0U;

/* Order matches Song_Menu.c: Jingle Bells, Christmas Time, Feliz Navidad. */
static const SongInfo * const songs[SONG_MENU_COUNT] = {
    &jingleBellsInfo,
    &christmasTimeIsHereInfo,
    &felizNavidadInfo
};

/* Timer 0A samples the encoder and buttons and counts down LED pulses. */
static void App_Timer_Task(void)
{
    Song_Menu_Timer_ISR();
    pending_button_events |= PMOD_Button_Get_Pressed_Events();
}

static uint8_t Take_Button_Events(void)
{
    uint8_t events;
    uint32_t previous_interrupt_state;

    previous_interrupt_state = __get_PRIMASK();
    __disable_irq();

    events = pending_button_events;
    pending_button_events = 0U;

    if (previous_interrupt_state == 0U)
    {
        __enable_irq();
    }

    return events;
}

static void Speaker_Output_On(void)
{
    PWM0->SYNC |= 0x08U;
    PWM0->_3_CTL |= 0x01U;
    PWM0->ENABLE |= 0x40U;
}

static void Speaker_Output_Off(void)
{
    PWM0->ENABLE &= ~0x40U;
    PWM0->_3_CTL &= ~0x01U;
}

static uint32_t Beats_To_Milliseconds(float beats, uint16_t bpm)
{
    float milliseconds;

    if (bpm == 0U)
    {
        return 1U;
    }

    milliseconds = (60000.0f * beats) / (float)bpm;

    if (milliseconds < 1.0f)
    {
        return 1U;
    }

    return (uint32_t)(milliseconds + 0.5f);
}

int main(void)
{
    uint8_t active_song = 0U;
    uint8_t playing = 0U;
    uint8_t paused = 0U;
    uint8_t button_events;

    uint32_t note_index = 0U;
    const SongInfo *song;
    SongNote note_piece;

    float note_beats_remaining = 0.0f;
    float beats_until_led = 0.0f;
    float chunk_beats;
    uint32_t rest_time_ms;

    SysTick_Delay_Init();
    EduBase_LCD_Init();
    Speaker_Init();
    Timer_1A_Interrupt_Init();
    PMOD_Button_Init();

    Song_Menu_Init();

    /*
     * Prime the encoder's previous state before Timer 0A starts.
     * The second init clears any false first rotation and shows song 1.
     */
    Song_Menu_Timer_ISR();
    Song_Menu_Init();

    Timer_0A_Interrupt_Init(&App_Timer_Task);

    while (1)
    {
        Song_Menu_Update();
        button_events = Take_Button_Events();

        /* BTN3: restart the current song, or the selected song if stopped. */
        if ((button_events & PMOD_BUTTON_RESTART_MASK) != 0U)
        {
            if ((playing == 0U) && (paused == 0U))
            {
                active_song = Song_Menu_Get_Selected();
            }

            note_index = 0U;
            note_beats_remaining = 0.0f;
            beats_until_led = 0.0f;
            playing = 1U;
            paused = 0U;

            Speaker_Output_Off();
            LED_Off();
        }
        /* BTN2: advance the menu and immediately start that song. */
        else if ((button_events & PMOD_BUTTON_NEXT_MASK) != 0U)
        {
            active_song = Song_Menu_Advance();

            note_index = 0U;
            note_beats_remaining = 0.0f;
            beats_until_led = 0.0f;
            playing = 1U;
            paused = 0U;

            Speaker_Output_Off();
            LED_Off();
        }
        /* BTN1: pause. */
        else if ((button_events & PMOD_BUTTON_PAUSE_MASK) != 0U)
        {
            if (playing != 0U)
            {
                playing = 0U;
                paused = 1U;

                Speaker_Output_Off();
                LED_Off();
            }
        }
        /* BTN0: resume, or start the currently selected song. */
        else if ((button_events & PMOD_BUTTON_PLAY_MASK) != 0U)
        {
            if (paused != 0U)
            {
                paused = 0U;
                playing = 1U;
            }
            else if (playing == 0U)
            {
                active_song = Song_Menu_Get_Selected();
                note_index = 0U;
                note_beats_remaining = 0.0f;
                beats_until_led = 0.0f;
                playing = 1U;
            }
        }

        Song_Menu_Update();

        if (playing == 0U)
        {
            SysTick_Delay1ms(5U);
            continue;
        }

        song = songs[active_song];

        if (note_index >= song->song_length)
        {
            playing = 0U;
            paused = 0U;

            Speaker_Output_Off();
            LED_Off();
            continue;
        }

        if (note_beats_remaining <= BEAT_EPSILON)
        {
            note_beats_remaining = song->notes[note_index].Duration;
        }

        if (note_beats_remaining <= BEAT_EPSILON)
        {
            note_index++;
            continue;
        }

        /* Pulse the LEDs at each beat boundary. */
        if (beats_until_led <= BEAT_EPSILON)
        {
            LED_Ctl();
            beats_until_led = 1.0f;
        }

        /*
         * Split long notes at beat boundaries so the main loop can check
         * button events between chunks.
         */
        chunk_beats = note_beats_remaining;

        if (chunk_beats > beats_until_led)
        {
            chunk_beats = beats_until_led;
        }

        note_piece = song->notes[note_index];
        note_piece.Duration = chunk_beats;

        if (note_piece.Pitch == REST)
        {
            Speaker_Output_Off();

            rest_time_ms =
                Beats_To_Milliseconds(chunk_beats, song->tempo_bpm);
            SysTick_Delay1ms(rest_time_ms);
        }
        else
        {
            Speaker_Output_On();
            Play_Note(note_piece, song->tempo_bpm);
        }

        note_beats_remaining -= chunk_beats;
        beats_until_led -= chunk_beats;

        if (note_beats_remaining <= BEAT_EPSILON)
        {
            note_beats_remaining = 0.0f;
            note_index++;
        }

        if (beats_until_led <= BEAT_EPSILON)
        {
            beats_until_led = 0.0f;
        }
    }
}