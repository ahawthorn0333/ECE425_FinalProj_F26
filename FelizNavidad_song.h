/**
 * @file FelizNavidad_song.h
 *
 * @brief Header file for Feliz Navidad.
 *
 * Each note contains a note name and duration.
 *
 * @author Sandra Elhachem
 */

#ifndef FELIZNAVIDAD_SONG_H
#define FELIZNAVIDAD_SONG_H

typedef struct
{
    int *note;
    float duration;
} SongNote;

extern const SongNote FelizNavidad[];
extern const unsigned int FelizNavidadLength;

#endif