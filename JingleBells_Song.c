/**
 * @file JingleBells_Song.c
 *
 * @brief Source code for Jingle Bells
 *
 * This file contains the source code for the Jingle bells song. Each note
 * corresponds to a frequnecy and a duration. 
 *
 *
 * @author Abigale Hawthorn
 */

#include "JingleBells_song.h"

const SongNote jingleBells[] = {
    {"E4", 1}, {"E4", 1}, {"E4", 2},
		{"E4", 1}, {"E4", 1}, {"E4", 2},
		
    {"E4", 1}, {"G4", 1}, {"C5", 1},
    {"D5", 1}, {"E5", 2}, 

		{"F4", 1},	{"F4", 1}, {"F4", 1}, {"F4", 1},
		
		{"F4", 1}, {"E4", 1}, {"E4", 1},
		
		{"E4", 0.5f}, {"E4", 0.5f},
		{"G4", 1}, {"G4", 1},
		{"F4", 1}, {"D4", 1}, {"C4", 4}
};

const unsigned int jingleBellsLength = 
	sizeof(jingleBells) / sizeof(jingleBells[0]);

