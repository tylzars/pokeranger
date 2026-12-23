#pragma once

#include "types.h"
#include "Sound/fgm_handle.h"
#include "Character/character_handle_struct.h"
#include "Map/terrain_params_and_gene_lists.h"
// an object spawn that overrides nothing
#define OBJECT_SPAWN_NO_OVERRIDE 255
#include "Character/character.h"

class MapFgmList;
class MapFgmHandle;

class MapFgmList {
public:
    /* 00 */ MapFgmHandle *mHead;
    /* 04 */ s32 mVolume;

    MapFgmList(MapFgmHandle *head, s32 volume) {
        mHead = head;
        mVolume = volume;
    }
    ~MapFgmList();
};

extern MapFgmList *gMapFgmList;

s32 RemoveMapFgmHandle(MapFgmList *list, MapFgmHandle *handle);
void AddMapFgmHandle(MapFgmList *list, MapFgmHandle *handle);
void SetMapFgmListVolume(MapFgmList *list, s32 volume);
void RemoveMapFgmHandleFromList(MapFgmHandle *handle);

class MapFgmHandle : public HSN::FgmHandle {
public:
    MapFgmHandle() {
        mList = NULL;
        mPrevHandle = NULL;
        mNextHandle = NULL;
        mVolume = 0x7f;
    }
    virtual ~MapFgmHandle() {
        RemoveMapFgmHandleFromList(this);
    }
    virtual BOOL Play(s32 soundId);
    virtual BOOL Replay(s32 soundId);
    virtual void SetVolume(s32 volume);

    /* 10 */ MapFgmList *mList;
    /* 14 */ MapFgmHandle *mPrevHandle;
    /* 18 */ MapFgmHandle *mNextHandle;
    /* 1c */ s32 mVolume;
};

BOOL TryAddMapFgmHandle(MapFgmHandle *handle);
MapFgmList *GetMapFgmList();
s32 GetMapFgmVolume(MapFgmHandle *handle);
void RefreshMapFgmVolume(MapFgmHandle *handle);

class Character;
struct MapObjectSpawnParams;
struct ObjDescEntry;
class Map;
struct SaveData;
class MapItemList;
struct MapSpawnSlot;
struct MapObjectSpawn;
struct MapSpawnMgr;
struct MapObjectSpawnList;
struct PlayerSpawn;
struct CharacterSpawn;
struct ItemParam;
struct ItemDesc;
// spawn ids from this value up are character or player spawns, lower ones are object spawns
#define SPAWN_ID_CHARACTER_BASE 0x1000
s32 GetMapFgmScaledVolume(MapFgmHandle *handle);
struct MapSpawnMgr {
    MapSpawnMgr(Map *map, MapObjectSpawnList *objectSpawns, SaveData *saved);
    ~MapSpawnMgr();

    /* 00 */ s32 mGeneListSeed;
    /* 04 */ u16 mMissionProgress;
    /* 06 */ u8 pad_06[0x2];
    /* 08 */ GeneConditions mGeneConditions;
    /* 250 */ MapObjectSpawn *mObjectSpawns;
    /* 254 */ MapSpawnSlot *mObjectSlots;
    /* 258 */ u32 mObjectSpawnCount;
    /* 25c */ u32 mUsedObjectSlotCount;
    /* 260 */ u32 mObjectSlotCount;
    /* 264 */ MapSpawnSlot *mCharacterSlots;
    /* 268 */ u16 mCharacterSlotCount;
    /* 26a */ u8 pad_26a[0x2];
    /* 26c */ PlayerSpawn *mPlayerSpawns;
    /* 270 */ s32 mPlayerSpawnCount;
    /* 274 */ CharacterSpawn *mCharacterSpawns;
    /* 278 */ s32 mCharacterSpawnCount;
};

