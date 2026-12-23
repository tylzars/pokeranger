#pragma once

#include "types.h"

// Facing modes: how many facing animations a sprite has.
#define FACING_MODE_NONE 0
#define FACING_MODE_EIGHT_WAY 1
#define FACING_MODE_SIX_WAY 2
#define FACING_MODE_FOUR_WAY 3
#define FACING_MODE_FOUR_WAY_FROM_PREV 4
#define FACING_MODE_TWO_WAY 5
#define FACING_MODE_SINGLE 6
s32 GetDirectionAnimIndex(u32 prevIndex, s32 heading, u32 directionMode);
