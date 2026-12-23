#pragma once

#include "types.h"
#include "Sprite/obj_base.h"
#include "Sprite/obj.h"
#include "Character/character_mgr.h"
#include "Sprite/obj_mgr_bits.h"

void FreeObjMatrix(Obj *obj);
void SetObjMatrix(Obj *obj, s32 *values);

typedef struct ObjMatrix {
    /* 0x00 */ ObjEntry mEntries[4];
} ObjMatrix;

struct Obj;

void SetSubObjDesc(Obj *obj, u8 *desc, u32 paletteCount, BOOL upload);
void SetMainObjDesc(Obj *obj, u8 *desc, u32 paletteCount, BOOL upload);

void QueueSubObjPalette(Obj *obj, void *data, u16 size);
void QueueMainObjPalette(Obj *obj, void *data, u16 size);
void QueueSubObjChars(Obj *obj, void *data, u32 size);
void QueueMainObjChars(Obj *obj, void *data, u32 size);

u32 GetObjSizeBits(u32 firstCode, u32 secondCode);

void FreeObjPaletteVram(Obj *obj);
void FreeObjCharsVram(Obj *obj);

BOOL IsObjParked(Obj *obj);
void SetObjAttrBits(Obj *obj, s32 bits);

void ResetObjAnim(Obj *obj);

void SetObjPriority(Obj *obj, s32 priority);
s32 GetObjY(Obj *obj);
void SetObjPositionVec(Obj *obj, Vec3 *pos);
void SetObjReverseParts(Obj *obj, BOOL reverse);
void SetObjAnimPaused(Obj *obj, BOOL paused);
s32 GetObjX(Obj *obj);
void SetObjPosition(Obj *obj, s32 posX, s32 posY);

void SetObjParked(Obj *obj, BOOL parked);

BOOL IsObjAnimFinished(Obj *obj);

void SetObjDesc(Obj *obj, u8 *desc, u32 paletteCount, BOOL upload);

u8 GetObjAnim(Obj *obj);

BOOL ListHasSamePalette(Obj *obj, Obj *other);
BOOL ListHasSameChars(Obj *obj, Obj *other);

BOOL IsObjPaletteShared(Obj *obj);
BOOL IsObjCharsShared(Obj *obj);

void UnlinkObj(Obj *obj);

void LinkObjAtTail(Obj *obj, Obj **head, Obj **tail);
void LinkObjAtHead(Obj *obj, Obj **head, Obj **tail);

Obj **GetObjTail(Obj *obj);
Obj **GetParkedObjTail(Obj *obj);
Obj **GetObjHead(Obj *obj);
Obj **GetParkedObjHead(Obj *obj);
