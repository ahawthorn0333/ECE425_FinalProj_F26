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

#define JB_TAP(pitch, beats) \
    { (pitch), (beats) - 0.0625f }, { REST, 0.0625f }
		
const SongNote jingleBells[] = {
    /* Verse */
    {G4, 0.5f}, {E5, 0.5f}, {D5, 0.5f}, {C5, 0.5f},
    JB_TAP(G4, 1.5f), JB_TAP(G4, 0.5f),
    {G4, 0.5f}, {E5, 0.5f}, {D5, 0.5f}, {C5, 0.5f},
    JB_TAP(A4, 2.0f),
    {A4, 0.5f}, {F5, 0.5f}, {E5, 0.5f}, {D5, 0.5f},
    {B4, 1.5f}, {G5, 0.5f},
    {A5, 0.5f}, {G5, 0.5f}, {F5, 0.5f}, {D5, 0.5f},
    {E5, 2.0f},

    {G4, 0.5f}, {E5, 0.5f}, {D5, 0.5f}, {C5, 0.5f},
    JB_TAP(G4, 1.5f), JB_TAP(G4, 0.5f),
    {G4, 0.5f}, {E5, 0.5f}, {D5, 0.5f}, {C5, 0.5f},
    JB_TAP(A4, 1.5f), JB_TAP(A4, 0.5f),
    {A4, 0.5f}, {F5, 0.5f}, {E5, 0.5f}, {D5, 0.5f},
    JB_TAP(G5, 0.5f), JB_TAP(G5, 0.5f), JB_TAP(G5, 0.5f), {G5, 0.5f},
    {A5, 0.5f}, {G5, 0.5f}, {F5, 0.5f}, {D5, 0.5f},
    {C5, 1.0f}, {REST, 1.0f},

    /* Chorus, first ending */
    JB_TAP(E5, 0.5f), JB_TAP(E5, 0.5f), JB_TAP(E5, 1.0f),
    JB_TAP(E5, 0.5f), JB_TAP(E5, 0.5f), JB_TAP(E5, 1.0f),
    {E5, 0.5f}, {G5, 0.5f}, {C5, 0.75f}, {D5, 0.25f},
    {E5, 2.0f},
    JB_TAP(F5, 0.5f), JB_TAP(F5, 0.5f), JB_TAP(F5, 0.75f), JB_TAP(F5, 0.25f),
    {F5, 0.5f}, JB_TAP(E5, 0.5f), JB_TAP(E5, 0.5f),
    JB_TAP(E5, 0.25f), JB_TAP(E5, 0.25f),
    {E5, 0.5f}, JB_TAP(D5, 0.5f), {D5, 0.5f}, {E5, 0.5f},
    {D5, 1.0f}, {G5, 1.0f},

    /* Chorus, second ending */
    JB_TAP(E5, 0.5f), JB_TAP(E5, 0.5f), JB_TAP(E5, 1.0f),
    JB_TAP(E5, 0.5f), JB_TAP(E5, 0.5f), JB_TAP(E5, 1.0f),
    {E5, 0.5f}, {G5, 0.5f}, {C5, 0.75f}, {D5, 0.25f},
    {E5, 2.0f},
    JB_TAP(F5, 0.5f), JB_TAP(F5, 0.5f), JB_TAP(F5, 0.75f), JB_TAP(F5, 0.25f),
    {F5, 0.5f}, JB_TAP(E5, 0.5f), JB_TAP(E5, 0.5f),
    JB_TAP(E5, 0.25f), {E5, 0.25f},
    JB_TAP(G5, 0.5f), {G5, 0.5f}, {F5, 0.5f}, {D5, 0.5f},
    {C5, 2.0f},
};

#undef JB_TAP

const uint32_t jingleBellsLength =
    sizeof(jingleBells) / sizeof(jingleBells[0]);

const SongInfo jingleBellsInfo = {
    jingleBells,
    jingleBellsLength,
    120
};

