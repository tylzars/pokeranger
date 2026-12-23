#pragma once

#include "types.h"
#include "Player/player_states_and_movement.h"
#include "Math/hardware_divide.h"
#include "fixed_divide_and_square_root.h"

void UpdateCharacterTintAndEffects(Character *character);

static inline u16 MultiplyColors(s32 first, s32 second) {
    StartDivide((first & 31) * (second & 31), 31);
    EnumInt greenProduct = (EnumInt) (((first & 0x3e0) >> 5) * ((second & 0x3e0) >> 5));
    s32 red = GetDivideQuotient();
    StartDivide(greenProduct, 31);
    EnumInt blueProduct = (EnumInt) (((first & 0x7c00) >> 10) * ((second & 0x7c00) >> 10));
    s32 green = GetDivideQuotient();
    s32 blue = FX_DivS32(blueProduct, 31);
    return (blue << 10) | (red | green << 5);
}
