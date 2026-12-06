/**
 * @file JingleBells_Song.h
 *
 * @brief Header File for Jingle Bells
 *
 * This file contains the source code for the Jingle bells song. Each note
 * corresponds to a frequnecy and a duration. 
 *
 *
 * @author Abigale Hawthorn
 */

#ifndef JINGLEBELLS_SONG_H
#define JINGLEBELLS_SONG_H

typedef struct {
    const char *note;
    float duration;
} SongNote;

extern const SongNote jingleBells[];

extern const unsigned int jingleBellsLength;

#endif