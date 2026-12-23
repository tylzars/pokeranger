#pragma once

#include "types.h"
#include "main/code_020b0820.h"
#include "main/code_0206a318.h"
#include "main/code_020655e0.h"
#include "main/code_0206b4ac.h"
#include "main/code_02003260G.h"
#include "main/code_020b7ac8.h"

struct Unk02003260A;
class Map;
struct ObjDescEntry;
struct ObjDescName;
struct MapObjectSpawnParams;
class MapItemList;
struct ItemTable;
class UnkStruct_02007bc4;
class Item;
class UnkStruct_B;

struct EffectOrbitSlot {
    EffectOrbitSlot() {
        mEffect.mUnk_00 = 0;
        mEffect.mUnk_04 = 0;
    }

    union {
        /* 00 */ Unk0206a318C mEffect;
        /* 00 */ Unk020655e0C mUnk_00_b;
    };
};

struct EffectOrbitCharacterHandle : public CharacterHandle {
    EffectOrbitCharacterHandle() {
        mCharacter = 0;
    }
};

// Effects that appear around a character one after another, circle it and close in on it.
struct Unk020af558A {
    Unk020af558A();
    ~Unk020af558A();

    /* 00 */ EffectOrbitSlot mSlots[20];
    /* a0 */ EffectOrbitCharacterHandle mCharacter;
    /* a8 */ HSN::FgmHandle mFgm;
    /* b8 */ u32 mOrbitFrames;
    /* bc */ s16 mCount;
    /* be */ u16 mAngleSpacing;
    /* c0 */ u32 mSpiralEndFrame;
};

void StopEffectOrbit(Unk020af558A *orbit);
BOOL IsEffectOrbitPast60Frames(Unk020af558A *orbit);
BOOL IsEffectOrbitFinished(Unk020af558A *orbit);
void StartEffectOrbit(Unk020af558A *orbit, Unk02003260A *character, u32 count);
void UpdateEffectOrbit(Unk020af558A *orbit);
void UpdateItemFlash(MapItemList *list);
void DrawAllItems(MapItemList *list);
void func_020afacc(MapItemList *list);
void UpdateAllItems(MapItemList *list);
void PickUpItem(Item *item, UnkStruct_02007bc4 *player);
void GiveItemToPlayer(Item *item, UnkStruct_02007bc4 *player);
s32 GetItemCollisionRadius(Item *item);

typedef struct Unk020f4fc8D {
    /* 00 */ const char *mDataFileName;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 pad_08[0x8];
    /* 10 */ u8 mDepthMode;
    /* 11 */ u8 mTouchShape;
    /* 12 */ u8 mTouchWidth;
    /* 13 */ u8 mTouchHeight;
    /* 14 */ u8 mCollisionRadius;
} Unk020f4fc8D;
