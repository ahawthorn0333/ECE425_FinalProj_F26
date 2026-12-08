//Source code for Christmas time is here Charlie Brown

#include "ctih.h"

typedef struct
	{ 
		int note; 
		float duration;
	} Note;
	
Note ChristmasTimeIfHere[] = 
	{

    // First pass
    {E5, 0.5f}, {C5, 0.5f}, {C5, 1.5f}, {A4, 0.5f}, {A4, 3.0f},
    {C5, 0.5f}, {C5, 0.5f}, {C5, 1.5f}, {A4, 0.5f}, {A4, 3.0f},

    {A4, 0.5f}, {F4, 0.5f}, {F4, 1.5f}, {E4, 0.5f},
    {G4, 0.5f}, {E4, 0.5f}, {E4, 1.5f}, {Eb4, 0.5f},
    {D4, 0.5f}, {F4, 0.5f}, {D4, 1.0f}, {F4, 0.5f}, {F4, 0.5f},
    {G4, 3.0f},  // First ending

    // Repeat with second ending
    {E5, 0.5f}, {C5, 0.5f}, {C5, 1.5f}, {A4, 0.5f}, {A4, 3.0f},
    {E5, 0.5f}, {C5, 0.5f}, {C5, 1.5f}, {A4, 0.5f}, {A4, 3.0f},

    {A4, 0.5f}, {F4, 0.5f}, {F4, 1.5f}, {E4, 0.5f},
    {G4, 0.5f}, {E4, 0.5f}, {E4, 1.5f}, {Eb4, 0.5f},
    {D4, 0.5f}, {F4, 0.5f}, {D4, 1.0f}, {F4, 1.0f},
    {G4, 3.0f},  // Second ending

    // Sleigh bells / beauty
    {C5, 0.5f}, {Ab4, 0.5f}, {Ab4, 1.5f}, {C5, 0.5f}, {C5, 3.0f},
    {C5, 0.5f}, {Ab4, 0.5f}, {Ab4, 1.5f}, {C5, 0.5f}, {C5, 3.0f},

    // Yule-tide / joyful memories
    {C5, 0.5f}, {A4, 0.5f}, {A4, 1.5f}, {C5, 0.5f},
    {C5, 1.0f}, {A4, 0.5f}, {A4, 1.5f},

    {A4, 0.5f}, {Bb4, 0.5f}, {G4, 1.0f},
    {G4, 0.5f}, {A4, 0.5f}, {A4, 3.0f},

    // Final phrase
    {E5, 0.5f}, {C5, 0.5f}, {C5, 1.5f}, {A4, 0.5f}, {A4, 3.0f}
	};