u8 GetSpawnReactionOverride(MapSpawnMgr *mgr, s32 spawnId);
void SetSpawnCaptured(MapSpawnMgr *mgr, Character *character, s32 spawnId);
s32 GetCharacterTalkScriptId(MapSpawnMgr *mgr, Character *character);
s32 GetSpawnTalkScriptId(MapSpawnMgr *mgr, s32 spawnId);
s32 GetCharacterTalkMessageId(MapSpawnMgr *mgr, Character *character);
s32 GetSpawnTalkMessageId(MapSpawnMgr *mgr, s32 spawnId);
s32 FindSpawnTypeId(MapSpawnMgr *mgr, u32 spawnCharacterId);
void SetSpawnSlotCharacter(MapSpawnMgr *mgr, Character *character, s32 spawnId);
Character *GetSpawnedCharacter(MapSpawnMgr *mgr, s32 spawnId);
s32 FindSpawnId(MapSpawnMgr *mgr, Character *character);
s32 EnableObjectSpawnSlot(MapSpawnMgr *mgr, u32 slotIndex);
s32 TakeObjectSpawnSlot(MapSpawnMgr *mgr);
BOOL IsYakumonoSpawn(MapSpawnMgr *mgr, s32 spawnId);
MapObjectSpawn *GetObjectSpawn(MapSpawnMgr *mgr, s32 spawnId);
void UpdateSpawnSlots(MapSpawnMgr *mgr, Map *map, BOOL ignoreScreen);
void AdvanceSpawnGeneConditions(MapSpawnMgr *mgr, Map *map);
void RestoreMapCharacters(MapSpawnMgr *mgr, SaveData *saved, Map *map);
Character *CreateSavedCharacter(MapSpawnMgr *mgr, SaveData *saved, u32 entryIndex, Map *map, s32 spawnId);
void RestoreSlotCharacter(MapSpawnSlot *slot, SaveData *saved, u32 entryIndex, Map *map);
void RestoreCharacter(SaveData *saved, u32 entryIndex, Character *character);
void SaveMapCharacters(MapSpawnMgr *mgr, SaveData *saved, Map *map);
BOOL TrySaveCharacter(MapSpawnMgr *mgr, SaveData *saved, u32 entryIndex, MapSpawnSlot *slot, Character *character);
void RefreshMissionProgress(MapSpawnMgr *mgr);

// Item::mState
#define ITEM_STATE_IDLE 0
#define ITEM_STATE_RISE_TO_COLLECTOR 1
#define ITEM_STATE_FLY_TO_COLLECTOR 2
class Item : public Character {
public:
    Item(MapObjectSpawnParams *spawn, Map *map, Character *collector);
    virtual ~Item();
    virtual s32 GetCharacterKind();
    virtual s32 GetCharacterId();
    virtual s32 GetNoInKind();
    virtual s32 GetSpawnId();
    virtual s32 GetNameNo();
    virtual BOOL TryStartTalkOrScript(s32 playerIndex);
    virtual void UpdateCurrentState();
    virtual ObjDescEntry **GetObjDescs();
    virtual void UpdateMoveInput();
    virtual void UpdateAnim();
    virtual void DrawCharacter();
    virtual void UpdateTouchArea();
    virtual BOOL TryTouch(s32 playerIndex, s32 mode);
    virtual void OnCollide(CollCommon *other);
    Item *GetNextItem();

    /* 480 */ MapItemList *mList;
    /* 484 */ Item *mNext;
    /* 488 */ Item *mPrev;
    /* 48c */ s32 mItemId;
    /* 490 */ s32 mState;
    /* 494 */ ItemParam *mParam;
    /* 498 */ ItemDesc *mDesc;
    /* 49c */ u16 mMapId;
    /* 49e */ s16 mSpawnId;
    /* 4a0 */ s16 mStateFrames;
    /* 4a2 */ u8 mFlashes;
    /* 4a3 */ u8 mMadeForCollector;
    /* 4a4 */ CharacterHandle mCollector;
    /* 4ac */ s32 mRiseVelocity;
    /* 4b0 */ s32 mRiseOffset;
    /* 4b4 */ ObjDescEntry *mBillboardFiles[2];
};
