#pragma once

#include "types.h"
#include "Graphics/shadow_settings.h"
#include "Player/player_states_and_movement.h"
#include "Player/player_pad.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "Character/character_mgr.h"
#include "Character/character.h"
#include "Character/character_talk.h"
#include "Math/vector_arithmetic.h"
#include "Sprite/billboard.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Sprite/billboard_animator.h"
#include "File/data_file_cache.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "fixed_vector_operations.h"
#include "fixed_arctangent.h"
#include "Math/vector_resize.h"
#include "Math/random.h"
#include "Collision/map_collision.h"
#include "Math/vector_length_xz.h"
#include "fixed_divide_and_square_root.h"
#include "Character/character_handle.h"
#include "Map/map_special.h"
#include "Map/spawn_slot.h"
#include "Camera/map_camera.h"
#include "Effect/effect_handle.h"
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

struct PlayerJumpData {
    /* 0x00 */ u16 mAngleLimit;
    /* 0x02 */ u16 mStartDelayFrameCount;
    /* 0x04 */ u16 mRiseSpeed;
    /* 0x06 */ u16 mGravity;
    /* 0x08 */ u16 mLandingFrameCount;
    /* 0x0a */ u8 mShiftCellsZ;
    /* 0x0b */ u8 mDistanceCells;
};

