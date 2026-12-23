#pragma once

#include "types.h"
#include "Character/character_mgr.h"
#include "Character/spawns_from_character.h"
#include "Mission/mission_condition.h"
#include "Map/map_special.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Save/save_file_mgr.h"
#include "Math/vector_math.h"

struct MapSpawnSlot;
struct CharacterSpawn;
struct MapObjectSpawn;
struct PlayerSpawn;
class Character;
class Pokemon;

Vec3 GetPartyPosition(s32 party);
Character *UpdatePlayerSpawnSlot(MapSpawnSlot *slot, Map *map, s32 slotId);
Item *SpawnItem(MapSpawnSlot *slot, s32 itemId, s32 x, s32 z, Map *map, s32 slotId);
Pokemon *SpawnJumpAheadPokemon(MapSpawnSlot *slot, s32 pokemonId, s32 x, s32 z, Map *map, s32 slotId, s32 direction);
Pokemon *SpawnRaisedPokemon(MapSpawnSlot *slot, s32 pokemonId, s32 x, s32 z, Map *map, s32 slotId, s32 mode,
                            s32 height);
Pokemon *SpawnPokemon(MapSpawnSlot *slot, s32 pokemonId, s32 x, s32 z, s32 degrees, Map *map, s32 slotId, s32 mode,
                      s32 direction);
Character *SpawnYakumono(MapSpawnSlot *slot, s32 yakumonoId, s32 x, s32 z, Map *map, s32 slotId, MapSpawnMgr *manager);
Character *SpawnGeneListPokemon(MapSpawnSlot *slot, MapSpawnMgr *manager, MapObjectSpawn *spawn, Map *map, s32 slotId);
void InitGeneListSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, MapObjectSpawn *spawn, Map *map, s32 slotId);
MapSpawnSlot *InitCharacterSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, CharacterSpawn *spawn, Map *map,
                                     s32 slotId);
MapSpawnSlot *InitPlayerSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, PlayerSpawn *spawn, Map *map, s32 slotId);
MapSpawnSlot *InitObjectSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, MapObjectSpawn *spawn, Map *map,
                                  s32 slotId);
void InitEmptySpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, Map *map, s32 slotId);
BOOL CheckSpawnSlotPosition(MapSpawnSlot *slot, Map *map, s32 x, s32 z);
s32 GetAngleFromDegrees(s32 degrees);
s32 GetDirectionAngle(s32 direction);

// mHomeAreaMode of a spawn option
#define SPAWN_HOME_AREA_IGNORED 1
#define SPAWN_HOME_AREA_KEPT 2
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
    /* 14 */ s32 mTalkMessageId;
    /* 18 */ s32 mTalkScriptId;
    /* 1c */ s32 mScriptId;
    /* 20 */ Condition mFirstCondition;
    /* 2c */ Condition mSecondCondition;
    /* 38 */ Condition mThirdCondition;
    /* 44 */ Condition mFourthCondition;
};
#define SPAWN_KIND_GENE_LIST 2
// CharacterSpawn::mFlags
#define SPAWN_FLAG_STARTS_HIDDEN 1
#define SPAWN_FLAG_DISABLED 4
#define SPAWN_FLAG_NOT_REMOVABLE 8
#define SPAWN_FLAG_KEEPS_HOME_AREA 0x10
#define SPAWN_FLAG_IGNORES_HOME_AREA 0x20
#define SPAWN_FLAG_STARTS_HOVERING 0x40
#define SPAWN_FLAG_STARTS_RIDING 0x80
#define SPAWN_FLAG_NOT_SHOWN_ON_MAP 0x100

struct CharacterSpawn {
    /* 00 */ u16 mPlayerId;
    /* 02 */ u16 mPokemonId;
    /* 04 */ u16 mYakumonoId;
    /* 06 */ u16 mItemId;
    /* 08 */ u16 mSpawnCharacterId;
    /* 0a */ u16 mMapId;
    /* 0c */ u16 mX;
    /* 0e */ u16 mZ;
    /* 10 */ s16 mHeadingDegrees;
    /* 12 */ u16 mFlags;
    /* 14 */ s32 mTalkMessageId;
    /* 18 */ s32 mAltTalkMessageId;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mTalkScriptId;
    /* 28 */ s32 mScriptId;
    /* 2c */ Condition mFirstCondition;
    /* 38 */ Condition mSecondCondition;
    /* 44 */ Condition mThirdCondition;
    /* 50 */ Condition mFourthCondition;
};

