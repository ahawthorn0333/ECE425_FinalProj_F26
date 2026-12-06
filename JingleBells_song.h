/**
 * @file JingleBells_Song.h
 *
 * @brief Header File for Jingle Bells
 *
 * This file contains the note frequency definitions
 *
 *
 * @author Abigale Hawthorn
 */

#ifndef JINGLEBELLS_SONG_H
#define JINGLEBELLS_SONG_H

#define C4 262
#define D4 294
#define E4 330
#define F4 349
#define G4 392

#define C5 523
#define D5 587
#define E5 659

typedef struct {
    int frequency;
    float duration;
} SongNote;

extern const SongNote jingleBells[];
extern const unsigned int jingleBellsLength;

#endif