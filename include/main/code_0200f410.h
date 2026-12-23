#pragma once

#include "types.h"
#include "main/code_02090a0c.h"
#include "main/code_02007bc4.h"
#include "main/code_02014158.h"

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

#include "main/code_020027b8.h"

BOOL ShouldSkipUpdate(Player *character);
void KeepPlayerHeldInput(Player *character);
void IgnorePlayerHeldInput(Player *character);
BOOL IsMemberRecallAllowed(Player *character);

#include "main/code_02003260.h"

void SetCharacterHeading(Player *character, s32 heading);

#include "main/code_02002398.h"

#include "main/code_02003e88.h"
#include "main/code_020054e0.h"
#include "main/code_020b132c.h"
#include "main/code_02006dbc.h"
#include "main/code_02006e80.h"
#include "main/code_02005420.h"
#include "main/code_02005450.h"
#include "main/code_020070c8.h"
#include "main/code_020071b0.h"
#include "main/code_020079b0.h"
#include "main/code_02007960.h"
#include "main/code_02064440.h"
#include "main/code_02004058.h"
#include "main/code_0200405c.h"
#include "main/code_02040018.h"
#include "main/code_020346f0.h"
#include "fixed_vector_math_4.h"
#include "code_020c1b28.h"

struct RideData {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ const char *mPath;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ u16 mUnk_0a;
};

void StartLandingFgm(MapFgmHandle *handles);
void StartFallFgm(MapFgmHandle *handles);
void StartJumpFgm(MapFgmHandle *handles);

#include "main/code_02004f14.h"
#include "main/code_02005008.h"
#include "main/code_020051a8.h"
#include "main/code_0200cd7c.h"
#include "main/code_0200e998.h"
#include "main/code_020b12fc.h"
#include "main/code_020b2bd4.h"
#include "main/code_02058510.h"
#include "main/code_0206549c.h"

s32 FindFreeSide(Player *character, Vec3 *position, Vec3 *direction);
s32 GetLadderStepFgm(s32 terrain);
BOOL IsOffLadder(Player *character);

#include "main/code_020b126c.h"
#include "code_020c1734.h"

inline s32 WrapPlayerHeading(s32 heading) {
    if (heading > RADIANS_HALF_TURN) {
        heading = heading - ((heading + RADIANS_HALF_TURN) / RADIANS_FULL_TURN) * RADIANS_FULL_TURN;
    } else if (heading < -RADIANS_HALF_TURN) {
        heading = heading +
                  (((heading < 0) ? -heading : heading) + RADIANS_HALF_TURN) / RADIANS_FULL_TURN * RADIANS_FULL_TURN;
    }
    return heading;
}
