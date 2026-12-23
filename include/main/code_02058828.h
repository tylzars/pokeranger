#pragma once

#include "types.h"
#include "main/code_020027b8.h"
#include "main/code_02003260G.h"
#include "main/code_02002398.h"

class MapFgmList;

int RemoveMapFgmHandle(MapFgmList *list, MapFgmHandle *handle);
void AddMapFgmHandle(MapFgmList *list, MapFgmHandle *handle);
void SetMapFgmListVolume(MapFgmList *list, s32 volume);
void RemoveMapFgmHandleFromList(MapFgmHandle *handle);
BOOL TryAddMapFgmHandle(MapFgmHandle *handle);
MapFgmList *GetMapFgmList();
s32 GetMapFgmVolume(MapFgmHandle *handle);
void RefreshMapFgmVolume(MapFgmHandle *handle);

struct Unk02003260A;
struct Unk02040018R;
struct ObjDescEntry;
class Map;
struct Unk020519ccB;
class Unk020519ccG;
struct MapSpawnSlot;
struct MapObjectSpawn;
struct MapSpawnMgr;
struct MapObjectSpawnList;
struct ItemParam;
struct Unk020f4fc8D;
// spawn ids from this value up are character or player spawns, lower ones are object spawns
#define SPAWN_ID_CHARACTER_BASE 0x1000
s32 GetMapFgmScaledVolume(MapFgmHandle *handle);
u8 func_020589d4(MapSpawnMgr *mgr, s32 spawnId);
void SetSpawnCaptured(MapSpawnMgr *mgr, Unk02003260A *character, s32 spawnId);
s32 GetCharacterTalkScriptId(MapSpawnMgr *mgr, Unk02003260A *character);
s32 GetSpawnTalkScriptId(MapSpawnMgr *mgr, s32 spawnId);
s32 GetCharacterTalkMessageId(MapSpawnMgr *mgr, Unk02003260A *character);
s32 GetSpawnTalkMessageId(MapSpawnMgr *mgr, s32 spawnId);
s32 FindSpawnTypeId(MapSpawnMgr *mgr, u32 characterId);
void SetSpawnSlotCharacter(MapSpawnMgr *mgr, Unk02003260A *character, s32 spawnId);
Unk02003260A *GetSpawnedCharacter(MapSpawnMgr *mgr, s32 spawnId);
s32 FindSpawnId(MapSpawnMgr *mgr, Unk02003260A *character);
s32 EnableObjectSpawnSlot(MapSpawnMgr *mgr, u32 slotIndex);
s32 TakeObjectSpawnSlot(MapSpawnMgr *mgr);
BOOL IsYakumonoSpawn(MapSpawnMgr *mgr, s32 spawnId);
MapObjectSpawn *GetObjectSpawn(MapSpawnMgr *mgr, s32 spawnId);
void UpdateSpawnSlots(MapSpawnMgr *mgr, Map *map, s32 ignoreScreen);
void AdvanceSpawnGeneConditions(MapSpawnMgr *mgr, Map *map);
void RestoreMapCharacters(MapSpawnMgr *mgr, Unk020519ccB *saved, Map *map);
Unk02003260A *CreateSavedCharacter(MapSpawnMgr *mgr, Unk020519ccB *saved, u32 entryIndex, Map *map, s32 spawnId);
void RestoreSlotCharacter(MapSpawnSlot *slot, Unk020519ccB *saved, u32 entryIndex, Map *map);
void RestoreCharacter(Unk020519ccB *saved, u32 entryIndex, Unk02003260A *character);
void SaveMapCharacters(MapSpawnMgr *mgr, Unk020519ccB *saved, Map *map);
s32 TrySaveCharacter(MapSpawnMgr *mgr, Unk020519ccB *saved, u32 entryIndex, MapSpawnSlot *slot,
                     Unk02003260A *character);
MapSpawnMgr *DestructMapSpawnMgr(MapSpawnMgr *mgr);
MapSpawnMgr *ConstructMapSpawnMgr(MapSpawnMgr *mgr, Map *map, MapObjectSpawnList *objectSpawns, Unk020519ccB *saved);
void RefreshMissionProgress(MapSpawnMgr *mgr);

class Item : public Character {
public:
    Item(Unk02040018R *b, Map *c, Unk02003260A *d);
    virtual ~Item();
    virtual s32 func_02002290();
    virtual s32 func_020022a4();
    virtual s32 func_020022cc();
    virtual s32 func_020022e4();
    virtual s32 func_020022f0();
    virtual s32 func_02003e88(s32 a);
    virtual void func_020023b8();
    virtual ObjDescEntry **func_020023fc();
    virtual void func_02002430();
    virtual void func_020045d4();
    virtual void func_0200455c();
    virtual void UpdateTouchArea();
    virtual s32 TryTouch(s32 a, s32 b);
    virtual void func_v2(CollCommon *b);

    /* 480 */ Unk020519ccG *mList;
    /* 484 */ Unk02003260A *mNext;
    /* 488 */ Unk02003260A *mPrev;
    /* 48c */ s32 mItemId;
    /* 490 */ s32 mState;
    /* 494 */ ItemParam *mParam;
    /* 498 */ Unk020f4fc8D *mDesc;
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