struct PlayerParams {
    /* 0x00 */ u16 mTurnDegrees;
    /* 0x02 */ u16 mSpeedEaseLimit;
    /* 0x04 */ u16 mWalkAccel;
    /* 0x06 */ u16 mWalkDecel;
    /* 0x08 */ u16 mWalkSpeedMax;
    /* 0x0a */ u16 mRunAccel;
    /* 0x0c */ u16 mRunDecel;
    /* 0x0e */ u16 mRunSpeedMax;
    /* 0x10 */ u8 mUnk_10[0x4];
    /* 0x14 */ u16 mDodoTurnDegrees;
    /* 0x16 */ u16 mDodoSpeedEaseLimit;
    /* 0x18 */ u16 mDodoWalkAccel;
    /* 0x1a */ u16 mDodoWalkDecel;
    /* 0x1c */ u16 mDodoWalkSpeedMax;
    /* 0x1e */ u16 mDodoRunAccel;
    /* 0x20 */ u16 mDodoRunDecel;
    /* 0x22 */ u16 mDodoRunSpeedMax;
    /* 0x24 */ u16 mDodoProbeRadius;
    /* 0x26 */ u16 mDodoBodyRadius;
    /* 0x28 */ u16 mDodorioTurnDegrees;
    /* 0x2a */ u16 mDodorioSpeedEaseLimit;
    /* 0x2c */ u16 mDodorioWalkAccel;
    /* 0x2e */ u16 mDodorioWalkDecel;
    /* 0x30 */ u16 mDodorioWalkSpeedMax;
    /* 0x32 */ u16 mDodorioRunAccel;
    /* 0x34 */ u16 mDodorioRunDecel;
    /* 0x36 */ u16 mDodorioRunSpeedMax;
    /* 0x38 */ u16 mDodorioProbeRadius;
    /* 0x3a */ u16 mDodorioBodyRadius;
    /* 0x3c */ u16 mLaplaceTurnDegrees;
    /* 0x3e */ u16 mLaplaceSpeedEaseLimit;
    /* 0x40 */ u16 mLaplaceWalkAccel;
    /* 0x42 */ u16 mLaplaceWalkDecel;
    /* 0x44 */ u16 mLaplaceWalkSpeedMax;
    /* 0x46 */ u16 mLaplaceRunAccel;
    /* 0x48 */ u16 mLaplaceRunDecel;
    /* 0x4a */ u16 mLaplaceRunSpeedMax;
    /* 0x4c */ u16 mLaplaceProbeRadius;
    /* 0x4e */ u16 mLaplaceBodyRadius;
    /* 0x50 */ u8 mUnk_50[0x2];
    /* 0x52 */ u16 mRide4SpeedEaseLimit;
    /* 0x54 */ u16 mRide4WalkAccel;
    /* 0x56 */ u16 mRide4WalkDecel;
    /* 0x58 */ u16 mRide4WalkSpeedMax;
    /* 0x5a */ u16 mRide4RunAccel;
    /* 0x5c */ u16 mRide4RunDecel;
    /* 0x5e */ u16 mRide4RunSpeedMax;
    /* 0x60 */ u16 mRide4ProbeRadius;
    /* 0x62 */ u16 mRide4BodyRadius;
    /* 0x64 */ PlayerJumpData mJumpData[2];
    /* 0x7c */ u16 mGravity;
    /* 0x7e */ u16 mLandingFrameCount;
    /* 0x80 */ u8 mUnk_80[0x4];
    /* 0x84 */ u16 mLadderSpeed;
    /* 0x86 */ u16 mLadderAnimRatePercent;
    /* 0x88 */ u8 mUnk_88[0x4];
    /* 0x8c */ u16 mState48HoldFrameCount;
    /* 0x8e */ u8 pad_8e[0x2];
    /* 0x90 */ u16 mState48PushSpeed;
    /* 0x92 */ u16 mState48RiseSpeed;
    /* 0x94 */ u8 mUnk_94[0x2];
    /* 0x96 */ u16 mState48InvincibleFrameCount;
    /* 0x98 */ u16 mState49HoldFrameCount;
    /* 0x9a */ u8 pad_9a[0x2];
    /* 0x9c */ u16 mState49PushSpeed;
    /* 0x9e */ u16 mState49RiseSpeed;
    /* 0xa0 */ u8 mUnk_a0[0x2];
    /* 0xa2 */ u16 mState49InvincibleFrameCount;
    /* 0xa4 */ u16 mKnockbackHoldFrameCount;
    /* 0xa6 */ u16 mKnockbackScalePercent;
    /* 0xa8 */ u16 mKnockbackSpeed;
    /* 0xaa */ u16 mKnockbackRiseSpeed;
    /* 0xac */ u16 mKnockbackGravity;
    /* 0xae */ u16 mKnockbackInvincibleFrameCount;
    /* 0xb0 */ u16 mStatusHitHoldFrameCount;
    /* 0xb2 */ u8 pad_b2[0x2];
    /* 0xb4 */ u16 mStatusHitSpeed;
    /* 0xb6 */ u16 mStatusHitRiseSpeed;
    /* 0xb8 */ u16 mStatusHitGravity;
    /* 0xba */ u16 mStatusHitInvincibleFrameCount;
    /* 0xbc */ u8 pad_bc[0x2];
    /* 0xbe */ u16 mJumpMoveDecel;
    /* 0xc0 */ u8 pad_c0[4];
    /* 0xc4 */ u16 mJumpMoveGravityMax;
    /* 0xc6 */ u16 mJumpMoveInvincibleFrameCount;
    /* 0xc8 */ u16 mOccasionalMotionDelayMin;
    /* 0xca */ u16 mOccasionalMotionDelayMax;
};

struct NpcParams {
    /* 0x00 */ u8 mUnk_00[0x4];
    /* 0x04 */ u16 mCharacterIndex;
    /* 0x06 */ u16 mPaletteRow;
    /* 0x08 */ s32 mPlayerKind;
    /* 0x0c */ u16 mRandomWalkExtent;
    /* 0x0e */ u8 mUnk_0e[0x2];
    /* 0x10 */ u16 mWalkSpeedMax;
    /* 0x12 */ u8 pad_12[0x6];
};

