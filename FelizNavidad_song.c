/**
 * @file FelizNavidad.c
 *
 * @brief Source code for Feliz Navidad.
 *
 * @author Sandra Elhachem
 */

#include "FelizNavidad_song.h"

const SongNote FelizNavidad[] =
{
// Feliz Navidad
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

const unsigned int FelizNavidadLength =
    sizeof(FelizNavidad) / sizeof(FelizNavidad[0]);