#pragma once

#include "types.h"
#include "Graphics/shadow_settings.h"
#include "Player/player_states_and_movement.h"
#include "Player/player_pad.h"

class Character;
class Map;
struct PlayerMemberRecord;
struct YakuMessageEntry;
struct MapEventEntry;
struct CharacterSpawn;
struct PlayerData;
struct AreaTrigger;
struct MissionPoint;
struct MissionInfo;

extern PlayerData *gPlayerData;

typedef struct MissionDataView {
    /* 00 */ MissionInfo *mMissionInfo;
    /* 04 */ MapEventEntry *mMapEvents;
    /* 08 */ YakuMessageEntry *mYakuMessages;
    /* 0c */ u8 pad_0c[0x8];
    /* 14 */ MissionPoint *mPointList;
    /* 18 */ AreaTrigger *mEventList;
    /* 1c */ CharacterSpawn *mNpcList;
    /* 20 */ NpcParams *mNpcParams;
    /* 24 */ u8 mUnk_24[0x4];
    /* 28 */ u16 mEventCount;
    /* 2a */ u16 mMapEventCount;
    /* 2c */ u16 mYakuMessageCount;
    /* 2e */ u16 mNpcCount;
} MissionDataView;

struct PlayerMotion {
    /* 0x00 */ s32 mDescIndex;
    /* 0x04 */ s32 mOccasionalMotion;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mRidingDescIndex;
    /* 0x10 */ s32 mFallbackMotion;
    /* 0x14 */ u16 mDirectionModes[6];
    /* 0x20 */ s32 mRidePokemonDescIndex;
    /* 0x24 */ u16 mRidePokemonDirectionMode;
};

struct PlayerIdCharacter {
    /* 0x00 */ s32 mPlayerId;
    /* 0x04 */ s32 mCharacterIndex;
};

struct PlayerStateFlags {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ u8 mFlags[16];
};

extern const PlayerStateFlags gPlayerStateFlags[];

BOOL IsOnRecallLadder(Player *character);
BOOL IsTouchAllowed(Player *character);
BOOL IsMenuOpenAllowed(Player *character);

#include "Character/script_control_create.h"

BOOL ShouldSkipUpdate(Player *character);
void KeepPlayerHeldInput(Player *character);
void IgnorePlayerHeldInput(Player *character);
BOOL IsMemberRecallAllowed(Player *character);

#include "Character/character_mgr.h"

void SetCharacterHeading(Player *character, s32 heading);

#include "Character/outline_and_character_defaults.h"

#include "Character/character_talk.h"
#include "Character/turning_and_obj_desc_load.h"
#include "Math/vector_arithmetic.h"
#include "Sprite/billboard_pool_free.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Sprite/billboard_load_descs.h"
#include "Sprite/billboard_desc_texture.h"
#include "Sprite/billboard_set_data_restart.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Sprite/billboard_animator_reset.h"
#include "Sprite/billboard_animator_direction.h"
#include "File/cached_data_file_ref_release.h"
#include "Character/character_touch_default.h"
#include "Character/character_visibility.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "fixed_vector_operations.h"
#include "fixed_arctangent.h"

struct RideData {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ const char *mPath;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ u16 mUnk_0a;
};

void StartLandingFgm(MapFgmHandle *handles);
void StartFallFgm(MapFgmHandle *handles);
void StartJumpFgm(MapFgmHandle *handles);

#include "Character/condition4_effect.h"
#include "Character/slow_condition_effect.h"
#include "Character/character_move_input.h"
#include "Player/player_input_and_npc_collision.h"
#include "Player/player_state_entry.h"
#include "Math/vector_resize.h"
#include "Math/random_below.h"
#include "Collision/probe_collision.h"
#include "Collision/hit_area_find.h"

s32 FindFreeSide(Player *character, Vec3 *position, Vec3 *direction);
s32 GetLadderStepFgm(s32 terrain);
BOOL IsOffLadder(Player *character);

#include "Math/vector_length_xz.h"
#include "fixed_divide_and_square_root.h"

inline s32 WrapPlayerHeading(s32 heading) {
    if (heading > RADIANS_HALF_TURN) {
        heading = heading - ((heading + RADIANS_HALF_TURN) / RADIANS_FULL_TURN) * RADIANS_FULL_TURN;
    } else if (heading < -RADIANS_HALF_TURN) {
        heading = heading +
                  (((heading < 0) ? -heading : heading) + RADIANS_HALF_TURN) / RADIANS_FULL_TURN * RADIANS_FULL_TURN;
    }
    return heading;
}
