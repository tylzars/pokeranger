#pragma thumb off

#include "Character/character_handle_key.h"
#include "Collision/cell_terrain.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Map/map_access.h"
#include "Character/character_destructors.h"
#include "Character/outline_and_character_defaults.h"
#include "Player/player.h"
#include "Mode/mode_mgr_classes.h"
#include "Save/game_data.h"
#include "Collision/cell_collision_and_radius.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Weather/smoke_starts.h"
#include "Character/control_remove.h"
#include "Collision/hit_area_find.h"
#include "Character/script_control_create.h"
#include "Character/character_script_remove.h"
#include "Player/player_pad.h"
#include "Map/spawn_slot.h"
#include "Player/player_states_and_movement.h"
#include "Sprite/billboard_anim_restart.h"
#include "Character/character_forward_declaration_and_defaults.h"
#include "Character/character_script_set.h"
#include "Sprite/billboard_animator_reset.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Sprite/billboard_position_colors.h"
#include "Input/tp_target_list.h"
#include "Input/tp_target_and_mgr_classes.h"
#include "Graphics/shadow_settings.h"
#include "Sound/sound_mgr.h"
#include "Runtime/array_construct.h"
#include "Math/vector_length_xz.h"
#include "types.h"
#include "Character/turning_and_obj_desc_load.h"
#include "Character/character_move_input.h"
#include "Pokemon/pokemon_data_file_ref.h"
#include "Character/slow_condition_effect_hold.h"
#include "Character/condition4_effect.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Player/player_timers_and_step_effects.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/segment_trail_points.h"
#include "Map/map.h"
#include "Mission/mission_load_and_play_stats.h"
#include "Mission/mission_state.h"
#include "Character/character_talk.h"
#include "Sprite/anim_player.h"
#include "Math/random_below.h"
#include "Runtime/array_cleanup.h"
#include "Player/player_input_and_npc_collision.h"
#include "Character/character_destructors.h"
#include "Sprite/billboard_pool_free.h"
#include "File/cached_data_file_ref_release.h"
#include "Player/player_data.h"
#include "Player/player_state_update.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Math/arc_cosine.h"
#include "Character/character_tint_and_velocity.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "Message/text_printer.h"
#include "Map/map_screen_position.h"
#include "Character/direction_anim_index.h"

static char gPlayerFallObjDescName[] = "fallObjDesc";

static char gPlayerHoverObjDescName[] = "hoverObjDesc";

static char gPlayerRideObjDescName[] = "rideObjDesc";

static char gPlayerCatchObjDescName[] = "catchObjDesc";

static const PlayerMotion gPlayerMotions[31] = {
    {0, 0, 0, 0, 0, {0, 0, 0, 0, 0, 0}, 1, 0},   {1, 2, 0, 14, 1, {1, 0, 0, 2, 1, 0}, 1, 4},
    {2, 0, 0, 0, 1, {1, 0, 0, 2, 1, 0}, 1, 4},   {3, 0, 0, 15, 3, {1, 0, 0, 3, 3, 0}, 3, 4},
    {4, 0, 0, 15, 3, {1, 0, 0, 3, 3, 0}, 3, 4},  {5, 0, 0, 14, 3, {4, 0, 0, 4, 4, 0}, 3, 4},
    {6, 0, 0, 14, 3, {4, 0, 0, 4, 4, 0}, 3, 4},  {7, 0, 0, 14, 3, {1, 0, 0, 3, 3, 0}, 3, 4},
    {8, 0, 0, 15, 3, {6, 0, 0, 6, 6, 0}, 3, 4},  {9, 0, 0, 15, 3, {6, 0, 0, 6, 6, 0}, 3, 4},
    {10, 0, 0, 15, 3, {6, 0, 0, 6, 6, 0}, 3, 4}, {11, 0, 0, 14, 1, {1, 0, 0, 3, 3, 0}, 1, 4},
    {12, 0, 0, 12, 1, {5, 0, 0, 5, 5, 0}, 1, 4}, {13, 0, 0, 1, 1, {5, 0, 0, 5, 5, 0}, 1, 4},
    {14, 0, 0, 14, 1, {5, 0, 0, 5, 5, 0}, 1, 4}, {15, 0, 0, 15, 1, {5, 0, 0, 5, 5, 0}, 3, 4},
    {16, 0, 0, 16, 1, {4, 0, 0, 4, 4, 0}, 3, 4}, {17, 0, 0, 14, 1, {5, 0, 0, 5, 5, 0}, 1, 4},
    {18, 0, 0, 14, 1, {6, 0, 0, 6, 6, 0}, 1, 4}, {19, 0, 0, 0, 0, {6, 0, 0, 6, 6, 0}, 1, 4},
    {20, 0, 0, 14, 1, {6, 0, 0, 6, 6, 0}, 1, 4}, {21, 0, 0, 14, 1, {6, 0, 0, 6, 6, 0}, 1, 4},
    {22, 0, 0, 14, 6, {6, 0, 0, 6, 6, 0}, 1, 4}, {23, 0, 0, 14, 1, {6, 0, 0, 6, 6, 0}, 1, 4},
    {24, 0, 0, 0, 1, {1, 0, 0, 1, 1, 0}, 1, 4},  {25, 0, 0, 0, 3, {1, 0, 0, 1, 1, 0}, 1, 4},
    {26, 0, 0, 0, 3, {4, 0, 0, 4, 4, 0}, 1, 4},  {27, 0, 0, 0, 1, {1, 0, 0, 1, 5, 0}, 1, 4},
    {28, 0, 0, 0, 3, {1, 0, 0, 1, 5, 0}, 1, 4},  {29, 0, 0, 0, 1, {1, 0, 0, 1, 1, 0}, 1, 4},
    {30, 0, 0, 0, 3, {1, 0, 0, 1, 1, 0}, 1, 4},
};

static char gPlayerPoseObjDescName[] = "poseObjDesc";

static char gPlayerStandObjDescName[] = "standObjDesc";

static const ObjDescName gPlayerObjDescNames[31] = {
    {0, gPlayerStandObjDescName},
    {1, gPlayerStandObjDescName},
    {2, "stand2ObjDesc"},
    {3, "walkObjDesc"},
    {4, "runObjDesc"},
    {5, "damageObjDesc"},
    {6, gPlayerFallObjDescName},
    {7, "flyObjDesc"},
    {8, "ladderObjDesc"},
    {9, "ladder_upObjDesc"},
    {10, "ladder_downObjDesc"},
    {11, "landingObjDesc"},
    {12, gPlayerRideObjDescName},
    {13, gPlayerRideObjDescName},
    {14, gPlayerRideObjDescName},
    {15, gPlayerRideObjDescName},
    {16, gPlayerRideObjDescName},
    {17, "sleepObjDesc"},
    {18, gPlayerPoseObjDescName},
    {19, "pose_koObjDesc"},
    {20, "pose2ObjDesc"},
    {21, "encountObjDesc"},
    {22, gPlayerCatchObjDescName},
    {23, gPlayerHoverObjDescName},
    {24, "dodostandObjDesc"},
    {25, "dodowalkObjDesc"},
    {26, "dododamageObjDesc"},
    {27, "dodoriostandObjDesc"},
    {28, "dodoriowalkObjDesc"},
    {29, "laplacestandObjDesc"},
    {30, "laplacewalkObjDesc"},
};

static const PlayerIdCharacter gPlayerIdCharacters[3] = {
    {1, PLAYER_CHARACTER_HERO},
    {2, PLAYER_CHARACTER_HEROINE},
    {0, PLAYER_CHARACTER_HERO},
};

