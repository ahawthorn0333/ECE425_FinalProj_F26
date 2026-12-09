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

const SongNote jingleBells[] = {
    /* Verse: Dashing through the snow */
    {G4, 1}, {E4, 1}, {D4, 1}, {C4, 1},
    {G4, 1}, {G4, 1}, {G4, 1}, {G4, 1},

    {E4, 1}, {D4, 1}, {C4, 1},
    {A4, 1}, {A4, 1}, {F4, 1},
    {E4, 1}, {D4, 1}, {B4, 2},

    {G4, 1}, {G4, 1}, {F4, 1}, {D4, 1},
    {E4, 1}, {G4, 1}, {E4, 1}, {D4, 1},
    {C4, 2},

    {G4, 1}, {G4, 1}, {E4, 1}, {D4, 1},
    {C4, 1}, {A4, 1}, {A4, 1}, {A4, 1},
    {F4, 1}, {E4, 1}, {D4, 2},

    {G4, 1}, {G4, 1}, {G4, 1}, {G4, 1},
    {A4, 1}, {G4, 1}, {F4, 1}, {D4, 1},
    {C4, 4},

    {REST, 1},

    /* Chorus: Jingle bells */
    {E4, 1}, {E4, 1}, {E4, 2},
    {E4, 1}, {E4, 1}, {E4, 2},

    {E4, 1}, {G4, 1}, {C5, 1}, {D5, 1},
    {E5, 4},

    {F4, 1}, {F4, 1}, {F4, 1}, {F4, 1},
    {F4, 1}, {E4, 1}, {E4, 1}, {E4, 1},
    {E4, 1},

    {G4, 1}, {G4, 1},
    {F4, 1}, {D4, 1}, {C4, 4},

    /* Repeat chorus */
    {E4, 1}, {E4, 1}, {E4, 2},
    {E4, 1}, {E4, 1}, {E4, 2},

    {E4, 1}, {G4, 1}, {C5, 1}, {D5, 1},
    {E5, 4},

    {F4, 1}, {F4, 1}, {F4, 1}, {F4, 1},
    {F4, 1}, {E4, 1}, {E4, 1}, {E4, 1},
    {E4, 1},

    {G4, 1}, {G4, 1},
    {F4, 1}, {D4, 1}, {C4, 4}
};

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
    
    // First pass
    {E5, 0.5f}, {C5, 0.5f}, {C5, 1.5f}, {A4, 0.5f}, {A4, 3.0f},
    {C5, 0.5f}, {C5, 0.5f}, {C5, 1.5f}, {A4, 0.5f}, {A4, 3.0f},

    {A4, 0.5f}, {F4, 0.5f}, {F4, 1.5f}, {E4, 0.5f},
    {G4, 0.5f}, {E4, 0.5f}, {E4, 1.5f}, {EB4, 0.5f},
    {D4, 0.5f}, {F4, 0.5f}, {D4, 1.0f}, {F4, 0.5f}, {F4, 0.5f},
    {G4, 3.0f},  // First ending

    // Repeat with second ending
    {E5, 0.5f}, {C5, 0.5f}, {C5, 1.5f}, {A4, 0.5f}, {A4, 3.0f},
    {E5, 0.5f}, {C5, 0.5f}, {C5, 1.5f}, {A4, 0.5f}, {A4, 3.0f},

    {A4, 0.5f}, {F4, 0.5f}, {F4, 1.5f}, {E4, 0.5f},
    {G4, 0.5f}, {E4, 0.5f}, {E4, 1.5f}, {EB4, 0.5f},
    {D4, 0.5f}, {F4, 0.5f}, {D4, 1.0f}, {F4, 1.0f},
    {G4, 3.0f},  // Second ending

    // Sleigh bells / beauty
    {C5, 0.5f}, {AB4, 0.5f}, {AB4, 1.5f}, {C5, 0.5f}, {C5, 3.0f},
    {C5, 0.5f}, {AB4, 0.5f}, {AB4, 1.5f}, {C5, 0.5f}, {C5, 3.0f},

    // Yule-tide / joyful memories
    {C5, 0.5f}, {A4, 0.5f}, {A4, 1.5f}, {C5, 0.5f},
    {C5, 1.0f}, {A4, 0.5f}, {A4, 1.5f},

    {A4, 0.5f}, {BB4, 0.5f}, {G4, 1.0f},
    {G4, 0.5f}, {A4, 0.5f}, {A4, 3.0f},

    // Final phrase
    {E5, 0.5f}, {C5, 0.5f}, {C5, 1.5f}, {A4, 0.5f}, {A4, 3.0f}
};

const uint32_t christmasTimeIsHereLength =
    sizeof(christmasTimeIsHere) /
    sizeof(christmasTimeIsHere[0]);

const SongInfo christmasTimeIsHereInfo = {
    christmasTimeIsHere,
    christmasTimeIsHereLength,
    120
};