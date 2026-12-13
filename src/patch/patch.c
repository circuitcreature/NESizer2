/*
  Copyright 2014-2015 Johan Fjeldtvedt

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



  Patch handling

  Handles storing and reading patches to/from memory.
*/


#include "patch/patch.h"
#include "io/memory.h"
#include "parameter/parameter.h"

// First 256 bytes of SRAM not used.
#define PATCH_START 0x100

#define PATCH_SIZE NUM_PARAMETERS

const uint16_t PATCH_MEMORY_END;

/* Static (not on the stack): the memory layer keeps a pointer to the most
   recently used context. */
static struct memory_context ctx;

static inline uint16_t patch_address(uint8_t num)
{
    return PATCH_START + PATCH_SIZE * num;
}

void patch_initialize(uint8_t num)
/* Initializes patch memory by writing initial values to the patch memory */
{
    memory_set_address(&ctx, patch_address(num));

    for (uint8_t i = 0; i < NUM_PARAMETERS; i++) {
        struct parameter data = parameter_get(i);
        memory_write_sequential(&ctx, data.initial_value);
    }
}

void patch_save(uint8_t num)
{
    memory_set_address(&ctx, patch_address(num));

    for (uint8_t i = 0; i < NUM_PARAMETERS; i++) {
        int8_t *target = parameter_target(i);
        memory_write_sequential(&ctx, *target);
    }
}

void patch_load(uint8_t num)
{
    memory_set_address(&ctx, patch_address(num));

    for (uint8_t i = 0; i < NUM_PARAMETERS; i++) {
        int8_t *target = parameter_target(i);
        *target = memory_read_sequential(&ctx);
    }
}

uint8_t patch_pc_limit(int8_t* patch_num, int8_t min, int8_t max, int8_t pc_num)
{
    if (min <= pc_num && pc_num <= max) {
        *patch_num = pc_num;
        return 1;
    }
    return 0;
}