const SongNote felizNavidad[] = {
    {G4, 1},
		{C5, 1},
		{B4, 0.5f},
		{C5, 0.5f},
		{A4, 0.5f},

		{REST, 2},   // half rest between phrases

		// Feliz Navidad
		{A4, 1},
		{D5, 1},
		{C5, 0.5f},
		{A4, 0.5f},
		{G4, 0.5f},

		{REST, 2},
		
		// Feliz Navidad
		{A4, 1},
		{D5, 1},
		{C5, 0.5f},
		{A4, 0.5f},
		{G4, 0.5f},

    // Prospero ano y felicidad
    {F4, 2},
    {A4, 2},
    {A4, 1},
    {G4, 2},
    {G4, 1},
    {A4, 1},
    {G4, 2},
    {F4, 2},
    {F4, 2},
    {E4, 1},

    // I wanna wish you a merry Christmas
    {E5, 1},
    {E5, 2},
    {E5, 1},
    {E5, 1},
    {D5, 1},
    {C5, 1},
    {C5, 2},
    {A4, 1},

    // From the bottom of my heart
    {D5, 1},
    {C5, 1},
    {B4, 2},
    {B4, 1},
    {C5, 1},
    {D5, 1},
    {D5, 2},
    {E5, 2},
    {D5, 2},
    {C5, 1},

    {REST, 2}
};

const uint32_t felizNavidadLength =
    sizeof(felizNavidad) / sizeof(felizNavidad[0]);

const SongInfo felizNavidadInfo = {
    felizNavidad,
    felizNavidadLength,
    120
};


const SongNote christmasTimeIsHere[] = {
    /* First pass */
    {D5, 0.5f}, {BB4, 0.5f}, {BB4, 1.5f}, {G4, 0.5f}, {G4, 3.0f},
    {BB4, 0.5f}, {BB4, 0.5f}, {BB4, 1.5f}, {G4, 0.5f}, {G4, 3.0f},

    {G4, 0.5f}, {EB4, 0.5f}, {EB4, 1.5f}, {D4, 0.5f},
    {F4, 0.5f}, {D4, 0.5f}, {D4, 1.5f}, {C4S, 0.5f},
    {C4, 0.5f}, {EB4, 0.5f}, {C4, 1.0f}, {EB4, 0.5f}, {EB4, 0.5f},
    {F4, 3.0f},  /* First ending */

    /* Repeat with second ending */
    {D5, 0.5f}, {BB4, 0.5f}, {BB4, 1.5f}, {G4, 0.5f}, {G4, 3.0f},
    {D5, 0.5f}, {BB4, 0.5f}, {BB4, 1.5f}, {G4, 0.5f}, {G4, 3.0f},

    {G4, 0.5f}, {EB4, 0.5f}, {EB4, 1.5f}, {D4, 0.5f},
    {F4, 0.5f}, {D4, 0.5f}, {D4, 1.5f}, {C4S, 0.5f},
    {C4, 0.5f}, {EB4, 0.5f}, {C4, 1.0f}, {EB4, 1.0f},
    {F4, 3.0f},  /* Second ending */

    /* Sleigh bells / beauty */
    {BB4, 0.5f}, {F4S, 0.5f}, {F4S, 1.5f}, {BB4, 0.5f}, {BB4, 3.0f},
    {BB4, 0.5f}, {F4S, 0.5f}, {F4S, 1.5f}, {BB4, 0.5f}, {BB4, 3.0f},

    /* Yule-tide / joyful memories */
    {BB4, 0.5f}, {G4, 0.5f}, {G4, 1.5f}, {BB4, 0.5f},
    {BB4, 1.0f}, {G4, 0.5f}, {G4, 1.5f},

    {G4, 0.5f}, {G4S, 0.5f}, {F4, 1.0f},
    {F4, 0.5f}, {G4, 0.5f}, {G4, 3.0f},

    /* Final phrase */
    {D5, 0.5f}, {BB4, 0.5f}, {BB4, 1.5f}, {G4, 0.5f}, {G4, 3.0f}
};

const uint32_t christmasTimeIsHereLength =
    sizeof(christmasTimeIsHere) /
    sizeof(christmasTimeIsHere[0]);

const SongInfo christmasTimeIsHereInfo = {
    christmasTimeIsHere,
    christmasTimeIsHereLength,
    75
};