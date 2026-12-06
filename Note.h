#ifndef NOTE_H
#define NOTE_H

typedef struct
{
    int Pitch;        /* Frequency in Hz; use 0 for a rest */
    float Duration;   /* Length in beats, such as 0.5, 1, or 2 */
} Note;

#endif