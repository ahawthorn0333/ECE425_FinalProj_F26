#include <stdint.h>

#include "TM4C123GH6PM.h"
#include "EduBase_LCD.h"
#include "GPIO.h"
#include "PMOD_ENC.h"
#include "Song_Menu.h"

#include "JingleBells_song.h"
#include "FelizNavidad_song.h"
#include "ctih.h"

#define SONG_COUNT             3U
#define LCD_COLUMNS            16U
#define BUTTON_DEBOUNCE_MS     20U
#define BUTTON_RESTART_HOLD_MS 800U
#define LED_PULSE_MS           80U

#define MODE_MENU    0U
#define MODE_PLAYING 1U
#define MODE_PAUSED  2U

typedef struct
{
    void (*start)(void);
    void (*update)(uint32_t elapsed_ms);
    void (*pause)(void);
    void (*resume)(void);
    void (*stop)(void);
    uint8_t (*is_finished)(void);
    uint16_t (*get_bpm)(void);
} Song_Control;

static const Song_Control song_controls[SONG_COUNT] = {
    {
        Jingle_Bells_Start,
        Jingle_Bells_Update,
        Jingle_Bells_Pause,
        Jingle_Bells_Resume,
        Jingle_Bells_Stop,
        Jingle_Bells_Is_Finished,
        Jingle_Bells_Get_BPM
    },
    {
        Christmas_Time_Start,
        Christmas_Time_Update,
        Christmas_Time_Pause,
        Christmas_Time_Resume,
        Christmas_Time_Stop,
        Christmas_Time_Is_Finished,
        Christmas_Time_Get_BPM
    },
    {
        Feliz_Navidad_Start,
        Feliz_Navidad_Update,
        Feliz_Navidad_Pause,
        Feliz_Navidad_Resume,
        Feliz_Navidad_Stop,
        Feliz_Navidad_Is_Finished,
        Feliz_Navidad_Get_BPM
    }
};

static const char top_line[SONG_COUNT][LCD_COLUMNS + 1U] = {
    "1/3 Jingle Bells",
    "2/3 Christmas",
    "3/3 Feliz"
};

static const char bottom_line[SONG_COUNT][LCD_COLUMNS + 1U] = {
    "",
    "Time is Here",
    "Navidad"
};

/* Encoder and button data are shared with the Timer 0A interrupt. */
static volatile uint8_t encoder_state = 0U;
static volatile uint8_t last_encoder_state = 0U;
static volatile int16_t pending_rotation = 0;
static volatile uint8_t short_press_pending = 0U;
static volatile uint8_t long_press_pending = 0U;
static volatile uint32_t song_elapsed_ms = 0U;
static volatile uint8_t playback_mode = MODE_MENU;

/* Button-debounce state, used only by the Timer 0A interrupt. */
static uint8_t button_raw_previous = 0U;
static uint8_t button_stable = 0U;
static uint8_t button_debounce_count = 0U;
static uint16_t button_hold_ms = 0U;
static uint8_t long_press_sent = 0U;

/* Main-loop playback state. */
static uint8_t selected_song = 0U;
static uint8_t current_song = SONG_COUNT;
static uint32_t beat_period_ms = 0U;
static uint32_t next_beat_ms = 0U;
static uint32_t led_off_ms = 0U;
static uint8_t leds_on = 0U;

static void Song_Menu_Display(uint8_t song_index);
static void Song_Menu_Sample_Button(uint8_t button_high);
static void Song_Menu_Start(uint8_t song_index);
static void Song_Menu_Stop(void);
static void Song_Menu_Restart(void);
static void Song_Menu_Take_Events(
    int16_t *rotation,
    uint8_t *short_press,
    uint8_t *long_press);

static void LCD_Write_Line(uint8_t row, const char *text)
{
    uint8_t column;
    uint8_t end_reached = 0U;

    EduBase_LCD_Set_Cursor(0U, row);

    for (column = 0U; column < LCD_COLUMNS; column++)
    {
        uint8_t character = (uint8_t)' ';

        if (end_reached == 0U)
        {
            character = (uint8_t)text[column];

            if (character == '\0')
            {
                end_reached = 1U;
                character = (uint8_t)' ';
            }
        }

        EduBase_LCD_Send_Data(character);
    }
}

static void Song_Menu_Display(uint8_t song_index)
{
    if (song_index >= SONG_COUNT)
    {
        return;
    }

    EduBase_LCD_Clear_Display();
    LCD_Write_Line(0U, top_line[song_index]);
    LCD_Write_Line(1U, bottom_line[song_index]);
}

static void Song_Menu_Sample_Button(uint8_t button_high)
{
    if (button_high != button_raw_previous)
    {
        button_raw_previous = button_high;
        button_debounce_count = 0U;
    }
    else if (button_debounce_count < BUTTON_DEBOUNCE_MS)
    {
        button_debounce_count++;
    }

    if (button_debounce_count >= BUTTON_DEBOUNCE_MS &&
        button_stable != button_raw_previous)
    {
        button_stable = button_raw_previous;

        if (button_stable != 0U)
        {
            button_hold_ms = 0U;
            long_press_sent = 0U;
        }
        else if (long_press_sent == 0U)
        {
            short_press_pending = 1U;
        }
    }

    if (button_stable != 0U &&
        button_raw_previous != 0U &&
        button_debounce_count >= BUTTON_DEBOUNCE_MS)
    {
        if (button_hold_ms < BUTTON_RESTART_HOLD_MS)
        {
            button_hold_ms++;
        }

        if (button_hold_ms >= BUTTON_RESTART_HOLD_MS &&
            long_press_sent == 0U)
        {
            long_press_pending = 1U;
            long_press_sent = 1U;
        }
    }
}

