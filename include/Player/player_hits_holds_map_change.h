#pragma once

#include "types.h"
#include "Player/player_states_and_movement.h"
#include "Player/player_timers_and_step_effects.h"
#include "Collision/hit_area_find.h"
#include "Collision/shape_refresh_and_pushing.h"
#include "Collision/hit_area_pool.h"
#include "Collision/hit_area_owner_call.h"

struct MapChangeOption {
    /* 00 */ u8 pad_00[0xa];
    /* 0a */ u16 mMapId;
    /* 0c */ const char *mRecordName;
};

struct MapChangeSpawnView {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ MapChangeOption *mOption;
};
