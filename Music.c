/**
 * @file Music.c
 *
 * @brief Source code for 
 *
 * This file contains 
 *
 *
 * @author Abigale Hawthorn
 */

#include "Music.h"
#include "Note.h"

/* Split a beat slot into a sounded note and a short silence. */
#define NOTE_GAP_BEATS 0.0625f
#define NOTE_WITH_GAP(pitch, beats) \
    { (pitch), (beats) - NOTE_GAP_BEATS }, { REST, NOTE_GAP_BEATS }

#define NOTE_COUNT(notes) \
    ((uint32_t)(sizeof(notes) / sizeof((notes)[0])))

const SongNote jingleBells[] = {
    /* Verse */
    {G4, 0.5f}, {E5, 0.5f}, {D5, 0.5f}, {C5, 0.5f},
    NOTE_WITH_GAP(G4, 1.5f), NOTE_WITH_GAP(G4, 0.5f),
    {G4, 0.5f}, {E5, 0.5f}, {D5, 0.5f}, {C5, 0.5f},
    NOTE_WITH_GAP(A4, 2.0f),
    {A4, 0.5f}, {F5, 0.5f}, {E5, 0.5f}, {D5, 0.5f},
    {B4, 1.5f}, {G5, 0.5f},
    {A5, 0.5f}, {G5, 0.5f}, {F5, 0.5f}, {D5, 0.5f},
    {E5, 2.0f},

    {G4, 0.5f}, {E5, 0.5f}, {D5, 0.5f}, {C5, 0.5f},
    NOTE_WITH_GAP(G4, 1.5f), NOTE_WITH_GAP(G4, 0.5f),
    {G4, 0.5f}, {E5, 0.5f}, {D5, 0.5f}, {C5, 0.5f},
    NOTE_WITH_GAP(A4, 1.5f), NOTE_WITH_GAP(A4, 0.5f),
    {A4, 0.5f}, {F5, 0.5f}, {E5, 0.5f}, {D5, 0.5f},
    NOTE_WITH_GAP(G5, 0.5f), NOTE_WITH_GAP(G5, 0.5f),
    NOTE_WITH_GAP(G5, 0.5f), {G5, 0.5f},
    {A5, 0.5f}, {G5, 0.5f}, {F5, 0.5f}, {D5, 0.5f},
    {C5, 1.0f}, {REST, 1.0f},

    /* Chorus, first ending */
    NOTE_WITH_GAP(E5, 0.5f), NOTE_WITH_GAP(E5, 0.5f), NOTE_WITH_GAP(E5, 1.0f),
    NOTE_WITH_GAP(E5, 0.5f), NOTE_WITH_GAP(E5, 0.5f), NOTE_WITH_GAP(E5, 1.0f),
    {E5, 0.5f}, {G5, 0.5f}, {C5, 0.75f}, {D5, 0.25f},
    {E5, 2.0f},
    NOTE_WITH_GAP(F5, 0.5f), NOTE_WITH_GAP(F5, 0.5f),
    NOTE_WITH_GAP(F5, 0.75f), NOTE_WITH_GAP(F5, 0.25f),
    {F5, 0.5f}, NOTE_WITH_GAP(E5, 0.5f), NOTE_WITH_GAP(E5, 0.5f),
    NOTE_WITH_GAP(E5, 0.25f), NOTE_WITH_GAP(E5, 0.25f),
    {E5, 0.5f}, NOTE_WITH_GAP(D5, 0.5f), {D5, 0.5f}, {E5, 0.5f},
    {D5, 1.0f}, {G5, 1.0f},

    /* Chorus, second ending */
    NOTE_WITH_GAP(E5, 0.5f), NOTE_WITH_GAP(E5, 0.5f), NOTE_WITH_GAP(E5, 1.0f),
    NOTE_WITH_GAP(E5, 0.5f), NOTE_WITH_GAP(E5, 0.5f), NOTE_WITH_GAP(E5, 1.0f),
    {E5, 0.5f}, {G5, 0.5f}, {C5, 0.75f}, {D5, 0.25f},
    {E5, 2.0f},
    NOTE_WITH_GAP(F5, 0.5f), NOTE_WITH_GAP(F5, 0.5f),
    NOTE_WITH_GAP(F5, 0.75f), NOTE_WITH_GAP(F5, 0.25f),
    {F5, 0.5f}, NOTE_WITH_GAP(E5, 0.5f), NOTE_WITH_GAP(E5, 0.5f),
    NOTE_WITH_GAP(E5, 0.25f), {E5, 0.25f},
    NOTE_WITH_GAP(G5, 0.5f), {G5, 0.5f}, {F5, 0.5f}, {D5, 0.5f},
    {C5, 2.0f},
};

const uint32_t jingleBellsLength = NOTE_COUNT(jingleBells);

const SongInfo jingleBellsInfo = {
    jingleBells,
    NOTE_COUNT(jingleBells),
    120
};