struct CharacterTableRow {
    /* 0x00 */ const char *mPath;
    /* 0x04 */ u8 mDirectionModeIndex;
    /* 0x05 */ u8 mDrawsPartsReversed;
    /* 0x06 */ u8 mUnk_06;
    /* 0x07 */ u8 mShadowSize;
    /* 0x08 */ u8 mTouchShapeKind;
    /* 0x09 */ signed char mTouchOffsetY;
    /* 0x0a */ u8 mTouchWidth;
    /* 0x0b */ u8 mTouchHeight;
    /* 0x0c */ signed char mEffectOffsetX;
    /* 0x0d */ signed char mEffectOffsetY;
    /* 0x0e */ signed char mBodyOffsetZ;
    /* 0x0f */ u8 mBodyRadius;
    /* 0x10 */ u8 mProbeRadius;
    /* 0x11 */ u8 pad_11[0x3];
};

// Player::mState
#define PLAYER_STATE_REST 1
#define PLAYER_STATE_SECOND_POSE 2
#define PLAYER_STATE_TURN 3
#define PLAYER_STATE_WALK 4
#define PLAYER_STATE_RUN 5
#define PLAYER_STATE_RUN_DECEL 6
#define PLAYER_STATE_LADDER 7
#define PLAYER_STATE_POSE 9
#define PLAYER_STATE_HELD_POSE 10
#define PLAYER_STATE_STAND_HOLD 12
#define PLAYER_STATE_CATCH_HOLD 13
#define PLAYER_STATE_DROP_WAIT 14
#define PLAYER_STATE_DROP_FALL 15
#define PLAYER_STATE_DROP_LAND 16
#define PLAYER_STATE_FALL_HIDE 17
#define PLAYER_STATE_RIDE_WAIT 18
#define PLAYER_STATE_RIDE_MOUNT 19
#define PLAYER_STATE_RIDE_STAND 20
#define PLAYER_STATE_RIDE_WALK 21
#define PLAYER_STATE_RIDE_JUMP_OFF 22
#define PLAYER_STATE_RIDE_DAMAGE 23
#define PLAYER_STATE_LAPLACE_JUMP_ON 24
#define PLAYER_STATE_LAPLACE_JUMP_OFF 25
#define PLAYER_STATE_SLEEP 26
#define PLAYER_STATE_STAND_FACE_DOWN 27
#define PLAYER_STATE_RIDE_SPIN 28
#define PLAYER_STATE_HOVER 29
#define PLAYER_STATE_LADDER_WAIT 30
#define PLAYER_STATE_LADDER_DOWN_WAIT 31
#define PLAYER_STATE_CHARACTER_JUMP 32
#define PLAYER_STATE_LADDER_UP 34
#define PLAYER_STATE_LADDER_DOWN 35
#define PLAYER_STATE_LAUNCH 37
#define PLAYER_STATE_JUMP_START 38
#define PLAYER_STATE_JUMP 39
#define PLAYER_STATE_LANDING 40
#define PLAYER_STATE_JUMP_DOWN 41
#define PLAYER_STATE_FALL 45
#define PLAYER_STATE_DAMAGE 46
#define PLAYER_STATE_DAMAGE_FALL 47
#define PLAYER_STATE_PUSH_BACK 50
#define PLAYER_STATE_PUSH_BACK_WAIT 51
#define PLAYER_STATE_ARRIVE_WAIT 52
#define PLAYER_STATE_WALK_IN 53
#define PLAYER_STATE_SLIDE_IN 55
#define PLAYER_STATE_FADE_OUT 56
#define PLAYER_STATE_FADE_IN 57
#define PLAYER_STATE_SPIN_IN 58
#define PLAYER_STATE_SPIN_OUT 59
#define PLAYER_STATE_EXIT_WALK 60
#define PLAYER_STATE_DELAYED_SLIDE_IN 61
#define PLAYER_STATE_EXIT_WAIT 62
#define PLAYER_STATE_AUTO_RUN 63
// Player::mRideKind values
#define PLAYER_RIDE_KIND_NONE 0
#define PLAYER_RIDE_KIND_DODO 1
#define PLAYER_RIDE_KIND_DODORIO 2
#define PLAYER_RIDE_KIND_LAPLACE 3
#define PLAYER_RIDE_KIND_SUBMARINE 4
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
