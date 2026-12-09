/**
 * @file note.h
 *
 * @brief Shared note frequencies and song-note structure
 *
 * This file contains note frequencies used by all songs.
 * 
 * @author Abigale Hawthorn
 */

#ifndef NOTE_H
#define NOTE_H

#include <stdint.h>

/* Fourth octave */
#define C4   262
#define C4S  277
#define D4   294
#define D4S  311
#define E4   330
#define F4   349
#define F4S  370
#define G4   392
#define G4S  415
#define A4   440
#define A4S  466
#define B4   494

/* Enharmonic aliases */
#define EB4  D4S
#define AB4  G4S
#define BB4  A4S

/* Fifth octave */
#define C5   523
#define C5S  554
#define D5   587
#define D5S  622
#define E5   659
#define F5   698
#define F5S  740
#define G5   784
#define G5S  831
#define A5   880
#define A5S  932
#define B5   988

/* Rest */
#define REST 0

typedef struct {
    int Pitch;
    float Duration;
} SongNote;

#endif