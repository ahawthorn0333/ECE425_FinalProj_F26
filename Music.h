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

void Play_Note(SongNote note, uint16_t tempo_bpm);
void Play_Song(const SongInfo *song);

#endif