const PlayerStateFlags gPlayerStateFlags[64] = {
    {0, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},  {1, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1}},
    {2, {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1}},  {3, {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1}},
    {4, {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1}},  {5, {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1}},
    {6, {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1}},  {7, {1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 0, 1, 1, 0}},
    {8, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},  {9, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}},
    {10, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}}, {11, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {12, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {13, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {14, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {15, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {16, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}}, {17, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {18, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {19, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {20, {1, 1, 1, 1, 1, 1, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1}}, {21, {0, 1, 1, 1, 1, 1, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1}},
    {22, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}}, {23, {0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {24, {0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {25, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {26, {0, 0, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 1}}, {27, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}},
    {28, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {29, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {30, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}}, {31, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}},
    {32, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {33, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {34, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0}}, {35, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0}},
    {36, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {37, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {38, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}}, {39, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
    {40, {0, 0, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 1, 1}}, {41, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
    {42, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {43, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {44, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {45, {0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {46, {0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {47, {0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
    {48, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {49, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {50, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {51, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1}},
    {52, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {53, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {54, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {55, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {56, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {57, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {58, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {59, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {60, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {61, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {62, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {63, {0, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 0, 0, 1, 1}},
};

static const RideData gRideData[5] = {
    {0, 0, 0, 0},  {1, "pokemon/dodo.dat", 4, 9}, {2, "pokemon/dodorio.dat", 4, 10}, {3, "pokemon/laplace.dat", 4, 10},
    {4, "", 0, 0},
};

static inline void RemoveCharacterFromList(Player *character) {
    if (character->mListHead != NULL) {
        if (character->mPrevCharacter != NULL) {
            character->mPrevCharacter->mNextCharacter = character->mNextCharacter;
        }
        if (character->mNextCharacter != NULL) {
            character->mNextCharacter->mPrevCharacter = character->mPrevCharacter;
        }
        if (character->mListHead->mFirst == character) {
            character->mListHead->mFirst = character->mNextCharacter;
        }
        character->mListHead = NULL;
    }
}

void SetCharacterHeading(Player *character, s32 heading) {
    character->mCharacterHeading = heading;
    if (character->mCharacterFlags & CHARACTER_FLAG_ANIM_UPDATES) {
        character->mAnimator.mAngle = heading;
        character->mAnimator.mIsDirectionSet = 0;
    }
}

void Player::SetRideHeading(s32 heading) {
    if (mCharacterFlags & CHARACTER_FLAG_ANIM_UPDATES) {
        mRideAnimator.mAngle = heading;
        mRideAnimator.mIsDirectionSet = 0;
    }
}

BOOL IsMenuOpenAllowed(Player *character) {
    MapParams *record;
    s32 isBlocked;
    if (character->mAccessMap != NULL) {
        record = character->mAccessMap->mParams;
        if (record != NULL) {
            isBlocked = record->mPlayerActionsDisabled != 0;
        } else {
            isBlocked = 0;
        }
        if (isBlocked != 0) {
            return FALSE;
        }
    }
    EnumInt state = (EnumInt) character->mState;
    return gPlayerStateFlags[state].mFlags[0];
}

BOOL IsTouchAllowed(Player *character) {
    MapParams *record;
    s32 isBlocked;
    if (character->mAccessMap != NULL) {
        record = character->mAccessMap->mParams;
        if (record != NULL) {
            isBlocked = record->mPlayerActionsDisabled != 0;
        } else {
            isBlocked = 0;
        }
        if (isBlocked != 0) {
            return FALSE;
        }
    }
    EnumInt state = (EnumInt) character->mState;
    return gPlayerStateFlags[state].mFlags[1];
}

BOOL IsMemberRecallAllowed(Player *character) {
    MapParams *record;
    if (character->mAccessMap != NULL) {
        record = character->mAccessMap->mParams;
        if ((record != NULL ? record->mPlayerActionsDisabled != 0 : 0) != 0) {
            return FALSE;
        }
    }
    EnumInt state = (EnumInt) character->mState;
    return gPlayerStateFlags[state].mFlags[15];
}

// Using a recall ladder calls the members back.
BOOL IsOnRecallLadder(Player *character) {
    return (character->mCollisionBits & MAP_ATTR_RECALL_LADDER) != 0;
}

s32 Player::GetOccasionalMotion(s32 motion) {
    return gPlayerMotions[motion].mOccasionalMotion;
}

BOOL Player::IsOccasionalMotionAllowed() {
    s32 nextMotion;
    if (mControl != NULL) {
        return FALSE;
    }
    if (mOccasionalMotion != 0) {
        return FALSE;
    }
    nextMotion = GetOccasionalMotion(mMotion);
    if (nextMotion == 0) {
        return FALSE;
    }
    if (nextMotion == mMotion) {
        return FALSE;
    }
    return mObjDescs[nextMotion] != 0;
}

void Player::SetupBodyRadius() {
    mBodyRadius = mCharacterData->mBodyRadius << 9;
}

void Player::SetupProbeRadius() {
    SetRadius(mCharacterData->mProbeRadius << 9);
}

// Loads turn, speed and body size values for the kind of ride, or for being on foot.
void Player::SetupMoveParams() {
    s32 rideKind = mRideKind;
    mCollisionMask.mCollision = 6;
    if (rideKind == PLAYER_RIDE_KIND_DODO) {
        // The table values are in degrees, pixels and seconds; these become per-frame values.
        mBaseTurnPerFrame = (mPlayerParams->mDodoTurnDegrees * RADIANS_FULL_TURN / 0x168) / 0x3c;
        mSpeedEaseLimit = (mPlayerParams->mDodoSpeedEaseLimit << 9) / 0x3c;
        mWalkAccel = (mPlayerParams->mDodoWalkAccel << 9) / 0xe10;
        mWalkDecel = (mPlayerParams->mDodoWalkDecel << 9) / 0xe10;
        mWalkSpeedMax = (mPlayerParams->mDodoWalkSpeedMax << 9) / 0x3c;
        mRunAccel = (mPlayerParams->mDodoRunAccel << 9) / 0xe10;
        mRunDecel = (mPlayerParams->mDodoRunDecel << 9) / 0xe10;
        mRunSpeedMax = (mPlayerParams->mDodoRunSpeedMax << 9) / 0x3c;
        mCollisionMask.mTerrain = 4;
        SetRadius(mPlayerParams->mDodoProbeRadius << 9);
        mBodyRadius = mPlayerParams->mDodoBodyRadius << 9;
    } else if (rideKind == PLAYER_RIDE_KIND_DODORIO) {
        mBaseTurnPerFrame = (mPlayerParams->mDodorioTurnDegrees * RADIANS_FULL_TURN / 0x168) / 0x3c;
        mSpeedEaseLimit = (mPlayerParams->mDodorioSpeedEaseLimit << 9) / 0x3c;
        mWalkAccel = (mPlayerParams->mDodorioWalkAccel << 9) / 0xe10;
        mWalkDecel = (mPlayerParams->mDodorioWalkDecel << 9) / 0xe10;
        mWalkSpeedMax = (mPlayerParams->mDodorioWalkSpeedMax << 9) / 0x3c;
        mRunAccel = (mPlayerParams->mDodorioRunAccel << 9) / 0xe10;
        mRunDecel = (mPlayerParams->mDodorioRunDecel << 9) / 0xe10;
        mRunSpeedMax = (mPlayerParams->mDodorioRunSpeedMax << 9) / 0x3c;
        mCollisionMask.mTerrain = 4;
        SetRadius(mPlayerParams->mDodorioProbeRadius << 9);
        mBodyRadius = mPlayerParams->mDodorioBodyRadius << 9;
    } else if (rideKind == PLAYER_RIDE_KIND_LAPLACE) {
        mBaseTurnPerFrame = (mPlayerParams->mLaplaceTurnDegrees * RADIANS_FULL_TURN / 0x168) / 0x3c;
        mSpeedEaseLimit = (mPlayerParams->mLaplaceSpeedEaseLimit << 9) / 0x3c;
        mWalkAccel = (mPlayerParams->mLaplaceWalkAccel << 9) / 0xe10;
        mWalkDecel = (mPlayerParams->mLaplaceWalkDecel << 9) / 0xe10;
        mWalkSpeedMax = (mPlayerParams->mLaplaceWalkSpeedMax << 9) / 0x3c;
        mRunAccel = (mPlayerParams->mLaplaceRunAccel << 9) / 0xe10;
        mRunDecel = (mPlayerParams->mLaplaceRunDecel << 9) / 0xe10;
        mRunSpeedMax = (mPlayerParams->mLaplaceRunSpeedMax << 9) / 0x3c;
        mCollisionMask.mTerrain = -21;
        SetRadius(mPlayerParams->mLaplaceProbeRadius << 9);
        mBodyRadius = mPlayerParams->mLaplaceBodyRadius << 9;
    } else if (rideKind == PLAYER_RIDE_KIND_SUBMARINE) {
        mBaseTurnPerFrame = 0xd6;
        mSpeedEaseLimit = (mPlayerParams->mRide4SpeedEaseLimit << 9) / 0x3c;
        mWalkAccel = (mPlayerParams->mRide4WalkAccel << 9) / 0xe10;
        mWalkDecel = (mPlayerParams->mRide4WalkDecel << 9) / 0xe10;
        mWalkSpeedMax = (mPlayerParams->mRide4WalkSpeedMax << 9) / 0x3c;
        mRunAccel = (mPlayerParams->mRide4RunAccel << 9) / 0xe10;
        mRunDecel = (mPlayerParams->mRide4RunDecel << 9) / 0xe10;
        mRunSpeedMax = (mPlayerParams->mRide4RunSpeedMax << 9) / 0x3c;
        mCollisionMask.mTerrain = 4;
        SetRadius(mPlayerParams->mRide4ProbeRadius << 9);
        mBodyRadius = mPlayerParams->mRide4BodyRadius << 9;
    } else {
        mBaseTurnPerFrame = (mPlayerParams->mTurnDegrees * RADIANS_FULL_TURN / 0x168) / 0x3c;
        mSpeedEaseLimit = (mPlayerParams->mSpeedEaseLimit << 9) / 0x3c;
        mWalkAccel = (mPlayerParams->mWalkAccel << 9) / 0xe10;
        mWalkDecel = (mPlayerParams->mWalkDecel << 9) / 0xe10;
        mWalkSpeedMax = (mPlayerParams->mWalkSpeedMax << 9) / 0x3c;
        mRunAccel = (mPlayerParams->mRunAccel << 9) / 0xe10;
        mRunDecel = (mPlayerParams->mRunDecel << 9) / 0xe10;
        mRunSpeedMax = (mPlayerParams->mRunSpeedMax << 9) / 0x3c;
        mCollisionMask.mTerrain = 4;
        SetupProbeRadius();
        SetupBodyRadius();
    }
    mTurnPerFrame = mBaseTurnPerFrame;
    // A mission character in the party walks at its own speed and runs at twice that.
    if (mKind == 2 && GetMemberIndex() != 0xff && mPlayerIdOrData != NULL) {
        mWalkSpeedMax = (mPlayerIdOrData->mWalkSpeedMax << 9) / 0x3c;
        mRunSpeedMax = mWalkSpeedMax << 1;
    }
}

inline PlayerPad::~PlayerPad() {}

#pragma thumb on

inline Shadow::Shadow(s32 size) {
    InitShadow(this, size);
}

static inline s32 UsesRide4(Map *map) {
    s32 usesRide4 = 0;
    MapParams *params = map->mParams;
    if (params != NULL && params->mUseRide4 != 0) {
        usesRide4 = 1;
    }
    return usesRide4;
}

// Sets up a player or NPC character from its record: conditions, sprites, touch area and position.
Player::Player(PlayerMemberRecord *spawn, Map *map)
    : Character(map), mListHead(NULL), mNextCharacter(NULL), mPrevCharacter(NULL), mShadow(0), mStateFgmId(0),
      mTerrainEnabled(1), mHitAreaEnabled(0), mCollisionBits(0), mUpdateFrames(0), mFallDisabled(0),
      mSpawnedOnLadder(0), mUpdateHeld(0), mUpdateHoldTimer(0), mHit(0), mPushedByCharacter(0), mToonShaded(0),
      mInvincible(0), mInvincibleTimerPaused(0), mHitDisabled(0), mInvincibleTimer(0), mNoHitTimer(0), mMotion(0),
      mPrevMotion(0), mOccasionalMotion(0), mOccasionalMotionTimer(0) {
    Player *self = this;
    Vec3 scale;
    s32 characterIndex;
    s32 rideKind;
    s32 i;
    u32 halfWidth;
    u32 halfHeight;
    self->mExtraBillboard = NULL;
    self->mColorBlend = 0;
    self->mStateHeld = 0;
    self->mLadderEndPos.x = self->mLadderEndPos.y = self->mLadderEndPos.z = 0;
    self->mLadderCameraOffset.x = self->mLadderCameraOffset.y = self->mLadderCameraOffset.z = 0;
    self->mRideKind = PLAYER_RIDE_KIND_NONE;
    self->mRideHandle.mCharacter = NULL;
    self->mRideDataFile = NULL;
    self->mSurfaceEffect.mEmitter = NULL;
    self->mSurfaceEffect.mSerial = 0;
    self->mCameraLookAtSet = 0;
    if (map != NULL) {
        CharacterList *characterList = &map->mCharacterList;
        if (self->mListHead != NULL) {
            if (self->mPrevCharacter != NULL) {
                self->mPrevCharacter->mNextCharacter = self->mNextCharacter;
            }
            if (self->mNextCharacter != NULL) {
                self->mNextCharacter->mPrevCharacter = self->mPrevCharacter;
            }
            if (self->mListHead->mFirst == self) {
                self->mListHead->mFirst = self->mNextCharacter;
            }
            self->mListHead = NULL;
        }
        self->mNextCharacter = characterList->mFirst;
        self->mPrevCharacter = NULL;
        if (characterList->mFirst != NULL) {
            characterList->mFirst->mPrevCharacter = self;
        }
        characterList->mFirst = self;
        self->mListHead = characterList;
    }
    if (spawn != NULL) {
        self->mPlayerParams = gPlayerData->mPlayerParams;
        self->mKind = spawn->mPlayerKind;
        self->mStatusValues.mSleepStatus = spawn->mStatusValues.mValues[0];
        self->mStatusValues.mConditionFlag20Status = spawn->mStatusValues.mValues[1];
        self->mStatusValues.mConditionFlag80Status = spawn->mStatusValues.mValues[2];
        self->mStatusValues.mCondition4Timer = spawn->mStatusValues.mValues[3];
        self->mStatusValues.mSlowTimer = spawn->mStatusValues.mValues[4];
        self->mStatusValues.mStatusFlags = spawn->mStatusValues.mValues[5];
        characterIndex = PLAYER_CHARACTER_HERO;
        rideKind = spawn->mRideKind;
        if (rideKind == PLAYER_RIDE_KIND_SUBMARINE) {
            rideKind = characterIndex;
        }
        if (self->mKind == 1) {
            self->mPlayerIdOrData = *(NpcParams **) &spawn->mIds;
            self->mPartyIndex = (signed char) spawn->mPlayerIndex;
            self->mRecentPositionCount = 0;
            if (map != NULL && UsesRide4(map)) {
                self->SetupRide(PLAYER_RIDE_KIND_SUBMARINE, FALSE);
                if (self->GetPlayerKind() == 0) {
                    characterIndex = PLAYER_CHARACTER_HERO_ZERO1;
                } else if (self->GetPlayerKind() == 1) {
                    characterIndex = PLAYER_CHARACTER_HEROINE_ZERO1;
                } else {
                    characterIndex = PLAYER_CHARACTER_HERO_ZERO1;
                }
            } else {
                if (spawn->mRideKind == PLAYER_RIDE_KIND_SUBMARINE) {
                    ClearPartyRide(&gGameData->mParties[self->mPartyIndex]);
                }
                for (i = 0; i < 3; i++) {
                    if ((s32) self->mPlayerIdOrData == gPlayerIdCharacters[i].mPlayerId) {
                        characterIndex = gPlayerIdCharacters[i].mCharacterIndex;
                        break;
                    }
                }
            }
            self->mPlayerPad.mPlayerIndex = spawn->mPlayerIndex;
            self->mCharacterFlags |= CHARACTER_FLAG_MAP_TINT0_DISABLED;
            self->mCharacterFlags |= CHARACTER_FLAG_MAP_TINT3_DISABLED;
        } else if (self->mKind == 2) {
            if (gMissionData != NULL) {
                self->mCharacterId = spawn->mIds.mPlayerIdOrDataIndex;
                self->mCharacterIndex = spawn->mIds.mCharacterIndex;
                self->mPartyIndex = spawn->mPlayerIndex;
                NpcParams *npcParams = NULL;
                if (spawn->mIds.mPlayerIdOrDataIndex != -1) {
                    MissionDataView *loadedData = gMissionData->mLoadedData;
                    if (loadedData != NULL) {
                        npcParams = &loadedData->mNpcParams[spawn->mIds.mPlayerIdOrDataIndex];
                    }
                }
                self->mPlayerIdOrData = npcParams;
                self->mRecallTimer = MEMBER_RECALL_DELAY_FRAMES;
                self->mPassingWalls = 0;
                self->mBlockedFrames = 0;
                self->mWallPassTimer = 0;
                if (self->mPlayerIdOrData != NULL) {
                    self->mPaletteRow = self->mPlayerIdOrData->mPaletteRow;
                }
                self->mSpawnId = spawn->mIds.mSpawnId;
                // A member that is one of the mission's NPCs also gets that NPC's script.
                if (spawn->mIds.mSpawnId >= 0x1000) {
                    s32 npcIndex = spawn->mIds.mSpawnId - 0x1000;
                    s32 scriptId = 0;
                    MissionDataView *loadedData = gMissionData->mLoadedData;
                    CharacterSpawn *npcList = (loadedData != NULL) ? loadedData->mNpcList : NULL;
                    if (npcList != NULL) {
                        if (npcList->mX != 0 && npcList->mZ != 0) {
                            scriptId = npcList[npcIndex].mScriptId;
                        } else {
                            scriptId = ((PlayerSpawn *) npcList)[npcIndex].mScriptId;
                        }
                    }
                    if (scriptId != 0) {
                        SetCharacterScript(gCharacterMgr, self, scriptId);
                    }
                }
                self->mWalkDecel = 0x58e;
                self->mRunDecel = 0x58e;
                if (self->mPlayerIdOrData != NULL) {
                    characterIndex = self->mPlayerIdOrData->mCharacterIndex;
                } else {
                    characterIndex = self->mCharacterIndex;
                }
            } else {
                characterIndex = PLAYER_CHARACTER_HERO;
                self->mCharacterId = -1;
                self->mPlayerIdOrData = NULL;
            }
        }
        self->mCharacterData = gPlayerData->mCharacterTable + characterIndex;
        if (self->mCharacterData->mDrawsPartsReversed != 0) {
            self->mDrawFlags |= BILLBOARD_FLAG_REVERSE_PARTS;
        } else {
            self->mDrawFlags &= ~BILLBOARD_FLAG_REVERSE_PARTS;
        }
        if (self->mCharacterData->mDirectionModeIndex == 0) {
            self->mFacingMode = FACING_MODE_EIGHT_WAY;
        } else if (self->mCharacterData->mDirectionModeIndex == 1) {
            self->mFacingMode = FACING_MODE_FOUR_WAY;
        } else if (self->mCharacterData->mDirectionModeIndex == 2) {
            self->mFacingMode = FACING_MODE_FOUR_WAY_FROM_PREV;
        } else if (self->mCharacterData->mDirectionModeIndex == 3) {
            self->mFacingMode = FACING_MODE_SIX_WAY;
        } else if (self->mCharacterData->mDirectionModeIndex == 4) {
            self->mFacingMode = FACING_MODE_SIX_WAY;
        }
        const char *path = self->mCharacterData->mPath;
        // On all but a few maps the hero and heroine load the sprites without a ride.
        if (map != NULL && map->mMapId != MAP_HARBOR_A && map->mMapId != MAP_SOUTH_A && map->mMapId != MAP_SEA_A &&
            map->mMapId != MAP_SEA_B && map->mMapId != MAP_SEA_C && map->mMapId != MAP_SEA_A2 &&
            map->mMapId != MAP_WEST_A && map->mMapId != MAP_GRASS_B) {
            if (characterIndex == PLAYER_CHARACTER_HERO) {
                path = "player/hero_noride";
            } else if (characterIndex == PLAYER_CHARACTER_HEROINE) {
                path = "player/heroine_noride";
            }
        }
        LoadBillboardObjDescs((CachedDataFileRef *) &self->mDataFileRef, this, path, gPlayerObjDescNames, 31,
                              self->mObjDescs, 1);
        Billboard *billboard = this;
        ResetBillboardAnimator(&self->mAnimator);
        self->mAnimator.mBillboard = billboard;
        self->mAnimator.mDataTable = self->mObjDescs;
        SetVec(&scale, 0x10000, 0x10000, 0x1000);
        self->mScale.x = scale.x;
        self->mScale.y = scale.y;
        self->mScale.z = scale.z;
        SetZSortPolygonAttr(*self, 0, 0, 3, 21, 30, 0);
        if (rideKind != PLAYER_RIDE_KIND_NONE) {
            self->SetupRide(rideKind, FALSE);
        }
        self->mCharacterFlags |= CHARACTER_FLAG_IN_PLAY;
        TPTarget &base = *self;
        base.SetTouchOwner(self);
        self->mTouchPriority = 4;
        if (self->mKind == 1) {
            SetTouchListed(*self, FALSE);
            self->mTouchFlags &= ~TOUCH_TARGET_FLAG_TOUCHABLE;
        } else if (self->mCharacterData->mTouchShapeKind == TOUCH_KIND_NONE) {
            SetTouchListed(*self, FALSE);
            self->mTouchFlags &= ~TOUCH_TARGET_FLAG_TOUCHABLE;
        } else if (self->mCharacterData->mTouchShapeKind == TOUCH_KIND_ROUND) {
            SetTouchListed(*self, TRUE);
            self->mTouchFlags |= TOUCH_TARGET_FLAG_TOUCHABLE;
            halfWidth = (u32) self->mCharacterData->mTouchWidth >> 1;
            self->mTouchShape = TOUCH_SHAPE_ROUND;
            self->mTouchExtent = halfWidth;
        } else if (self->mCharacterData->mTouchShapeKind == TOUCH_KIND_RECT) {
            SetTouchListed(*self, TRUE);
            self->mTouchFlags |= TOUCH_TARGET_FLAG_TOUCHABLE;
            halfHeight = (u32) self->mCharacterData->mTouchHeight >> 1;
            halfWidth = (u32) self->mCharacterData->mTouchWidth >> 1;
            self->mTouchShape = TOUCH_SHAPE_RECT;
            self->mTouchExtentX = halfWidth;
            self->mTouchExtentY = halfHeight;
        }
        self->mPushGravity = 0;
        self->mVerticalVelocity = 0;
        self->ClearVelocity();
        self->mPushVelocityX = self->mPushVelocityY = self->mPushVelocityZ = 0;
        self->mDrawOffsetX = self->mDrawOffsetY = self->mDrawOffsetZ = 0;
        SetCharacterHeading(self, spawn->mHeading);
        Vec3 position = spawn->mPosition.mVec;
        self->SetPosition(&position);
        self->mPrevPos.x = position.x;
        self->mPrevPos.y = position.y;
        self->mPrevPos.z = position.z;
        SetBillboardPosition(*self, position);
        self->mCharacterSpeed = 0;
        self->mTurnPerFrame = self->mBaseTurnPerFrame;
        Vec3 bodyOffset;
        SetVec(&bodyOffset, 0, 0, -(self->mCharacterData->mBodyOffsetZ << 9));
        self->mBodyOffsetX = bodyOffset.x;
        self->mBodyOffsetY = bodyOffset.y;
        self->mBodyOffsetZ = bodyOffset.z;
        self->SetupBodyRadius();
        if (self->mKind == 1) {
            self->mKindBits = 1;
            self->mFlags |= COLLISION_FLAG_ENABLED;
        } else {
            self->mKindBits = 2;
            self->mFlags &= ~COLLISION_FLAG_ENABLED;
        }
        self->mCollisionPush.x = self->mCollisionPush.y = self->mCollisionPush.z = 0;
        self->SetupProbeRadius();
        self->mMoveSpeed = 0;
        self->mMoveSpeedEasing = 0;
        if (self->mKind == 2) {
            self->mCollisionMask.mCollision |= 0x40;
        }
        SetShadowSize(&self->mShadow, self->mCharacterData->mShadowSize << 9);
        self->SetupMoveParams();
        self->EnterRestState();
        if (self->mStatusValues.mSlowTimer != 0) {
            SetCondition8EffectHold(self, 1);
        }
        if (self->mStatusValues.mConditionFlag20Status != 0) {
            self->SetConditionFlag20(1);
        }
        if (self->mStatusValues.mConditionFlag80Status != 0) {
            self->SetConditionFlag80(1);
        }
        if (self->mStatusValues.mCondition4Timer != 0) {
            SetCondition4Effect(self, 1);
            self->SetRandomInputRotation();
        }
        if ((self->mStatusValues.mStatusFlags & PLAYER_STATUS_FLAG_HOVERING) > 0) {
            self->StartHover(0);
        }
        if (self->mKind == 2) {
            self->mCharacterFlags |= 0x80000;
        }
        self->mSpawnedOnLadder =
            (GetProbeNonFlowCollisionAt(*self, self->GetPosition()) & (MAP_ATTR_LADDER | MAP_ATTR_RECALL_LADDER)) ? 1
                                                                                                                  : 0;
        self->UpdateAnim();
    }
}

#pragma thumb off

Player::~Player() {
    Player *player = this;
    s32 i;
    if (player->mListHead != NULL) {
        RemoveCharacterFromList(player);
    }
    for (i = 0; i < 2; i++) {
        player->mFgmHandles[i].Stop(0);
    }
    if (player->mRideDataFile != NULL) {
        ReleaseDataFileRef(player->mRideDataFile);
        player->mRideDataFile = NULL;
    }
    if (player->mExtraBillboard != NULL) {
        FreeBillboard(gBillboardPool, player->mExtraBillboard);
    }
}

void IgnorePlayerHeldInput(Player *character) {
    character->mPlayerPad.mIgnoresHeldDirections = 1;
    character->mPlayerPad.mHeldInputIgnored = character->mPlayerPad.mIgnoresHeldDirections;
    character->mPlayerPad.mPrevHeldKeys = 0;
}

void KeepPlayerHeldInput(Player *character) {
    character->mPlayerPad.mKeepHeldInput = 1;
}

s32 Player::GetPlayerKind() {
    s32 entryIndex;
    NpcParams *entry;
    if (mKind == 1) {
        return gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mPlayerKind;
    } else if (mKind == 2) {
        entryIndex = GetCharacterId();
        if (entryIndex < 0) {
            return 2;
        }
        if (gMissionData->mLoadedData != NULL) {
            entry = &gMissionData->mLoadedData->mNpcParams[entryIndex];
        } else {
            entry = NULL;
        }
        if (entry != NULL) {
            return entry->mPlayerKind;
        }
        return 2;
    }
    return 2;
}

void Player::SetMemberIndex(s32 memberIndex) {
    mMemberIndex = memberIndex;
    if (memberIndex == 255) {
        mCharacterFlags = mCharacterFlags & ~CHARACTER_FLAG_MAP_TINT0_DISABLED;
        mCharacterFlags = mCharacterFlags & ~CHARACTER_FLAG_MAP_TINT3_DISABLED;
    } else {
        mCharacterFlags = mCharacterFlags | CHARACTER_FLAG_MAP_TINT0_DISABLED;
        mCharacterFlags = mCharacterFlags | CHARACTER_FLAG_MAP_TINT3_DISABLED;
    }
}

BOOL ShouldSkipUpdate(Player *character) {
    if (character->mState == PLAYER_STATE_LAUNCH) {
        return FALSE;
    }
    if (character->mState == 36) {
        return FALSE;
    }
    if (character->mCharacterFlags & (CHARACTER_FLAG_NEAR_VIEW | CHARACTER_FLAG_ALWAYS_UPDATE)) {
        return FALSE;
    }
    if (character->mControl != NULL) {
        if (character->IsControlDone() == FALSE) {
            return FALSE;
        }
    }
    if (character->mScriptThread != NULL || character->mScriptControl != NULL) {
        return FALSE;
    }
    return character->GetMemberIndex() == 255;
}

void Player::SetPosition(Vec3 *position) {
    mPos.x = position->x;
    mPos.y = position->y;
    mPos.z = position->z;
    if (mState > 33) {
        EnterRestState();
    }
}

// Switches the player and any ride to the pictures of a motion; TRUE when the player's was set.
BOOL Player::ApplyMotion(s32 motion) {
    s32 applied;
    s32 descIndex;
    ObjDescEntry *objDesc;
    s32 rideDescIndex;
    applied = 0;
    descIndex = gPlayerMotions[motion].mDescIndex;
    if (mRideKind != PLAYER_RIDE_KIND_NONE) {
        descIndex = gPlayerMotions[motion].mRidingDescIndex;
    }
    // These three have their own version for each ride.
    if (descIndex == 14) {
        switch (mRideKind) {
            case PLAYER_RIDE_KIND_DODO:
                descIndex = 24;
                break;
            case PLAYER_RIDE_KIND_DODORIO:
                descIndex = 27;
                break;
            case PLAYER_RIDE_KIND_LAPLACE:
                descIndex = 29;
                break;
            default:
                descIndex = 1;
                break;
        }
    } else if (descIndex == 15) {
        switch (mRideKind) {
            case PLAYER_RIDE_KIND_DODO:
                descIndex = 25;
                break;
            case PLAYER_RIDE_KIND_DODORIO:
                descIndex = 28;
                break;
            case PLAYER_RIDE_KIND_LAPLACE:
                descIndex = 30;
                break;
            default:
                descIndex = 3;
                break;
        }
    } else if (descIndex == 16) {
        switch (mRideKind) {
            case PLAYER_RIDE_KIND_DODO:
                descIndex = 26;
                break;
            case PLAYER_RIDE_KIND_DODORIO:
                descIndex = 27;
                break;
            case PLAYER_RIDE_KIND_LAPLACE:
                descIndex = 29;
                break;
            default:
                descIndex = 3;
                break;
        }
    }
    objDesc = mObjDescs[descIndex];
    // A missing picture falls back to another motion.
    if (objDesc == NULL && descIndex != gPlayerMotions[motion].mFallbackMotion) {
        applied = ApplyMotion(gPlayerMotions[motion].mFallbackMotion);
    } else {
        if (objDesc != NULL) {
            if (mAnimator.mDirectionMode !=
                gPlayerMotions[descIndex].mDirectionModes[mCharacterData->mDirectionModeIndex]) {
                mAnimator.mDirectionMode =
                    gPlayerMotions[descIndex].mDirectionModes[mCharacterData->mDirectionModeIndex];
                mAnimator.mIsDirectionSet = 0;
            }
            mFacingMode = gPlayerMotions[descIndex].mDirectionModes[mCharacterData->mDirectionModeIndex];
            if (mAnimator.mBillboard != NULL && mAnimator.mDataTable[descIndex] != 0) {
                SetBillboardDataAndRestart(*mAnimator.mBillboard, mAnimator.mDataTable[descIndex]);
                mAnimator.mAnimId = descIndex;
                mAnimator.mPrevFrameIndex = -1;
                mAnimator.mFrameIndex = 0;
                mAnimator.mFrameFraction = 0;
                UpdateBillboardDirection(&mAnimator);
            }
            applied = 1;
        }
        // The Pokemon being ridden changes with the player.
        if (mRideKind != PLAYER_RIDE_KIND_NONE && mRideAnimator.mBillboard != 0) {
            rideDescIndex = gPlayerMotions[motion].mRidePokemonDescIndex;
            if (mRideAnimator.mDirectionMode != gPlayerMotions[rideDescIndex].mRidePokemonDirectionMode) {
                mRideAnimator.mDirectionMode = gPlayerMotions[rideDescIndex].mRidePokemonDirectionMode;
                mRideAnimator.mIsDirectionSet = 0;
            }
            if (mRideAnimator.mBillboard != 0 && mRideAnimator.mDataTable[rideDescIndex] != 0) {
                SetBillboardDataAndRestart(*mRideAnimator.mBillboard, mRideAnimator.mDataTable[rideDescIndex]);
                mRideAnimator.mAnimId = rideDescIndex;
                mRideAnimator.mPrevFrameIndex = -1;
                mRideAnimator.mFrameIndex = 0;
                mRideAnimator.mFrameFraction = 0;
                UpdateBillboardDirection(&mRideAnimator);
            }
        }
    }
    return applied;
}

void Player::SetMotion(s32 motion) {
    if (mMotion != motion) {
        if (ApplyMotion(motion) != FALSE) {
            ResetOccasionalMotionTimer(motion);
        }
        mMotion = motion;
    }
}

void Player::ResetOccasionalMotionTimer(s32 motion) {
    if (GetOccasionalMotion(motion) == 0) {
        mOccasionalMotionTimer = 0;
    } else {
        mOccasionalMotionTimer = mPlayerParams->mOccasionalMotionDelayMin +
                                 RandomBelow(&gMapMgr->mRandom, mPlayerParams->mOccasionalMotionDelayMax -
                                                                    mPlayerParams->mOccasionalMotionDelayMin);
    }
    mOccasionalMotion = 0;
}

void Player::UpdateOccasionalMotion() {
    s32 occasionalMotion;
    if (mOccasionalMotion != 0) {
        if (mAnim.IsAnimEnding(mData) != FALSE) {
            ApplyMotion(mMotion);
            ResetOccasionalMotionTimer(mMotion);
        }
    } else if (mOccasionalMotionTimer != 0) {
        if (IsOccasionalMotionAllowed() != FALSE) {
            mOccasionalMotionTimer = mOccasionalMotionTimer - 1;
            if (mOccasionalMotionTimer == 0) {
                occasionalMotion = GetOccasionalMotion(mMotion);
                if (ApplyMotion(occasionalMotion) != FALSE) {
                    mOccasionalMotion = occasionalMotion;
                }
            }
        }
    }
}

void Player::SetAnimUpdatesEnabled(BOOL enabled) {
    if (enabled == ((mCharacterFlags & CHARACTER_FLAG_ANIM_UPDATES) != 0)) {
        return;
    }
    if (enabled != 0) {
        mCharacterFlags = mCharacterFlags | CHARACTER_FLAG_ANIM_UPDATES;
    } else {
        mCharacterFlags = mCharacterFlags & ~CHARACTER_FLAG_ANIM_UPDATES;
    }
    if (enabled != 0) {
        SetCharacterHeading(this, mSavedHeading);
        if (mRideKind != PLAYER_RIDE_KIND_NONE && mRideAnimator.mBillboard != 0) {
            SetRideHeading(mSavedHeading);
        }
    } else {
        mSavedHeading = GetHeading();
    }
}

// Stores the distance up the screen to the first collision cell, plus a margin, as the rise offset.
void Player::SetupRiseOffset() {
    Vec3 probe = *GetPosition();
    s32 i;
    for (i = 0; i < 96; i++) {
        Vec3 *position = GetPosition();
        probe.x = position->x;
        probe.y = position->y;
        probe.z = position->z;
        probe.z = probe.z - (i << 9);
        if (GetProbeNonFlowCollisionBitsAt(*this, &probe, MAP_ATTRS_BLOCKED) != 0) {
            break;
        }
    }
    probe.z = probe.z - 0x800;
    mRiseOffset = GetPosition()->z - probe.z;
}

// Finds a spot past the blocked cells along Z and puts the player in the air above it to fall there.
BOOL Player::SetupFallPastCells() {
    Vec3 startPosition = *GetPosition();
    Vec3 unusedOffset;
    Vec3 landingSpot;
    Vec3 probeSpot;
    MapColl probe;
    s32 i;
    s32 j;
    SetVec(&unusedOffset, 0, 0, 0x400);
    Vec3 *position = GetPosition();
    landingSpot.x = position->x;
    landingSpot.y = position->y;
    landingSpot.z = position->z;
    probeSpot.z = landingSpot.z;
    probeSpot.x = landingSpot.x;
    probeSpot.y = landingSpot.y;
    probeSpot.z = landingSpot.z + 0x1000;
    for (i = 0; i < 72; i++) {
        if (GetProbeNonFlowCollisionBitsAt(*this, &probeSpot,
                                           (MAP_ATTRS_BLOCKED | MAP_ATTR_LADDER | MAP_ATTR_JUMP_DOWN | MAP_ATTR_FALL |
                                            MAP_ATTR_RECALL_LADDER)) == 0) {
            break;
        }
        CopyVec(&landingSpot, &probeSpot);
        probeSpot.z = probeSpot.z + 0x1000;
    }
    if (i == 72) {
        mLandingPos.x = startPosition.x;
        mLandingPos.y = startPosition.y;
        mLandingPos.z = startPosition.z;
        return FALSE;
    }
    probe = *this;
    probe.mUnroundedRadius = probe.mUnroundedRadius + 0x400;
    probe.mRadius = AdjustProbeRadius(probe, probe.mUnroundedRadius);
    probe.mCollisionMask.mCollision = 246;
    for (j = 0; j < 20; j++) {
        if (IsProbeAreaFree(probe, &landingSpot) != FALSE) {
            break;
        }
        landingSpot.z = landingSpot.z + 0x200;
    }
    mLandingPos.x = landingSpot.x;
    mLandingPos.y = landingSpot.y;
    mLandingPos.z = landingSpot.z;
    // Height grows by the distance moved, so the player is drawn where it was.
    landingSpot.y = startPosition.y + (mLandingPos.z - startPosition.z);
    mPos.x = landingSpot.x;
    mPos.y = landingSpot.y;
    mPos.z = landingSpot.z;
    mJumpGravity = (mPlayerParams->mKnockbackGravity << 9) / 3600;
    return TRUE;
}

BOOL Player::StartFallPastCells() {
    s32 isSetUp = SetupFallPastCells();
    SetCharacterTurnEnabled(this, 0);
    return isSetUp;
}

// Looks for a free landing spot and sets the jump's speed, gravity and length; FALSE when none.
BOOL Player::SetupJump(s32 cellsX, s32 cellsZ, s32 jumpKind) {
    mJumpKind = jumpKind;
    s32 stepX = (cellsX << 12) / 2;
    s32 stepZ = (cellsZ << 12) / 2;
    Vec3 step;
    SetVec(&step, stepX, 0, stepZ);
    Vec3 *position = GetPosition();
    mJumpStart.x = position->x;
    mJumpStart.y = position->y;
    mJumpStart.z = position->z;
    Vec3 target;
    Vec3 spot;
    target.x = mJumpStart.x;
    target.y = mJumpStart.y;
    target.z = mJumpStart.z;
    target.x += (cellsX * mPlayerParams->mJumpData[mJumpKind].mDistanceCells) << 12;
    target.z += (cellsZ * mPlayerParams->mJumpData[mJumpKind].mDistanceCells) << 12;
    spot.x = spot.y = spot.z = 0;
    s32 i;
    // Each try also looks at two spots shifted along Z, then moves on by half a cell.
    for (i = 0; i < 24; i++) {
        CopyVec(&spot, &target);
        if (IsProbeAreaFree(*this, &spot) != FALSE) {
            break;
        }
        spot.z += mPlayerParams->mJumpData[mJumpKind].mShiftCellsZ << 12;
        if (IsProbeAreaFree(*this, &spot) != FALSE) {
            break;
        }
        spot.z += mPlayerParams->mJumpData[mJumpKind].mShiftCellsZ << 13;
        if (IsProbeAreaFree(*this, &spot) != FALSE) {
            break;
        }
        AddToVec(&target, step);
    }
    if (i == 24) {
        return FALSE;
    }
    mLandingPos.x = spot.x;
    mLandingPos.y = spot.y;
    mLandingPos.z = spot.z;
    mJumpRiseSpeed = (mPlayerParams->mJumpData[mJumpKind].mRiseSpeed << 9) / 60;
    mJumpGravity = (mPlayerParams->mJumpData[mJumpKind].mGravity << 9) / 3600;
    mJumpFrameCount = DivideFixed(mJumpRiseSpeed, mJumpGravity) << 1;
    mJumpHeight = 0;
    SetCharacterTurnEnabled(this, 0);
    return TRUE;
}

BOOL Player::SetupJumpDown() {
    Vec3 step;
    SetVec(&step, 0, 0, 0x800);
    Vec3 startPosition = *GetPosition();
    Vec3 target;
    Vec3 spot;
    target = startPosition;
    target.z += 0x1000;
    spot.x = spot.y = spot.z = 0;
    s32 i;
    for (i = 0; i < 72; i++) {
        CopyVec(&spot, &target);
        if (IsProbeAreaFree(*this, &spot) != FALSE) {
            break;
        }
        AddToVec(&target, step);
    }
    if (i == 72) {
        return FALSE;
    }
    mLandingPos.x = spot.x;
    mLandingPos.y = spot.y;
    mLandingPos.z = spot.z;
    spot.y = mLandingPos.z - startPosition.z;
    mPos.x = spot.x;
    mPos.y = spot.y;
    mPos.z = spot.z;
    mJumpRiseSpeed = 0;
    mJumpGravity = (mPlayerParams->mGravity << 9) / 3600;
    mJumpHeight = 0;
    SetCharacterTurnEnabled(this, 0);
    return TRUE;
}

BOOL Player::SetupJumpTo(Vec3 *goal) {
    Vec3 *position = GetPosition();
    mJumpStart.x = position->x;
    mJumpStart.y = position->y;
    mJumpStart.z = position->z;
    mLandingPos.x = goal->x;
    mLandingPos.y = goal->y;
    mLandingPos.z = goal->z;
    mJumpRiseSpeed = 0;
    mJumpRiseSpeed = (mPlayerParams->mJumpData[1].mRiseSpeed << 9) / 60;
    mJumpGravity = (mPlayerParams->mJumpData[1].mGravity << 9) / 3600;
    mJumpFrameCount = DivideFixed(mJumpRiseSpeed, mJumpGravity) << 1;
    mJumpHeight = 0;
    SetCharacterTurnEnabled(this, 0);
    return TRUE;
}

static inline void SetVecToFacing(Vec3 *vec, s32 angle) {
    Vec3 facing;
    facing = GetFacingVector(angle);
    CopyVec(vec, &facing);
}

// Moves a jump along its arc for a frame; TRUE once the player has landed.
BOOL Player::UpdateJump() {
    if (mStateFrames < (mJumpFrameCount >> 12)) {
        s32 angle;
        s32 speed;
        Vec3 toGoal;
        toGoal.x = mLandingPos.x;
        toGoal.y = mLandingPos.y;
        toGoal.z = mLandingPos.z;
        SubtractVec(&toGoal, &mJumpStart);
        if (GetVecLengthXZ(&toGoal) > 0) {
            SetCharacterHeading(this, FX_Atan2(-toGoal.x, -toGoal.z));
        }
        Vec3 flatPosition = *GetPosition();
        flatPosition.y = 0;
        Vec3 remaining;
        remaining.x = remaining.y = remaining.z = 0;
        CopyPosition(&remaining, &mLandingPos);
        SubtractVecCopy(&remaining, flatPosition);
        // The speed spreads the distance still left over the frames still left.
        speed = DivideFixed(VEC_Mag(&remaining), mJumpFrameCount - (mStateFrames << 12));
        angle = GetHeading();
        SetVecToFacing(&mVelocity, angle);
        ScaleVec(&mVelocity, speed);
        mJumpRiseSpeed = mJumpRiseSpeed - mJumpGravity;
        mJumpHeight = mJumpHeight + mJumpRiseSpeed;
        mVerticalVelocity = mJumpHeight - GetPosition()->y;
        return FALSE;
    }
    mVerticalVelocity = 0;
    ClearVelocity();
    mPos.x = mLandingPos.x;
    mPos.y = mLandingPos.y;
    mPos.z = mLandingPos.z;
    return TRUE;
}

// Finds where a fall off a ledge will end and sets up the drop.
BOOL Player::SetupFall() {
    Vec3 position;
    Vec3 leftEdge;
    Vec3 rightEdge;
    Vec3 checkSpot;
    Vec3 *current = GetPosition();
    Vec3 *top;
    position.x = current->x;
    position.y = current->y;
    position.z = current->z;
    // Centre on the ledge by feeling for its two edges.
    leftEdge.x = position.x;
    leftEdge.y = position.y;
    leftEdge.z = position.z;
    s32 i;
    for (i = 1; i < 8; i++) {
        leftEdge.x -= 0x600;
        if (GetProbeNonFlowCollisionBitsAt(*this, &leftEdge, MAP_ATTR_FALL) == 0) {
            leftEdge.x += 0x600;
            break;
        }
    }

    rightEdge.x = position.x;
    rightEdge.y = position.y;
    rightEdge.z = position.z;
    for (i = 1; i < 8; i++) {
        rightEdge.x += 0x600;
        if (GetProbeNonFlowCollisionBitsAt(*this, &rightEdge, MAP_ATTR_FALL) == 0) {
            rightEdge.x -= 0x600;
            break;
        }
    }

    position.x = leftEdge.x + rightEdge.x >> 1;
    checkSpot.x = position.x;
    checkSpot.y = position.y;
    checkSpot.z = position.z;
    // Where the same kind of ground goes on below, follow it to its end; otherwise land on the spot.
    s32 continuesDown = 1;
    for (i = 1; i < 3; i++) {
        checkSpot.z += 0x1000;
        if (GetProbeNonFlowCollisionBitsAt(*this, &checkSpot, MAP_ATTR_FALL) == 0) {
            continuesDown = 0;
            break;
        }
    }

    s32 alignedZ = position.z & -0x1000;
    position.z = alignedZ;
    Vec3 topSpot = position;
    if (continuesDown != 0) {
        Vec3 endSpot;
        Vec3 rightSpot;
        Vec3 leftSpot;
        endSpot.x = position.x;
        endSpot.y = position.y;
        endSpot.z = alignedZ;
        for (i = 0; i < 24; i++) {
            endSpot.z += 0x1000;
            rightSpot.x = endSpot.x;
            rightSpot.y = endSpot.y;
            rightSpot.z = endSpot.z;
            rightSpot.x += 0x1000;
            leftSpot.x = endSpot.x;
            leftSpot.y = endSpot.y;
            leftSpot.z = endSpot.z;
            leftSpot.x -= 0x1000;
            if (GetProbeNonFlowCollisionBitsAt(*this, &endSpot, MAP_ATTR_FALL) == 0 ||
                GetProbeNonFlowCollisionBitsAt(*this, &rightSpot, MAP_ATTR_FALL) == 0 ||
                GetProbeNonFlowCollisionBitsAt(*this, &leftSpot, MAP_ATTR_FALL) == 0) {
                endSpot.z -= 0x1000;
            }
        }

        endSpot.z -= 0x1000;
        if (endSpot.z < topSpot.z) {
            endSpot.z = topSpot.z;
        }
        Vec3 *result = CopyVec(&position, &endSpot);
        mLandingPos.x = result->x;
        mLandingPos.y = result->y;
        mLandingPos.z = result->z;
    } else {
        top = (Vec3 *) (&topSpot);
        mLandingPos.x = top->x;
        mLandingPos.y = topSpot.y;
        mLandingPos.z = topSpot.z;
    }
    // The height to fall is the distance between the ledge and the landing point.
    position.y = mLandingPos.z - topSpot.z;
    mPos.x = position.x;
    mPos.y = position.y;
    mPos.z = position.z;
    mJumpRiseSpeed = 0;
    mJumpGravity = (mPlayerParams->mGravity << 9) / 3600;
    mJumpHeight = 0;
    SetCharacterTurnEnabled(this, 0);
    return TRUE;
}

// Finds the first free spot toward +z, in coarse steps and then fine ones; FALSE if none is in reach.
BOOL Player::FindFreeSpotBelow(Vec3 *spot) {
    s32 i;
    s32 mask = mCollisionMask.mCollision | 0x10000010;
    Vec3 step;
    SetVec(&step, 0, 0, 0x400);
    Vec3 *position = GetPosition();
    Vec3 clearSpot;
    clearSpot.x = position->x;
    clearSpot.y = position->y;
    clearSpot.z = position->z;
    Vec3 probeSpot;
    probeSpot.x = clearSpot.x;
    probeSpot.y = clearSpot.y;
    probeSpot.z = clearSpot.z;
    probeSpot.z = clearSpot.z + 0x1000;
    for (i = 0; i < 72; i++) {
        if (GetProbeNonFlowCollisionBitsAt(*this, &probeSpot, mask) == 0) {
            break;
        }
        CopyVec(&clearSpot, &probeSpot);
        probeSpot.z += 0x1000;
    }
    if (i == 72) {
        return FALSE;
    }
    while (clearSpot.z < probeSpot.z) {
        if (GetProbeNonFlowCollisionBitsAt(*this, &clearSpot, mask) == 0) {
            break;
        }
        clearSpot.z += 0x80;
    }
    spot->x = clearSpot.x;
    spot->y = clearSpot.y;
    spot->z = clearSpot.z;
    return TRUE;
}

// Faces down the screen and stops the move input from turning the player, for a ladder.
s32 Player::FaceDownAndDisableTurn() {
    SetHeading(RADIANS_HALF_TURN);
    SetCharacterTurnEnabled(this, 0);
    return TRUE;
}

s32 Player::FaceDownAndEnableTurn() {
    SetHeading(RADIANS_HALF_TURN);
    SetCharacterTurnEnabled(this, 1);
    mAutoRunVelocityZ = 0;
    return TRUE;
}

// Starts a jump from a jump cell when the player faces and pushes the way the cell leads.
BOOL Player::TryStartJump() {
    s32 angleDiff;
    s32 cellFlags;
    if (mTerrainEnabled != 0 && mState != PLAYER_STATE_JUMP_START && mState != PLAYER_STATE_LANDING) {
        cellFlags = mCollisionBits;
        // Each direction has two cell flags, one for each of the two kinds of jump.
        if (cellFlags & MAP_ATTR_JUMP0_POS_Z) {
            angleDiff = WrapPlayerHeading(RADIANS_HALF_TURN - GetHeading());
            if (angleDiff < 0) {
                angleDiff = -angleDiff;
            }
            if (angleDiff < mPlayerParams->mJumpData[0].mAngleLimit * 7 && GetCharacterMoveY(this) < -0x2aa &&
                SetupJump(0, 1, 0) != FALSE) {
                SetHeading(RADIANS_HALF_TURN);
                EnterJumpStartState();
                return TRUE;
            }
        } else if (cellFlags & MAP_ATTR_JUMP0_POS_X) {
            angleDiff = WrapPlayerHeading(-RADIANS_QUARTER_TURN - GetHeading());
            if (angleDiff < 0) {
                angleDiff = -angleDiff;
            }
            if (angleDiff < mPlayerParams->mJumpData[0].mAngleLimit * 7 && GetCharacterMoveX(this) > 0x2aa &&
                SetupJump(1, 0, 0) != FALSE) {
                SetHeading(-RADIANS_QUARTER_TURN);
                EnterJumpStartState();
                return TRUE;
            }
        } else if (cellFlags & MAP_ATTR_JUMP0_NEG_X) {
            angleDiff = WrapPlayerHeading(RADIANS_QUARTER_TURN - GetHeading());
            if (angleDiff < 0) {
                angleDiff = -angleDiff;
            }
            if (angleDiff < mPlayerParams->mJumpData[0].mAngleLimit * 7 && GetCharacterMoveX(this) < -0x2aa &&
                SetupJump(-1, 0, 0) != FALSE) {
                SetHeading(RADIANS_QUARTER_TURN);
                EnterJumpStartState();
                return TRUE;
            }
        } else if (cellFlags & MAP_ATTR_JUMP1_POS_Z) {
            angleDiff = WrapPlayerHeading(RADIANS_HALF_TURN - GetHeading());
            if (angleDiff < 0) {
                angleDiff = -angleDiff;
            }
            if (angleDiff < mPlayerParams->mJumpData[1].mAngleLimit * 7 && GetCharacterMoveY(this) < -0x2aa &&
                SetupJump(0, 1, 1) != FALSE) {
                SetHeading(RADIANS_HALF_TURN);
                EnterJumpStartState();
                return TRUE;
            }
        } else if (cellFlags & MAP_ATTR_JUMP1_POS_X) {
            angleDiff = WrapPlayerHeading(-RADIANS_QUARTER_TURN - GetHeading());
            if (angleDiff < 0) {
                angleDiff = -angleDiff;
            }
            if (angleDiff < mPlayerParams->mJumpData[1].mAngleLimit * 7 && GetCharacterMoveX(this) > 0x2aa &&
                SetupJump(1, 0, 1) != FALSE) {
                SetHeading(-RADIANS_QUARTER_TURN);
                EnterJumpStartState();
                return TRUE;
            }
        } else if (cellFlags & MAP_ATTR_JUMP1_NEG_X) {
            angleDiff = WrapPlayerHeading(RADIANS_QUARTER_TURN - GetHeading());
            if (angleDiff < 0) {
                angleDiff = -angleDiff;
            }
            if (angleDiff < mPlayerParams->mJumpData[1].mAngleLimit * 7 && GetCharacterMoveX(this) < -0x2aa &&
                SetupJump(-1, 0, 1) != FALSE) {
                SetHeading(RADIANS_QUARTER_TURN);
                EnterJumpStartState();
                return TRUE;
            }
        }
    }
    return FALSE;
}

BOOL Player::TryJumpDown() {
    if (mTerrainEnabled != 0 && mState != PLAYER_STATE_LANDING && (mCollisionBits & MAP_ATTR_JUMP_DOWN)) {
        s32 angleDiff = RADIANS_HALF_TURN - GetHeading();
        if (angleDiff > RADIANS_HALF_TURN) {
            angleDiff -= ((angleDiff + RADIANS_HALF_TURN) / RADIANS_FULL_TURN) * RADIANS_FULL_TURN;
        } else if (angleDiff < -RADIANS_HALF_TURN) {
            s32 magnitude;
            if (angleDiff < 0) {
                magnitude = -angleDiff;
            } else {
                magnitude = angleDiff;
            }
            angleDiff += ((magnitude + RADIANS_HALF_TURN) / RADIANS_FULL_TURN) * RADIANS_FULL_TURN;
        }
        if (angleDiff < 0) {
            angleDiff = -angleDiff;
        }
        if (angleDiff < 210 && GetCharacterMoveY(this) < -682 && SetupJumpDown() != FALSE) {
            SetHeading(RADIANS_HALF_TURN);
            EnterJumpDownState();
            return TRUE;
        }
    }
    return FALSE;
}

BOOL Player::TryStartFall() {
    if (mKind != 1) {
        return FALSE;
    }
    if (mFallDisabled != 0) {
        return FALSE;
    }
    if (mTerrainEnabled != 0 && mState != PLAYER_STATE_LANDING && (mCollisionBits & MAP_ATTR_FALL) &&
        SetupFall() != FALSE) {
        EnterFallState();
        return TRUE;
    }
    return FALSE;
}

BOOL Player::IsAtLadderTop() {
    Vec3 topSpot = *GetPosition();
    topSpot.z -= 0x4000;
    if ((GetProbeNonFlowCollisionAt(*this, &topSpot) & (MAP_ATTR_LADDER | MAP_ATTR_RECALL_LADDER)) == 0) {
        if (IsProbeAreaFree(*this, &topSpot) != FALSE) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL IsOffLadder(Player *character) {
    return (character->mCollisionBits & (MAP_ATTR_LADDER | MAP_ATTR_RECALL_LADDER)) == 0;
}

s32 GetLadderStepFgm(s32 terrain) {
    if (terrain & 1) {
        return SE_PLAYER_FOOT_C;
    }
    if (terrain & 2) {
        return SE_GLASS04;
    }
    if (terrain & 0x200) {
        return SE_PLAYER_FOOT_E;
    }
    return 0;
}

void ModeBase::RequestRecall(s32 playerIndex) {}

void ModeMgr::RequestRecall(s32 value) {
    if (mCurrentMode != NULL) {
        mCurrentMode->RequestRecall(value);
    }
}

BOOL ModeBase::IsDraggingOrHelping() {
    return FALSE;
}

BOOL ModeMgr::IsDraggingOrHelping() {
    if (mCurrentMode == NULL) {
        return FALSE;
    }
    return mCurrentMode->IsDraggingOrHelping();
}

// Takes hold of a ladder the player is on; unless it appeared there, its movement picks up or down.
BOOL Player::TryUseLadder() {
    if (mTerrainEnabled != 0 && mState != PLAYER_STATE_LADDER && mState != PLAYER_STATE_LADDER_UP &&
        mState != PLAYER_STATE_LADDER_DOWN && mState != PLAYER_STATE_LADDER_WAIT &&
        mState != PLAYER_STATE_LADDER_DOWN_WAIT) {
        if (mCollisionBits & 4) {
            return FALSE;
        }
        if (IsOffLadder(this) == FALSE) {
            if (mSpawnedOnLadder != 0) {
                FaceDownAndDisableTurn();
                EnterLadderState();
                return TRUE;
            }
            Vec3 movement;
            Vec3 lastPositionCopy;
            Vec3 *position = GetPosition();
            movement.x = position->x;
            movement.y = position->y;
            movement.z = position->z;
            Vec3 *lastPosition = &mPrevPos;
            lastPositionCopy.x = lastPosition->x;
            lastPositionCopy.y = lastPosition->y;
            lastPositionCopy.z = lastPosition->z;
            SubtractFromVec(&movement, lastPositionCopy);
            movement.y = 0;
            // On this kind of ladder cell the rest of the party is called back first.
            if (mKind == 1 && (mCollisionBits & MAP_ATTR_RECALL_LADDER)) {
                if (movement.z > 0) {
                    gModeMgr->RequestRecall(mPartyIndex);
                    EnterLadderDownWaitState();
                } else {
                    if (gModeMgr->IsDraggingOrHelping() != FALSE) {
                        return FALSE;
                    }
                    gModeMgr->RequestRecall(mPartyIndex);
                    EnterLadderWaitState();
                }
                return TRUE;
            }
            if (movement.z > 0) {
                FaceDownAndDisableTurn();
                EnterLadderDownState();
            } else {
                FaceDownAndDisableTurn();
                EnterLadderState();
                s32 terrain = GetProbeTerrainAt(*this, GetPosition());
                mFgmHandles[0].Play(GetLadderStepFgm(terrain));
            }
            return TRUE;
        }
    }
    return FALSE;
}

BOOL Player::TryEnterAutoRunState() {
    if (mAccessMap != NULL && mAccessMap->mMapId == MAP_CAVE2_P && mTerrainEnabled != 0 &&
        (mState == PLAYER_STATE_REST || ((u32) (mState - PLAYER_STATE_TURN) <= 3)) && FaceDownAndEnableTurn() != 0) {
        EnterAutoRunState();
        return TRUE;
    }
    return FALSE;
}

BOOL Player::IsFreeAtOffset(Vec3 *position, s32 offsetX, s32 offsetZ) {
    Vec3 spot;
    spot.x = position->x + (offsetX << 9);
    spot.y = position->y;
    spot.z = position->z + (offsetZ << 9);
    return IsProbeAreaFree(*this, &spot);
}

s32 FindFreeSide(Player *character, Vec3 *position, Vec3 *direction) {
    s32 i = 1;
    s32 j = 1;
    s32 k = 1;
    while (i < 32) {
        s32 isPlusFree = character->IsFreeAtOffset(position, i, j);
        s32 isMinusFree = character->IsFreeAtOffset(position, -i, k);
        if (isPlusFree != 0) {
            return 0x1000;
        }
        if (isMinusFree != 0) {
            return -0x1000;
        }
        i += 4;
    }
    return 0;
}

void Player::SetStatusValues(StatusValues status) {
    u16 prevFlags = mStatusValues.mStatusFlags;
    mStatusValues.mSleepStatus = status.mSleepStatus;
    mStatusValues.mConditionFlag20Status = status.mConditionFlag20Status;
    mStatusValues.mConditionFlag80Status = status.mConditionFlag80Status;
    mStatusValues.mCondition4Timer = status.mCondition4Timer;
    mStatusValues.mSlowTimer = status.mSlowTimer;
    mStatusValues.mStatusFlags = status.mStatusFlags;
    if ((prevFlags & PLAYER_STATUS_FLAG_HOVERING) == 0 &&
        (mStatusValues.mStatusFlags & PLAYER_STATUS_FLAG_HOVERING) != 0) {
        StartHover(0);
    }
}

void Player::StartCondition4Timer() {
    u16 frames = RandomBelow(&gMapMgr->mRandom, 360) + 600;
    if (mStatusValues.mCondition4Timer < frames) {
        mStatusValues.mCondition4Timer = frames;
    }
    SetRandomInputRotation();
}

// Picks a quarter, half or three quarter turn for the move input, and when to pick again.
void Player::SetRandomInputRotation() {
    mInputRotationTimer = RandomBelow(&gMapMgr->mRandom, 360) + 120;
    mInputRotation = RandomBelow(&gMapMgr->mRandom, 3);
}

void Player::StartSlowTimer() {
    u16 frameCount = RandomBelow(&gMapMgr->mRandom, 1200) + 1200;
    if (mStatusValues.mSlowTimer < frameCount) {
        mStatusValues.mSlowTimer = frameCount;
    }
}

// Applies a hit area to the player: its conditions, then a knock back, a status hit or a short push.
void Player::ApplyHitArea(HitArea *area) {
    s32 knockedBack;
    s32 statused;
    s32 pushedBack;
    s32 typeBits = area->mKindBits;
    if (mInvincible != 0) {
        return;
    }
    if (mHitDisabled != 0) {
        return;
    }
    if (mNoHitTimer != 0) {
        return;
    }
    pushedBack = statused = knockedBack = 0;
    if (typeBits & HIT_AREA_KIND_PLAYER_KNOCKBACK) {
        knockedBack = 1;
    }
    if (typeBits & HIT_AREA_KIND_CONDITION4) {
        StartCondition4Timer();
        SetCondition4Effect(this, 1);
        statused = 1;
    }
    if (typeBits & HIT_AREA_KIND_CONDITION8) {
        StartSlowTimer();
        SetCondition8Effect(this, 1);
        statused = 1;
    }
    if (typeBits & HIT_AREA_KIND_PLAYER_PUSH_BACK) {
        pushedBack = 1;
    }
    Vec3 push;
    Vec3 areaPosition;
    Vec3 *position = GetPosition();
    push.x = position->x;
    push.y = position->y;
    push.z = position->z;
    areaPosition.x = area->mPos.x;
    areaPosition.y = area->mPos.y;
    areaPosition.z = area->mPos.z;
    SubtractFromVec(&push, areaPosition);
    if (knockedBack != 0) {
        if (IsZeroVec(&push) == FALSE) {
            ResizeVec(&push, (mPlayerParams->mKnockbackSpeed << 12) / 100);
        }
        push.y = (mPlayerParams->mKnockbackRiseSpeed << 9) / 60;
        if (mRideKind != PLAYER_RIDE_KIND_NONE) {
            EnterRideDamageState(&push, (mPlayerParams->mKnockbackGravity << 9) / 3600);
        } else {
            EnterDamageState(&push, (mPlayerParams->mKnockbackGravity << 9) / 3600);
        }
        SetDamageFlash(1);
        mUpdateHoldTimer = mPlayerParams->mKnockbackHoldFrameCount;
        s32 invincibleFrameCount = mPlayerParams->mKnockbackInvincibleFrameCount;
        mInvincibleTimer = invincibleFrameCount;
        if (invincibleFrameCount > 0) {
            mInvincible = 1;
        } else {
            mInvincible = 0;
        }
    } else if (statused != 0) {
        if (IsZeroVec(&push) == FALSE) {
            ResizeVec(&push, (mPlayerParams->mStatusHitSpeed << 12) / 100);
        }
        push.y = (mPlayerParams->mStatusHitRiseSpeed << 9) / 60;
        if (mRideKind != PLAYER_RIDE_KIND_NONE) {
            EnterRideDamageState(&push, (mPlayerParams->mStatusHitGravity << 9) / 3600);
        } else {
            EnterDamageState(&push, (mPlayerParams->mStatusHitGravity << 9) / 3600);
        }
        mUpdateHoldTimer = mPlayerParams->mStatusHitHoldFrameCount;
        s32 invincibleFrameCount = mPlayerParams->mStatusHitInvincibleFrameCount;
        mInvincibleTimer = invincibleFrameCount;
        if (invincibleFrameCount > 0) {
            mInvincible = 1;
        } else {
            mInvincible = 0;
        }
    } else if (pushedBack != 0) {
        if (IsZeroVec(&push) == FALSE) {
            ResizeVec(&push, 0x199);
        }
        push.y = 0x300;
        EnterPushBackState(&push);
    }
}

void Player::RunTowardHitSource(HitArea *area, Character *source) {}

Vec3 Player::GetEffectOffset() {
    Vec3 offset;
    Vec3 drawOffset;
    SetVec(&offset, mCharacterData->mEffectOffsetX << 9, mCharacterData->mEffectOffsetY << 9, 0);
    drawOffset.x = mDrawOffsetX;
    drawOffset.y = mDrawOffsetY;
    drawOffset.z = mDrawOffsetZ;
    AddToVec(&offset, drawOffset);
    return offset;
}

void Player::StartCaptureReaction() {
    mNoHitTimer = 60;
}

void Player::StopCaptureReaction(s32 captureResult) {
    KeepPlayerHeldInput(this);
    if (captureResult == CAPTURE_END_REQUESTED || captureResult == CAPTURE_END_ONLY_KIND3 ||
        captureResult == CAPTURE_END_TIME_UP) {
        s32 frames = mPlayerParams->mState48InvincibleFrameCount;
        mInvincibleTimer = frames;
        if (frames > 0) {
            mInvincible = 1;
        } else {
            mInvincible = 0;
        }
        KeepPlayerHeldInput(this);
    } else if (captureResult == CAPTURE_END_NO_HP) {
        s32 frames = mPlayerParams->mState49InvincibleFrameCount;
        mInvincibleTimer = frames;
        if (frames > 0) {
            mInvincible = 1;
        } else {
            mInvincible = 0;
        }
        KeepPlayerHeldInput(this);
    }
}

BOOL Player::TryTouch(s32 playerIndex, s32 mode) {
    Character::TryTouch(playerIndex, mode);
    return TRUE;
}

BOOL Player::TryStartTalkOrScript(s32 playerIndex) {
    MapSpawnMgr *spawnMgr;
    s32 scriptId;
    s32 talkId;
    if (mKind == 2) {
        if (IsCharacterOnScreen(this) == FALSE) {
            return FALSE;
        }
    }
    if ((this)->Character::TryStartTalkOrScript(playerIndex) != FALSE) {
        return TRUE;
    }
    if (mKind != 1 && mKind == 2) {
        if (mSpawnId != -1) {
            spawnMgr = mAccessMap->mSpawnMgr;
            if (spawnMgr != NULL) {
                scriptId = GetSpawnTalkScriptId(spawnMgr, mSpawnId);
                talkId = GetSpawnTalkMessageId(spawnMgr, mSpawnId);
                if (scriptId != 0) {
                    gModeMgr->QueueScript(playerIndex, scriptId, this, 0);
                    return TRUE;
                }
                if (talkId != 0) {
                    gModeMgr->StartTalk(playerIndex, talkId, this);
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

void Player::UpdateTouchArea() {
    Player *player = this;
    if (player->mAccessMap != NULL) {
        ScreenPoint screenPosition = GetMapScreenPosition(&player->mAccessMap, player->GetPosition());
        s32 x = screenPosition.mX;
        s32 y = screenPosition.mY;
        if (player->mKind == 1) {
            player->mScreenX = x;
            player->mScreenY = *(s32 *) &screenPosition.mY - 20;
        } else {
            s32 touchOffsetY = player->mCharacterData->mTouchOffsetY;
            player->mScreenX = x;
            player->mScreenY = y - touchOffsetY;
        }
        player->mTouchDepth = player->GetPosition()->z;
    }
}

s32 Player::GetPartyIndex() {
    return mPartyIndex;
}

void Player::NopPlayerUpdate() {}

void StartJumpFgm(MapFgmHandle *handles) {
    handles->Play(SE_JUMP);
}

void StartFallFgm(MapFgmHandle *handles) {
    (handles + 1)->Play(SE_FALL);
}

void StartLandingFgm(MapFgmHandle *handles) {
    handles->Play(SE_PLAYER_FOOT);
    (handles + 1)->Stop(0);
}

void Player::ReleaseRide() {
    if (mRideKind != PLAYER_RIDE_KIND_NONE) {
        if (mRideDataFile != NULL) {
            ReleaseDataFileRef(mRideDataFile);
            mRideDataFile = NULL;
        }
        if (mExtraBillboard != NULL) {
            FreeBillboard(gBillboardPool, mExtraBillboard);
            mExtraBillboard = NULL;
        }
        ResetBillboardAnimator(&mRideAnimator);
        if (mCharacterData->mDrawsPartsReversed != 0) {
            mDrawFlags |= BILLBOARD_FLAG_REVERSE_PARTS;
        } else {
            mDrawFlags &= ~BILLBOARD_FLAG_REVERSE_PARTS;
        }
    }
    mRideKind = PLAYER_RIDE_KIND_NONE;
    SetupMoveParams();
}

void Player::SetupRide(s32 rideKind, BOOL loadFile) {
    Vec3 scale;
    if (loadFile != 0) {
        if (mRideKind != PLAYER_RIDE_KIND_NONE) {
            ReleaseRide();
        }
        if (rideKind != PLAYER_RIDE_KIND_NONE) {
            mExtraBillboard = AllocBillboard(gBillboardPool);
            if (mExtraBillboard != NULL) {
                const RideData *rideData = &gRideData[rideKind];
                const char *path = rideData->mPath;
                if (mRideDataFile == NULL) {
                    mRideDataFile = new (&mRideDataFileStorage) CachedDataFileRef;
                }
                LoadBillboardObjDescs(mRideDataFile, mExtraBillboard, path, gPlayerObjDescNames, 31, mRideObjDescs, 1);
                SetVec(&scale, 0x10000, 0x10000, 0x1000);
                Billboard *billboard = mExtraBillboard;
                billboard->mScale.x = scale.x;
                billboard->mScale.y = scale.y;
                billboard->mScale.z = scale.z;
                SetZSortPolygonAttr(*mExtraBillboard, 0, 0, 3, 21, 30, 0);
                Billboard *rideBillboard = mExtraBillboard;
                ResetBillboardAnimator(&mRideAnimator);
                mRideAnimator.mBillboard = rideBillboard;
                mRideAnimator.mDataTable = mRideObjDescs;
            }
        }
    }
    mRideKind = rideKind;
    mDrawFlags |= BILLBOARD_FLAG_REVERSE_PARTS;
    SetupMoveParams();
}

void Player::ReleaseExtraBillboard() {
    if (mExtraBillboard != NULL) {
        FreeBillboard(gBillboardPool, mExtraBillboard);
        mExtraBillboard = NULL;
    }
    ResetBillboardAnimator(&mRideAnimator);
}

void Player::CreatePoseKoBillboard() {
    Vec3 scale;
    if (mExtraBillboard != NULL) {
        ReleaseExtraBillboard();
    }
    if (mObjDescs[19] != 0) {
        mExtraBillboard = AllocBillboard(gBillboardPool);
        if (mExtraBillboard != NULL) {
            AllocBillboardDescTexture(mExtraBillboard, mObjDescs, 31, 1);
            SetVec(&scale, 0x10000, 0x10000, 0x1000);
            Billboard *billboard = mExtraBillboard;
            billboard->mScale.x = scale.x;
            billboard->mScale.y = scale.y;
            billboard->mScale.z = scale.z;
            SetZSortPolygonAttr(*mExtraBillboard, 0, 0, 3, 21, 30, 0);
            Billboard *animatorBillboard = mExtraBillboard;
            ResetBillboardAnimator(&mRideAnimator);
            mRideAnimator.mBillboard = animatorBillboard;
            mRideAnimator.mDataTable = mObjDescs;
            if (mRideAnimator.mBillboard != 0) {
                ObjDescEntry *objDesc = mRideAnimator.mDataTable[19];
                if (objDesc != NULL) {
                    SetBillboardDataAndRestart(*mRideAnimator.mBillboard, objDesc);
                    mRideAnimator.mAnimId = 19;
                    mRideAnimator.mPrevFrameIndex = -1;
                    mRideAnimator.mFrameIndex = 0;
                    mRideAnimator.mFrameFraction = 0;
                    UpdateBillboardDirection(&mRideAnimator);
                }
            }
        }
    }
}

void Player::ResetStateFields() {
    mTerrainEnabled = 0;
    mInvincibleTimerPaused = 0;
    mDrawOffsetX = mDrawOffsetY = mDrawOffsetZ = 0;
    mColorBlend = 0;
    mAlpha = 30;
    mCharacterSpeed = mWalkSpeedMax;
}

void Player::EnterRestState() {
    mState = PLAYER_STATE_REST;
    mStateFrames = 0;
    SetMotion(1);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
}

void Player::EnterSecondPoseState() {
    mState = PLAYER_STATE_SECOND_POSE;
    mStateFrames = 0;
    SetMotion(20);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
}

void Player::EnterTurnState() {
    mState = PLAYER_STATE_TURN;
    mStateFrames = 0;
    SetMotion(1);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
}

void Player::EnterWalkState() {
    mState = PLAYER_STATE_WALK;
    mStateFrames = 0;
    SetMotion(3);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
}

void Player::EnterRunState() {
    mState = PLAYER_STATE_RUN;
    mStateFrames = 0;
    SetMotion(3);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
    mCharacterSpeed = mRunSpeedMax;
}

void Player::EnterRunDecelState() {
    mState = PLAYER_STATE_RUN_DECEL;
    mStateFrames = 0;
    SetMotion(3);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
    mCharacterSpeed = mRunSpeedMax;
}

void Player::EnterLadderState() {
    mState = PLAYER_STATE_LADDER;
    mStateFrames = 0;
    SetMotion(8);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
}

// The camera offset is taken from the ladder end before the player is moved partway toward it.
void Player::EnterLadderUpState() {
    mState = PLAYER_STATE_LADDER_UP;
    mStateFrames = 0;
    SetMotion(9);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
    CopyPosition(&mLadderEndPos, GetPosition());
    mLadderEndPos.z = mLadderEndPos.z - 0x4000;
    CopyPosition(&mLadderCameraOffset, GetPosition());
    SubtractFromVec(&mLadderCameraOffset, mLadderEndPos);
    Vec3 newPosition = *GetPosition();
    newPosition.z = newPosition.z - 0x3000;
    mPos.x = newPosition.x;
    mPos.y = newPosition.y;
    mPos.z = newPosition.z;
}

void Player::EnterLadderDownState() {
    Vec3 ladderEnd;
    Vec3 startPosition;
    mState = PLAYER_STATE_LADDER_DOWN;
    mStateFrames = 0;
    SetMotion(10);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
    ladderEnd = *GetPosition();
    CopyVec(&mLadderEndPos, &ladderEnd);
    mLadderEndPos.z = mLadderEndPos.z + 0x4000;
    startPosition = *GetPosition();
    CopyVec(&mLadderCameraOffset, &startPosition);
    SubtractFromVec(&mLadderCameraOffset, mLadderEndPos);
}

void Player::EnterLadderWaitState() {
    mState = PLAYER_STATE_LADDER_WAIT;
    mStateFrames = 0;
    SetMotion(1);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
    SetCharacterHeading(this, 0);
    SetCharacterTurnEnabled(this, 0);
}

void Player::EnterLadderDownWaitState() {
    mState = PLAYER_STATE_LADDER_DOWN_WAIT;
    mStateFrames = 0;
    SetMotion(1);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
    SetCharacterHeading(this, RADIANS_HALF_TURN);
    SetCharacterTurnEnabled(this, 0);
}

void Player::EnterJumpStartState() {
    mState = PLAYER_STATE_JUMP_START;
    mStateFrames = 0;
    SetMotion(1);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mTerrainEnabled = 1;
}

void Player::EnterJumpState() {
    mState = PLAYER_STATE_JUMP;
    mStateFrames = 0;
    SetMotion(3);
    ResetStateFields();
    mHitAreaEnabled = 0;
}

void Player::EnterJumpDownState() {
    mState = PLAYER_STATE_JUMP_DOWN;
    mStateFrames = 0;
    SetMotion(7);
    ResetStateFields();
    mHitAreaEnabled = 0;
}

void Player::EnterState42() {
    mState = 42;
    mStateFrames = 0;
    SetMotion(7);
    ResetStateFields();
    mHitAreaEnabled = 0;
}

void Player::EnterState43() {
    mState = 43;
    mStateFrames = 0;
    SetMotion(6);
    ResetStateFields();
    mHitAreaEnabled = 0;
}

void Player::EnterState44() {
    mState = 44;
    mStateFrames = 0;
    SetMotion(6);
    ResetStateFields();
}

void Player::EnterFallState() {
    mState = PLAYER_STATE_FALL;
    mStateFrames = 0;
    SetMotion(6);
    ResetStateFields();
    mHitAreaEnabled = 0;
    StartFallFgm(mFgmHandles);
}

void Player::EnterLandingState(u32 frames) {
    mState = PLAYER_STATE_LANDING;
    mStateFrames = 0;
    SetMotion(11);
    ResetStateFields();
    mTerrainEnabled = 1;
    mLandingFrameCount = frames;
}

void Player::EnterStandLandingState(u32 frames) {
    mState = PLAYER_STATE_LANDING;
    mStateFrames = 0;
    SetMotion(1);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
    mLandingFrameCount = frames;
}

void Player::EnterDamageStateStill() {
    mState = PLAYER_STATE_DAMAGE;
    mStateFrames = 0;
    SetMotion(5);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mInvincibleTimerPaused = 1;
    mPushVelocityX = mPushVelocityY = mPushVelocityZ = 0;
    mPushGravity = 0;
}

void Player::EnterDamageState(Vec3 *push, s32 gravity) {
    mState = PLAYER_STATE_DAMAGE;
    mStateFrames = 0;
    SetMotion(5);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mPushVelocityX = push->x;
    mPushVelocityY = push->y;
    mPushVelocityZ = push->z;
    mPushGravity = gravity;
    if (VEC_Mag(push) > 0) {
        SetCharacterHeading(this, FX_Atan2(push->x, push->z));
    }
    SetCharacterTurnEnabled(this, 0);
    mInvincibleTimerPaused = 1;
}

void Player::EnterRideDamageStateStill() {
    mState = PLAYER_STATE_RIDE_DAMAGE;
    mStateFrames = 0;
    SetMotion(16);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mInvincibleTimerPaused = 1;
    mPushVelocityX = mPushVelocityY = mPushVelocityZ = 0;
    mPushGravity = 0;
}

void Player::EnterRideDamageState(Vec3 *push, s32 gravity) {
    mState = PLAYER_STATE_RIDE_DAMAGE;
    mStateFrames = 0;
    SetMotion(16);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mPushVelocityX = push->x;
    mPushVelocityY = push->y;
    mPushVelocityZ = push->z;
    mPushGravity = gravity;
    if (VEC_Mag(push) > 0) {
        SetCharacterHeading(this, FX_Atan2(push->x, push->z));
    }
    mInvincibleTimerPaused = 1;
}

void Player::EnterDamageFallState() {
    mState = PLAYER_STATE_DAMAGE_FALL;
    mStateFrames = 0;
    SetMotion(6);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mInvincibleTimerPaused = 1;
}

void Player::EnterState48(Vec3 *push) {
    mState = 48;
    mStateFrames = 0;
    SetMotion(7);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mPushVelocityX = push->x;
    mPushVelocityY = push->y;
    mPushVelocityZ = push->z;
    mPushGravity = (mPlayerParams->mKnockbackGravity << 9) / 3600;
    if (VEC_Mag(push) > 0) {
        SetCharacterHeading(this, FX_Atan2(push->x, push->z));
    }
    SetCharacterTurnEnabled(this, 0);
    mUpdateHoldTimer = mPlayerParams->mState48HoldFrameCount;
    s32 invincibleFrameCount = mPlayerParams->mState48InvincibleFrameCount;
    mInvincibleTimer = invincibleFrameCount;
    if (invincibleFrameCount > 0) {
        mInvincible = 1;
    } else {
        mInvincible = 0;
    }
}

void Player::EnterState49(Vec3 *push) {
    mState = 49;
    mStateFrames = 0;
    SetMotion(5);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mPushVelocityX = push->x;
    mPushVelocityY = push->y;
    mPushVelocityZ = push->z;
    mPushGravity = (mPlayerParams->mKnockbackGravity << 9) / 3600;
    if (VEC_Mag(push) > 0) {
        SetCharacterHeading(this, FX_Atan2(push->x, push->z));
    }
    SetCharacterTurnEnabled(this, 0);
    SetDamageFlash(1);
    mUpdateHoldTimer = mPlayerParams->mState49HoldFrameCount;
    s32 invincibleFrameCount = mPlayerParams->mState49InvincibleFrameCount;
    mInvincibleTimer = invincibleFrameCount;
    if (invincibleFrameCount > 0) {
        mInvincible = 1;
    } else {
        mInvincible = 0;
    }
}

void Player::EnterPushBackState(Vec3 *push) {
    mState = PLAYER_STATE_PUSH_BACK;
    mStateFrames = 0;
    SetMotion(6);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mPushVelocityX = push->x;
    mPushVelocityY = push->y;
    mPushVelocityZ = push->z;
    mPushGravity = (mPlayerParams->mKnockbackGravity << 9) / 3600;
    if (VEC_Mag(push) > 0) {
        SetCharacterHeading(this, FX_Atan2(push->x, push->z));
    }
    SetCharacterTurnEnabled(this, 0);
    SetDamageFlash(1);
    mUpdateHoldTimer = 0;
    mInvincibleTimer = 60;
    mInvincible = 1;
    mInvincibleTimerPaused = 1;
}

void Player::EnterPushBackWaitState() {
    mState = PLAYER_STATE_PUSH_BACK_WAIT;
    mStateFrames = 0;
    SetMotion(1);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mTerrainEnabled = 1;
    SetCharacterTurnEnabled(this, 0);
    SetDamageFlash(1);
}

void Player::EnterRideStandState() {
    mState = PLAYER_STATE_RIDE_STAND;
    mStateFrames = 0;
    SetMotion(14);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mTerrainEnabled = 1;
}

void Player::EnterRideWalkState() {
    mState = PLAYER_STATE_RIDE_WALK;
    mStateFrames = 0;
    SetMotion(15);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mTerrainEnabled = 1;
    mCharacterSpeed = mRunSpeedMax;
}

void Player::EnterRideWaitState() {
    mState = PLAYER_STATE_RIDE_WAIT;
    mStateFrames = 0;
    SetMotion(1);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mTerrainEnabled = 1;
}

void Player::EnterRideMountState() {
    mState = PLAYER_STATE_RIDE_MOUNT;
    mStateFrames = 0;
    SetMotion(12);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mTerrainEnabled = 1;
}

void Player::EnterRideJumpOffState() {
    ReleaseRide();
    mState = PLAYER_STATE_RIDE_JUMP_OFF;
    mStateFrames = 0;
    SetMotion(7);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mTerrainEnabled = 1;
    Character *ridePokemon = PlaceRidePokemon();
    if (ridePokemon != NULL) {
        if (mRidePokemonLeaves != 0) {
            ridePokemon->StartForcedLeave();
        } else {
            RemoveMemberCharacter(&gGameData->mParties[mPartyIndex], ridePokemon);
        }
    }
    SetupJumpTo(GetPosition());
}
