#pragma once

#include "types.h"
#include "main/code_020b0820.h"
#include "main/code_0206a318.h"
#include "main/code_020655e0.h"
#include "main/code_0206b4ac.h"
#include "main/code_02003260G.h"
#include "main/code_020b7ac8.h"

// mDepthMode of an item description: where a lying item sorts.
#define ITEM_DEPTH_MODE_LOWERED 0
#define ITEM_DEPTH_MODE_POSITION 1
class Character;
class Map;
struct ObjDescEntry;
struct ObjDescName;
struct MapObjectSpawnParams;
class MapItemList;
struct ItemTable;
class Player;
class Item;

struct EffectOrbitSlot {
    EffectOrbitSlot() {
        mEffect.mEmitter = NULL;
        mEffect.mSerial = 0;
    }

    /* 00 */ EffectHandle mEffect;
};

struct EffectOrbitCharacterHandle : public CharacterHandle {
    EffectOrbitCharacterHandle() {
        mCharacter = 0;
    }
};

// Effects that appear around a character one after another, circle it and close in on it.
struct EffectOrbit {
    EffectOrbit();
    ~EffectOrbit();

    /* 00 */ EffectOrbitSlot mSlots[20];
    /* a0 */ EffectOrbitCharacterHandle mCharacter;
    /* a8 */ HSN::FgmHandle mFgm;
    /* b8 */ u32 mOrbitFrames;
    /* bc */ s16 mCount;
    /* be */ u16 mAngleSpacing;
    /* c0 */ u32 mSpiralEndFrame;
};

void StopEffectOrbit(EffectOrbit *orbit);
BOOL IsEffectOrbitPast60Frames(EffectOrbit *orbit);
BOOL IsEffectOrbitFinished(EffectOrbit *orbit);
void StartEffectOrbit(EffectOrbit *orbit, Character *character, u32 count);
void UpdateEffectOrbit(EffectOrbit *orbit);
void UpdateItemFlash(MapItemList *list);
void DrawAllItems(MapItemList *list);
void AnimateAllItems(MapItemList *list);
void UpdateAllItems(MapItemList *list);
void PickUpItem(Item *item, Player *player);
void GiveItemToPlayer(Item *item, Player *player);
s32 GetItemCollisionRadius(Item *item);

typedef struct ItemDesc {
    /* 00 */ const char *mDataFileName;
    /* 04 */ s32 mPaletteRow;
    /* 08 */ u8 pad_08[0x8];
    /* 10 */ u8 mDepthMode;
    /* 11 */ u8 mTouchShape;
    /* 12 */ u8 mTouchWidth;
    /* 13 */ u8 mTouchHeight;
    /* 14 */ u8 mCollisionRadius;
} ItemDesc;
