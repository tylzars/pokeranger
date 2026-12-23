#pragma once

#include "types.h"
#include "main/code_02003260.h"
#include "main/code_02040018.h"
#include "main/code_0201c184.h"
#include "main/code_0205b6a0.h"
#include "main/code_0205a898.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02001afc.h"
#define SPAWN_RESPAWN_FRAMES 0x708
#define SPAWN_KIND_YAKUMONO 0
#define SPAWN_KIND_POKEMON 1
#define SPAWN_KIND_ITEM 5
#define SPAWN_HAS_START 1
#define SPAWN_HAS_END 2

struct PlayerSpawn {
    /* 00 */ s32 mPlayerId;
    /* 04 */ s32 mMapId;
    /* 08 */ s32 mX;
    /* 0c */ s32 mZ;
    /* 10 */ s16 mHeadingDegrees;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mScriptId;
    /* 20 */ Condition mFirstCondition;
    /* 2c */ Condition mSecondCondition;
    /* 38 */ Condition mThirdCondition;
    /* 44 */ Condition mFourthCondition;
};

struct Unk02059db8K {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 mUnk_03;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 pad_06[0x2];
    /* 08 */ u32 mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
};

struct Unk02059db8I {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 mUnk_06;
    /* 07 */ u8 mUnk_07;
    /* 08 */ Unk02059db8K mUnk_08[36];
};

struct CharacterSpawn {
    /* 00 */ u16 mPlayerId;
    /* 02 */ u16 mPokemonId;
    /* 04 */ u16 mYakumonoId;
    /* 06 */ u16 mItemId;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mMapId;
    /* 0c */ u16 mX;
    /* 0e */ u16 mZ;
    /* 10 */ s16 mHeadingDegrees;
    /* 12 */ u16 mFlags;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 pad_1c[0x8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mScriptId;
    /* 2c */ Condition mFirstCondition;
    /* 38 */ Condition mSecondCondition;
    /* 44 */ Condition mThirdCondition;
    /* 50 */ Condition mFourthCondition;
};

struct MapSpawnSlot {
    /* 00 */ PlayerSpawn *mPlayerSpawn;
    /* 04 */ CharacterSpawn *mCharacterSpawn;
    /* 08 */ u8 pad_08[0x4];
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mEnabled;
    /* 0e */ u16 mRespawnTimer;
    /* 10 */ s16 mSpawnId;
    /* 12 */ u16 mPokemonId;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
    /* 18 */ u16 mScriptId;
    /* 1a */ u8 pad_1a[0x2];
    /* 1c */ Unk02003260G mCharacter;
};

struct MapObjectSpawnOption {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u16 mHeight;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 pad_09[0x3];
};

struct MapObjectSpawn {
    /* 00 */ u16 mX;
    /* 02 */ u16 mZ;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mKind;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mProgressBounds;
    /* 0a */ u8 mStartProgress;
    /* 0b */ u8 mEndProgress;
    /* 0c */ s32 mId;
    /* 10 */ MapObjectSpawnOption *mOption;
};

struct MapScreenPoint {
    /* 00 */ s32 mX;
    /* 04 */ s32 mY;
};

struct MapObjectSpawnList {
    /* 00 */ MapObjectSpawn *mEntries;
    /* 04 */ u32 mCount;
};

struct MapSpawnMgr {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u16 mMissionProgress;
    /* 06 */ u8 mUnk_06[0x2];
    /* 08 */ Unk02059db8I mUnk_08;
    /* 250 */ MapObjectSpawn *mObjectSpawns;
    /* 254 */ MapSpawnSlot *mObjectSlots;
    /* 258 */ u32 mObjectSpawnCount;
    /* 25c */ u32 mUnk_25c;
    /* 260 */ u32 mObjectSlotCount;
    /* 264 */ MapSpawnSlot *mCharacterSlots;
    /* 268 */ u16 mCharacterSlotCount;
    /* 26a */ u8 mUnk_26a[0x2];
    /* 26c */ PlayerSpawn *mPlayerSpawns;
    /* 270 */ s32 mPlayerSpawnCount;
    /* 274 */ CharacterSpawn *mCharacterSpawns;
    /* 278 */ s32 mCharacterSpawnCount;
};

void UpdateCharacterSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, Unk02040018E *map, s32 ignoreScreen, u8 force);

static inline void SubtractVec(Vec3 *vec, const Vec3 *subtracted) {
    Vec3 copy;
    copy.x = subtracted->x;
    copy.y = subtracted->y;
    copy.z = subtracted->z;
    SubtractFromVec(vec, &copy);
}

static inline s32 IsNearAnyPlayer(const Vec3 *pos) {
    s32 i;
    s32 playerCount = gGameData->mPlayerCount;
    for (i = 0; i < playerCount; i++) {
        Vec3 offset;
        offset = GetPartyPosition(i);
        SubtractVec(&offset, pos);
        s32 distance = offset.x;
        if (distance < 0) {
            distance = -distance;
        }
        if (distance < 0x40000) {
            distance = offset.z;
            if (distance < 0) {
                distance = -distance;
            }
            if (distance < 0x40000) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

static inline s32 IsNearAnyPlayerWrapper(const Vec3 *pos) {
    return IsNearAnyPlayer(pos);
}

static inline s32 IsNearAnyPlayerOuterWrapper(const Vec3 *pos) {
    return IsNearAnyPlayerWrapper(pos);
}

static inline MapScreenPoint MapToScreenPoint(Unk02040018E *map, s32 x, s32 y, s32 z) {
    MapScreenPoint point;
    s32 screenY = (z - map->mUnk_1a10.z - map->mUnk_19ec.z) >> 9;
    screenY -= (y - map->mUnk_1a10.y - map->mUnk_19ec.y) >> 9;
    point.mX = ((x - map->mUnk_1a10.x - map->mUnk_19ec.x) >> 9) + 128;
    point.mY = screenY + 96;
    return point;
}

static inline BOOL IsPointNearScreen(const MapScreenPoint &point) {
    if (point.mX < -64 || point.mX > 320 || point.mY < -64 || point.mY > 256) {
        return FALSE;
    }
    return TRUE;
}

static inline s32 IsXyzNearScreen(Unk02040018E *map, s32 x, s32 y, s32 z) {
    if (map != NULL) {
        return IsPointNearScreen(MapToScreenPoint(map, x, y, z));
    }
    return FALSE;
}

static inline s32 IsVecNearScreen(Unk02040018E *map, const Vec3 *pos) {
    if (map != NULL) {
        return IsPointNearScreen(MapToScreenPoint(map, pos->x, pos->y, pos->z));
    }
    return FALSE;
}