void Song_Menu_Init(void)
{
    PMOD_ENC_Init();

    encoder_state = PMOD_ENC_Get_State();
    last_encoder_state = encoder_state;

    button_raw_previous =
        (PMOD_ENC_Button_Read(encoder_state) != 0U) ? 1U : 0U;
    button_stable = button_raw_previous;
    button_debounce_count = BUTTON_DEBOUNCE_MS;

    selected_song = 0U;
    current_song = SONG_COUNT;
    playback_mode = MODE_MENU;
    song_elapsed_ms = 0U;

    EduBase_LEDs_Output(EDUBASE_LED_ALL_OFF);
    Song_Menu_Display(selected_song);
}

/* Call this function from the 1 ms Timer 0A callback. */
void Song_Menu_Timer_ISR(void)
{
    int rotation;

    encoder_state = PMOD_ENC_Get_State();

    rotation = PMOD_ENC_Get_Rotation(encoder_state, last_encoder_state);

    if (rotation != 0)
    {
        pending_rotation += (int16_t)rotation;
    }

    Song_Menu_Sample_Button(
        (PMOD_ENC_Button_Read(encoder_state) != 0U) ? 1U : 0U);

    if (playback_mode == MODE_PLAYING)
    {
        song_elapsed_ms++;
    }

    last_encoder_state = encoder_state;
}

static void Song_Menu_Take_Events(
    int16_t *rotation,
    uint8_t *short_press,
    uint8_t *long_press)
{
    uint32_t previous_interrupt_state = __get_PRIMASK();

    __disable_irq();

    *rotation = pending_rotation;
    *short_press = short_press_pending;
    *long_press = long_press_pending;

    pending_rotation = 0;
    short_press_pending = 0U;
    long_press_pending = 0U;

    if (previous_interrupt_state == 0U)
    {
        __enable_irq();
    }
}

static void Song_Menu_Start(uint8_t song_index)
{
    uint16_t bpm;

    if (song_index >= SONG_COUNT)
    {
        return;
    }

    if (current_song < SONG_COUNT)
    {
        song_controls[current_song].stop();
    }

    current_song = song_index;
    selected_song = song_index;
    song_elapsed_ms = 0U;
    next_beat_ms = 0U;
    leds_on = 0U;

    bpm = song_controls[current_song].get_bpm();
    beat_period_ms = (bpm == 0U) ? 0U : (60000U / bpm);

    EduBase_LEDs_Output(EDUBASE_LED_ALL_OFF);

    playback_mode = MODE_PLAYING;
    song_controls[current_song].start();
    song_controls[current_song].update(0U);

    Song_Menu_Display(selected_song);
}

static void Song_Menu_Stop(void)
{
    if (current_song < SONG_COUNT)
    {
        song_controls[current_song].stop();
    }

    current_song = SONG_COUNT;
    playback_mode = MODE_MENU;
    song_elapsed_ms = 0U;
    beat_period_ms = 0U;
    leds_on = 0U;

    EduBase_LEDs_Output(EDUBASE_LED_ALL_OFF);
    Song_Menu_Display(selected_song);
}

static void Song_Menu_Restart(void)
{
    if (current_song < SONG_COUNT)
    {
        Song_Menu_Start(current_song);
    }
    else
    {
        Song_Menu_Start(selected_song);
    }
}

void Song_Menu_Update(void)
{
    int16_t rotation;
    uint8_t short_press;
    uint8_t long_press;
    int new_selection;
    uint32_t now_ms;

    Song_Menu_Take_Events(&rotation, &short_press, &long_press);

    if (rotation != 0)
    {
        new_selection = (int)selected_song + (int)rotation;

        while (new_selection < 0)
        {
            new_selection += (int)SONG_COUNT;
        }

        new_selection %= (int)SONG_COUNT;
        selected_song = (uint8_t)new_selection;

        if (playback_mode != MODE_MENU)
        {
            /* Turning while playing or paused skips to that song. */
            Song_Menu_Start(selected_song);
        }
        else
        {
            Song_Menu_Display(selected_song);
        }
    }

    if (long_press != 0U)
    {
        Song_Menu_Restart();
    }
    else if (short_press != 0U)
    {
        if (playback_mode == MODE_MENU)
        {
            Song_Menu_Start(selected_song);
        }
        else if (playback_mode == MODE_PLAYING)
        {
            song_controls[current_song].pause();
            playback_mode = MODE_PAUSED;
            leds_on = 0U;
            EduBase_LEDs_Output(EDUBASE_LED_ALL_OFF);
        }
        else
        {
            song_controls[current_song].resume();
            playback_mode = MODE_PLAYING;
        }
    }

    if (playback_mode != MODE_PLAYING || current_song >= SONG_COUNT)
    {
        return;
    }

    now_ms = song_elapsed_ms;

    song_controls[current_song].update(now_ms);

    if (song_controls[current_song].is_finished() != 0U)
    {
        Song_Menu_Stop();
        return;
    }

    /* Flash all LEDs once per beat using the selected song's BPM. */
    if (beat_period_ms != 0U && now_ms >= next_beat_ms)
    {
        do
        {
            next_beat_ms += beat_period_ms;
        } while (now_ms >= next_beat_ms);

        EduBase_LEDs_Output(EDUBASE_LED_ALL_ON);
        leds_on = 1U;
        led_off_ms = now_ms + LED_PULSE_MS;
    }

    if (leds_on != 0U && now_ms >= led_off_ms)
    {
        EduBase_LEDs_Output(EDUBASE_LED_ALL_OFF);
        leds_on = 0U;
    }
}