struct MapSpawnSlot {
    MapSpawnSlot();
    ~MapSpawnSlot();

    /* 00 */ PlayerSpawn *mPlayerSpawn;
    /* 04 */ CharacterSpawn *mCharacterSpawn;
    /* 08 */ u8 pad_08[0x4];
    /* 0c */ u8 mNeedsRepick;
    /* 0d */ u8 mEnabled;
    /* 0e */ u16 mRespawnTimer;
    /* 10 */ s16 mSpawnId;
    /* 12 */ u16 mPokemonId;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mSpawnCharacterId;
    /* 18 */ u16 mScriptId;
    /* 1a */ u8 pad_1a[0x2];
    /* 1c */ CharacterHandle mCharacter;
};
// MapObjectSpawnOption::mStartMode values, the mode of SpawnPokemon
#define SPAWN_START_HIDDEN_WAIT 1
#define SPAWN_START_HIDDEN_WAIT_ANGLE 2
// MapObjectSpawnOption::mRaisedMode values, the mode of SpawnRaisedPokemon
#define SPAWN_RAISED_FALL 1
#define SPAWN_RAISED_FALL_ATTACK 2

struct MapObjectSpawnOption {
    /* 00 */ u8 mStartMode;
    /* 01 */ u8 mStartsInHiddenWait;
    /* 02 */ u16 mDirection;
    /* 04 */ u8 mRaisedMode;
    /* 05 */ u8 mStartsJumpingAhead;
    /* 06 */ u16 mHeight;
    /* 08 */ u8 mHomeAreaMode;
    /* 09 */ u8 pad_09[0x3];
};

struct MapObjectSpawn {
    /* 00 */ u16 mX;
    /* 02 */ u16 mZ;
    /* 04 */ u16 mSpawnCharacterId;
    /* 06 */ u16 mKind;
    /* 08 */ u8 mReactionOverride;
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

void UpdateCharacterSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, Map *map, BOOL ignoreScreen, u8 force);

static inline BOOL IsNearAnyPlayer(const Vec3 *pos) {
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

static inline BOOL IsNearAnyPlayerWrapper(const Vec3 *pos) {
    return IsNearAnyPlayer(pos);
}

static inline BOOL IsNearAnyPlayerOuterWrapper(const Vec3 *pos) {
    return IsNearAnyPlayerWrapper(pos);
}

static inline MapScreenPoint MapToScreenPoint(Map *map, s32 x, s32 y, s32 z) {
    MapScreenPoint point;
    s32 screenY = (z - map->mLookAtInMap.z - map->mOrigin.z) >> 9;
    screenY -= (y - map->mLookAtInMap.y - map->mOrigin.y) >> 9;
    point.mX = ((x - map->mLookAtInMap.x - map->mOrigin.x) >> 9) + 128;
    point.mY = screenY + 96;
    return point;
}

static inline BOOL IsPointNearScreen(const MapScreenPoint &point) {
    if (point.mX < -64 || point.mX > 320 || point.mY < -64 || point.mY > 256) {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL IsXyzNearScreen(Map *map, s32 x, s32 y, s32 z) {
    if (map != NULL) {
        return IsPointNearScreen(MapToScreenPoint(map, x, y, z));
    }
    return FALSE;
}

static inline BOOL IsVecNearScreen(Map *map, const Vec3 *pos) {
    if (map != NULL) {
        return IsPointNearScreen(MapToScreenPoint(map, pos->x, pos->y, pos->z));
    }
    return FALSE;
}

static inline BOOL IsMapPointNearScreen(Map *map, s32 offsetX, s32 offsetZ) {
    if (map != NULL) {
        Vec3 point = map->mOrigin;
        point.x += offsetX << 9;
        point.y = 0;
        point.z += offsetZ << 9;
        return IsXyzNearScreen(map, point.x, point.y, point.z);
    }
    return FALSE;
}

void UpdateObjectSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, MapObjectSpawn *spawn, Map *map, BOOL force);