const SongNote felizNavidad[] = {
    /* First phrase */
    {G4, 0.5f}, {C5, 1.0f}, {B4, 0.5f}, {C5, 0.5f},
    {A4, 3.0f}, {REST, 2.5f},

    /* Second phrase */
    {A4, 0.5f}, {D5, 1.0f}, {C5, 0.5f}, {A4, 0.5f},
    {G4, 3.0f}, {REST, 2.5f},

    /* Third phrase */
    {G4, 0.5f}, {C5, 1.0f}, {B4, 0.5f}, {C5, 0.5f},
    {A4, 1.5f}, {REST, 0.5f},

    /* End of the Spanish section */
    {F4, 0.5f}, NOTE_WITH_GAP(A4, 0.5f), {A4, 0.5f},
    NOTE_WITH_GAP(G4, 0.5f), {G4, 1.0f}, {A4, 0.5f}, {G4, 0.5f},
    NOTE_WITH_GAP(F4, 0.5f), {F4, 0.5f}, {E4, 2.5f}, {REST, 0.5f},

    /* English refrain, first pass */
    NOTE_WITH_GAP(E5, 1.0f), NOTE_WITH_GAP(E5, 0.5f),
    NOTE_WITH_GAP(E5, 0.5f), {E5, 1.0f},
    {D5, 0.5f}, NOTE_WITH_GAP(C5, 1.0f), {C5, 0.5f},
    NOTE_WITH_GAP(A4, 1.5f), {A4, 0.5f}, {REST, 1.0f},

    /* English refrain, lower answer */
    NOTE_WITH_GAP(D5, 1.0f), NOTE_WITH_GAP(D5, 0.5f),
    NOTE_WITH_GAP(D5, 0.5f), {D5, 1.0f},
    {C5, 0.5f}, NOTE_WITH_GAP(A4, 1.0f), {A4, 0.5f},
    NOTE_WITH_GAP(G4, 1.5f), {G4, 0.5f}, {REST, 1.0f},

    /* English refrain, return */
    NOTE_WITH_GAP(E5, 1.0f), NOTE_WITH_GAP(E5, 0.5f),
    NOTE_WITH_GAP(E5, 0.5f), {E5, 1.0f},
    {D5, 0.5f}, NOTE_WITH_GAP(C5, 1.0f), {C5, 0.5f},
    NOTE_WITH_GAP(A4, 1.5f), {A4, 0.5f}, {REST, 1.0f},

    /* Closing phrase */
    {D5, 0.5f}, {C5, 0.5f}, NOTE_WITH_GAP(B4, 0.5f), {B4, 1.5f},
    {C5, 0.5f}, {D5, 0.5f}, {C5, 3.0f}, {REST, 1.0f},
};

const uint32_t felizNavidadLength = NOTE_COUNT(felizNavidad);

const SongInfo felizNavidadInfo = {
    felizNavidad,
    NOTE_COUNT(felizNavidad),
    150
};

const SongNote christmasTimeIsHere[] = {
    /* First pass */
    {E5, 0.5f}, NOTE_WITH_GAP(C5, 0.5f), {C5, 1.5f},
    NOTE_WITH_GAP(A4, 0.5f), {A4, 3.0f},
    {E5, 0.5f}, NOTE_WITH_GAP(C5, 0.5f), {C5, 1.5f},
    NOTE_WITH_GAP(A4, 0.5f), NOTE_WITH_GAP(A4, 3.0f),

    {A4, 0.5f}, NOTE_WITH_GAP(F4, 0.5f), {F4, 1.5f}, {E4, 0.5f},
    {G4, 0.5f}, NOTE_WITH_GAP(E4, 0.5f), {E4, 1.5f}, {EB4, 0.5f},
    {D4, 0.5f}, {F4, 0.5f}, {D4, 1.0f},
    NOTE_WITH_GAP(F4, 0.5f), NOTE_WITH_GAP(F4, 0.5f),
    {F4, 3.0f},

    /* Repeat with second ending */
    {E5, 0.5f}, NOTE_WITH_GAP(C5, 0.5f), {C5, 1.5f},
    NOTE_WITH_GAP(A4, 0.5f), {A4, 3.0f},
    {E5, 0.5f}, NOTE_WITH_GAP(C5, 0.5f), {C5, 1.5f},
    NOTE_WITH_GAP(A4, 0.5f), NOTE_WITH_GAP(A4, 3.0f),

    {A4, 0.5f}, NOTE_WITH_GAP(F4, 0.5f), {F4, 1.5f}, {E4, 0.5f},
    {G4, 0.5f}, NOTE_WITH_GAP(E4, 0.5f), {E4, 1.5f}, {EB4, 0.5f},
    {D4, 0.5f}, {F4, 0.5f}, {D4, 1.0f}, NOTE_WITH_GAP(F4, 1.0f),
    {F4, 3.0f},

    /* Bridge, first half */
    {C5, 0.5f}, NOTE_WITH_GAP(AB4, 0.5f), {AB4, 1.5f},
    NOTE_WITH_GAP(C5, 0.5f), NOTE_WITH_GAP(C5, 3.0f),
    {C5, 0.5f}, NOTE_WITH_GAP(AB4, 0.5f), {AB4, 1.5f},
    NOTE_WITH_GAP(C5, 0.5f), NOTE_WITH_GAP(C5, 3.0f),

    /* Bridge, second half */
    {C5, 0.5f}, NOTE_WITH_GAP(A4, 0.5f), {A4, 1.5f}, NOTE_WITH_GAP(C5, 0.5f),
    {C5, 1.0f}, NOTE_WITH_GAP(A4, 0.5f), NOTE_WITH_GAP(A4, 1.5f),
    {A4, 0.5f}, {BB4, 0.5f}, NOTE_WITH_GAP(G4, 1.0f),
    {G4, 0.5f}, NOTE_WITH_GAP(A4, 0.5f), {A4, 3.0f},

    /* Closing reprise */
    {E5, 0.5f}, NOTE_WITH_GAP(C5, 0.5f), {C5, 1.5f},
    NOTE_WITH_GAP(A4, 0.5f), {A4, 3.0f},
};

const uint32_t christmasTimeIsHereLength = NOTE_COUNT(christmasTimeIsHere);

const SongInfo christmasTimeIsHereInfo = {
    christmasTimeIsHere,
    NOTE_COUNT(christmasTimeIsHere),
    120
};

#undef NOTE_COUNT
#undef NOTE_WITH_GAP
#undef NOTE_GAP_BEATS