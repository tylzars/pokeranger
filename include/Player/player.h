#pragma once

#include "types.h"
#include "Graphics/shadow_settings.h"
#include "Player/player_states_and_movement.h"
#include "Player/player_pad.h"
#include "Character/script_control_create.h"
#include "Character/character_mgr.h"
#include "Character/character.h"
#include "Character/character_talk.h"
#include "Math/vector_arithmetic.h"
#include "Sprite/billboard.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Sprite/billboard_animator.h"
#include "File/data_file_cache.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "fixed_vector_operations.h"
#include "fixed_arctangent.h"
#include "Math/vector_resize.h"
#include "Math/random.h"
#include "Collision/map_collision.h"
#include "Collision/hit_area_find.h"
#include "Math/vector_length_xz.h"
#include "fixed_divide_and_square_root.h"
#include "Character/character_handle.h"
#include "Map/map_special.h"
#include "Map/spawn_slot.h"
#include "Camera/map_camera.h"
#include "Effect/emitter_alloc.h"
#include "Effect/effect_emitter.h"
#include "Map/map_screen_position.h"
#include "Collision/coll_common.h"
#include "Collision/hit_area.h"
#include "Collision/wall_moves_and_map_bg.h"
#include "Collision/wall_sweep.h"
#include "Save/game_data.h"
#include "Map/map.h"
#include "Map/map_size_get.h"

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


BOOL ShouldSkipUpdate(Player *character);
void KeepPlayerHeldInput(Player *character);
void IgnorePlayerHeldInput(Player *character);
BOOL IsMemberRecallAllowed(Player *character);


void SetCharacterHeading(Player *character, s32 heading);



struct RideData {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ const char *mPath;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ u16 mUnk_0a;
};

void StartLandingFgm(MapFgmHandle *handles);
void StartFallFgm(MapFgmHandle *handles);
void StartJumpFgm(MapFgmHandle *handles);


s32 FindFreeSide(Player *character, Vec3 *position, Vec3 *direction);
s32 GetLadderStepFgm(s32 terrain);
BOOL IsOffLadder(Player *character);


inline s32 WrapPlayerHeading(s32 heading) {
    if (heading > RADIANS_HALF_TURN) {
        heading = heading - ((heading + RADIANS_HALF_TURN) / RADIANS_FULL_TURN) * RADIANS_FULL_TURN;
    } else if (heading < -RADIANS_HALF_TURN) {
        heading = heading +
                  (((heading < 0) ? -heading : heading) + RADIANS_HALF_TURN) / RADIANS_FULL_TURN * RADIANS_FULL_TURN;
    }
    return heading;
}

#define MEMBER_RECALL_DELAY_FRAMES 120

void UpdateNpcWallPass(Player *npc);

void EnterDelayedSlideInState(Player *self, s32 startDelay, s32 endDelay);
void EnterExitWalkState(Player *self, Vec3 *goal, s32 riseHeight, s32 startDelay, s32 hideDelay);

struct TerrainStepEffects {
    /* 0x00 */ u16 mFirstEffectId;
    /* 0x02 */ u16 mSecondEffectId;
};

void SpawnSurfaceEffect(EffectHandle *handle, Player *character, s32 height, BOOL isRiding);
void NopSpawnLandingEffects(Map *map, Vec3 *position);
void SpawnStepEffects(Map *map, Vec3 *position, s32 heading);

struct MapChangeOption {
    /* 00 */ u8 pad_00[0xa];
    /* 0a */ u16 mMapId;
    /* 0c */ const char *mRecordName;
};

struct MapChangeSpawnView {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ MapChangeOption *mOption;
};

BOOL TryPassTriggersAndMapEntries(Player *character, Vec3 *oldPos, Vec3 *newPos);
BOOL PushPlayerOutOfCharacters(Player *character, Vec3 *newPosition, Vec3 *pushedPosition);
BOOL PopRecentPosition(Player *character, Vec3 *position);
void PushRecentPosition(Player *character, Vec3 *position);
BOOL MoveAndSlideToFreeSide(Player *character, Vec3 pos, Vec3 target, Vec3 *result);
s32 GetCharacterDrawAlpha(Player *character);
void UpdateCharacterAfterMove(Player *character);

s32 GetPlayerVecLength(Vec3 *vector);
void SetPlayerVecDifference(Vec3 *dest, Vec3 *from, Vec3 *amount);
void SetScaledPlayerVec(Vec3 *dest, Vec3 *source, s32 scale);
void CopyPlayerMoveVec(Vec3 *dest, Vec3 *source);
s32 GetPlayerVecDotProduct(Vec3 *left, Vec3 *right);
void CopyPlayerVelocity(Vec3 *dest, Vec3 *source);
