#pragma once

#include "types.h"
#include "main/code_020b0820.h"

struct Unk02003260A;
class Map;
struct Unk02007048B;
struct Unk020054e0B;
struct Unk02040018R;
class Unk020519ccG;
struct Unk020af558A;
struct ItemTable;
class UnkStruct_02007bc4;
class Item;
class UnkStruct_B;

void UpdateEffectOrbit(Unk020af558A *orbit);
void UpdateItemFlash(Unk020519ccG *list);
void DrawAllItems(Unk020519ccG *list);
void func_020afacc(Unk020519ccG *list);
void UpdateAllItems(Unk020519ccG *list);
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
