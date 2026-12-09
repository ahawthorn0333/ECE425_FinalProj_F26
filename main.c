#include <stdint.h>

#include "TM4C123GH6PM.h"
#include "SysTick_Delay.h"
#include "EduBase_LCD.h"
#include "Song_Menu.h"
#include "Timer_0A_Interrupt.h"
#include "PMOD_ENC.h"
#include "PMOD_Button.h"
#include "LED.h"
#include "Speaker_Player.h"
#include "Music.h"

#define BUTTON_DEBOUNCE_MS  20U
#define BEAT_EPSILON        0.001f

typedef struct
{
    uint8_t song_index;
    uint8_t playing;
    uint8_t paused;
    uint8_t led_index;
    uint32_t note_index;
    float note_beats_remaining;
} Playback_State;

static volatile uint8_t pending_button_events = 0U;
static volatile uint8_t pending_knob_click = 0U;

static uint8_t knob_candidate = 0U;
static uint8_t knob_stable = 0U;
static uint8_t knob_debounce_count = 0U;

static const SongInfo * const songs[SONG_MENU_COUNT] = {
    &jingleBellsInfo,
    &christmasTimeIsHereInfo,
    &felizNavidadInfo
};

static const uint8_t note_led_masks[3] = {
    LED0_MASK, LED1_MASK, LED2_MASK
};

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

static void Start_Song(Playback_State *player, uint8_t song_index)
{
    player->song_index = song_index;
    player->note_index = 0U;
    player->note_beats_remaining = 0.0f;
    player->led_index = 0U;
    player->playing = 1U;
    player->paused = 0U;

    Speaker_Output_Off();
    LED_Off();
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

/* Timer 0A samples controls and keeps the LED pulse timer running. */
static void App_Timer_Task(void)
{
    uint8_t encoder_state;
    uint8_t raw_knob_pressed;

    encoder_state = PMOD_ENC_Get_State();
    raw_knob_pressed =
        (PMOD_ENC_Button_Read(encoder_state) == 0U) ? 1U : 0U;

    if (raw_knob_pressed != knob_candidate)
    {
        knob_candidate = raw_knob_pressed;
        knob_debounce_count = 0U;
    }
    else if (knob_debounce_count < BUTTON_DEBOUNCE_MS)
    {
        knob_debounce_count++;
    }

    if ((knob_debounce_count >= BUTTON_DEBOUNCE_MS) &&
        (knob_stable != knob_candidate))
    {
        knob_stable = knob_candidate;

        if (knob_stable != 0U)
        {
            pending_knob_click = 1U;
        }
    }

    Song_Menu_Timer_ISR();
    pending_button_events |= PMOD_Button_Get_Pressed_Events();
}

static void Take_Input_Events(
    uint8_t *knob_click,
    uint8_t *button_events)
{
    uint32_t previous_interrupt_state;

    previous_interrupt_state = __get_PRIMASK();
    __disable_irq();

    *knob_click = pending_knob_click;
    *button_events = pending_button_events;

    pending_knob_click = 0U;
    pending_button_events = 0U;

    if (previous_interrupt_state == 0U)
    {
        __enable_irq();
    }
}

int main(void)
{
    Playback_State player;
    const SongInfo *song;
    SongNote note_piece;

    uint8_t encoder_state;
    uint8_t knob_click;
    uint8_t button_events;
    uint32_t rest_time_ms;
    float chunk_beats;

    player.song_index = 0U;
    player.note_index = 0U;
    player.note_beats_remaining = 0.0f;
    player.led_index = 0U;
    player.playing = 0U;
    player.paused = 0U;

    SysTick_Delay_Init();
    EduBase_LCD_Init();
    Speaker_Init();
    Timer_1A_Interrupt_Init();
    PMOD_Button_Init();

    Song_Menu_Init();

    /* Prime the encoder state so startup isn't counted as a turn. */
    Song_Menu_Timer_ISR();
    Song_Menu_Init();

    encoder_state = PMOD_ENC_Get_State();
    knob_candidate =
        (PMOD_ENC_Button_Read(encoder_state) == 0U) ? 1U : 0U;
    knob_stable = knob_candidate;
    knob_debounce_count = BUTTON_DEBOUNCE_MS;

    Timer_0A_Interrupt_Init(&App_Timer_Task);

    while (1)
    {
        Song_Menu_Update();
        Take_Input_Events(&knob_click, &button_events);

        /* Turning the encoder selects; pressing it plays that selection. */
        if (knob_click != 0U)
        {
            Start_Song(&player, Song_Menu_Get_Selected());
        }

        /* The separate four-button Pmod controls playback, not menu selection. */
        if ((button_events & PMOD_BUTTON_RESTART_MASK) != 0U)
        {
            if ((player.playing == 0U) && (player.paused == 0U))
            {
                Start_Song(&player, Song_Menu_Get_Selected());
            }
            else
            {
                Start_Song(&player, player.song_index);
            }
        }
        else if ((button_events & PMOD_BUTTON_NEXT_MASK) != 0U)
        {
            if ((player.playing != 0U) || (player.paused != 0U))
            {
                uint8_t next_song =
                    (uint8_t)((player.song_index + 1U) % SONG_MENU_COUNT);
                Start_Song(&player, next_song);
            }
        }
        else if ((button_events & PMOD_BUTTON_PAUSE_MASK) != 0U)
        {
            if (player.playing != 0U)
            {
                player.playing = 0U;
                player.paused = 1U;
                Speaker_Output_Off();
                LED_Off();
            }
        }
        else if ((button_events & PMOD_BUTTON_PLAY_MASK) != 0U)
        {
            if (player.paused != 0U)
            {
                player.paused = 0U;
                player.playing = 1U;
            }
            else if (player.playing == 0U)
            {
                Start_Song(&player, Song_Menu_Get_Selected());
            }
        }

        Song_Menu_Update();

        if (player.playing == 0U)
        {
            SysTick_Delay1ms(5U);
            continue;
        }

        song = songs[player.song_index];

        if (player.note_index >= song->song_length)
        {
            player.playing = 0U;
            player.paused = 0U;
            Speaker_Output_Off();
            LED_Off();
            continue;
        }

        /* A new note begins when no beats remain from the previous note. */
        if (player.note_beats_remaining <= BEAT_EPSILON)
        {
            player.note_beats_remaining =
                song->notes[player.note_index].Duration;

            if (player.note_beats_remaining <= BEAT_EPSILON)
            {
                player.note_index++;
                continue;
            }

            if (song->notes[player.note_index].Pitch == REST)
            {
                LED_Off();
            }
            else
            {
                LED_Ctl(note_led_masks[player.led_index]);
                player.led_index++;
                if (player.led_index >= 3U)
                {
                    player.led_index = 0U;
                }
            }
        }

        /* Limit each blocking playback chunk to one beat for button response. */
        chunk_beats = player.note_beats_remaining;
        if (chunk_beats > 1.0f)
        {
            chunk_beats = 1.0f;
        }

        note_piece = song->notes[player.note_index];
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

        player.note_beats_remaining -= chunk_beats;

        if (player.note_beats_remaining <= BEAT_EPSILON)
        {
            player.note_beats_remaining = 0.0f;
            player.note_index++;
        }
    }
}