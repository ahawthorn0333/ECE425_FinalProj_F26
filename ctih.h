#ifndef CTIH_H
#define CTIH_H

#include <stdint.h>

#define REST 0

#define E5  659
#define C5  523
#define A4  440
#define F4  349
#define E4  330
#define G4  392
#define Eb4 311
#define D4  294
#define Ab4 415
#define Bb4 466

typedef struct 
{
	int note;
	float durtion;
} SongNote;

extern const SongNote ChristmasTimeIsHere[];

extern const unsigned int CristmasTimeIsHereLength;

#endif 