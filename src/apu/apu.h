/*
  Copyright 2014-2016 Johan Fjeldtvedt

  This file is part of NESIZER.

  NESIZER is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  NESIZER is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with NESIZER.  If not, see <http://www.gnu.org/licenses/>.



  APU abstraction layer

  Contains abstractions for easily using the 2A03 APU.
*/


#pragma once

#include "sample/sample.h"

/* The channels */

#define CHN_SQ1 0
#define CHN_SQ2 1
#define CHN_TRI 2
#define CHN_NOISE 3
#define CHN_DMC 4

struct square {
    int8_t duty;             // 2-bit integer
    uint8_t volume;
    uint16_t period;

    union sq_vol* vol;
    union sq_sweep* sweep;
    union sq_lo* lo;
    union sq_hi* hi;
};

struct triangle {
    int8_t silenced;          // BOOL
    uint16_t period;

    union tri_linear* linear;
    union tri_lo* lo;
    union tri_hi* hi;
};

struct noise {
    int8_t loop;             // BOOL: Loop mode (pitched noise)
    uint8_t volume : 4;
    uint8_t period : 4;

    union noise_vol* vol;
    union noise_lo* lo;
    union noise_hi* hi;
};

/* DMC sample playback modes (set by MIDI CC) */
#define DMC_MODE_KEYMAP 0     // Each key triggers its own sample (note 36 = sample 0)
#define DMC_MODE_PITCHED 1    // One sample played chromatically across the keyboard

// MIDI note at which a pitched sample plays back at its native rate
#define DMC_ROOT_NOTE 60

/* Playback rate is a 4.12 fixed point step: DMC_STEP_UNITY = native rate */
#define DMC_STEP_BITS 12
#define DMC_STEP_UNITY (1 << DMC_STEP_BITS)
// Upper limit for playback speed (each multiple costs one extra SRAM read per tick)
#define DMC_STEP_MAX (4 * DMC_STEP_UNITY)
#define DMC_STEP_MIN 64

struct dmc {
    int8_t sample_loop;       // BOOL: Wether or not sample is automatically looped
    uint8_t sample_number;
    uint8_t sample_enabled : 1;
    uint8_t data : 7;

    /* Pitch control (CC adjustable, not stored in patches) */
    int8_t pitch_mode;        // DMC_MODE_KEYMAP or DMC_MODE_PITCHED
    int8_t pitched_sample;    // Sample index used in pitched mode
    int8_t transpose;         // Semitones
    int8_t fine;              // Cents
    int8_t pitchbend_range;   // Semitones

    uint8_t level;            // Current $4011 output level
    uint8_t ramp_target;      // Level to reach before playback starts
    uint8_t ramping_in;       // BOOL: ramping toward ramp_target

    uint8_t note;             // MIDI note currently playing
    uint16_t step;            // Playback rate (see DMC_STEP_BITS)
    uint16_t phase;           // Playback position fraction

    struct sample sample;
};

extern struct square sq1, sq2;
extern struct triangle tri;
extern struct noise noise;
extern struct dmc dmc;

/* Functions */

void sq_setup(uint8_t, struct square*);
void sq_update(struct square*);
void tri_setup(void);
void tri_update(void);
void noise_setup(void);
void noise_update(void);
void dmc_setup(void);
void dmc_update(void);
void dmc_update_sample(void);
void dmc_start(uint8_t index);
void apu_refresh_channel(uint8_t);
void apu_refresh_all(void);
void apu_update_channel(uint8_t);
void apu_update_handler(void);
void apu_dmc_update_handler(void);
void apu_setup(void);
