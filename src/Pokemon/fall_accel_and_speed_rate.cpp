#include "Pokemon/fall_accel_and_speed_rate.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Save/save_file_mgr_and_key_masks.h"

s32 Pokemon::ComputeFallAccel(s32 value) {
    return (value * -409) >> 12;
}

// Scales a step length by the global speed rate.
s32 Pokemon::ScaleBySpeedRate(s32 speed) {
    return (speed * gGameData->mTuningValues.mSpeedRate) >> 12;
}
