/**
 * @file Music.h
 *
 * @brief Header File for Music
 *
 * This file contains the Song Info struct which allows main
 * to read the song's tempo (in bpm), length (number of notes),
 * and  
 *
 *
 * @author Abigale Hawthorn
 */

#ifndef MUSIC_H
#define MUSIC_H

#include <stdint.h>
#include "Note.h"

typedef struct {
    const SongNote *notes;
    uint32_t song_length;
    uint16_t tempo_bpm;
} SongInfo;

/* Song arrays */
extern const SongNote jingleBells[];
extern const SongNote felizNavidad[];
extern const SongNote christmasTimeIsHere[];

/* Song lengths */
extern const uint32_t jingleBellsLength;
extern const uint32_t felizNavidadLength;
extern const uint32_t christmasTimeIsHereLength;

/* Complete song information */
extern const SongInfo jingleBellsInfo;
extern const SongInfo felizNavidadInfo;
extern const SongInfo christmasTimeIsHereInfo;

#endif