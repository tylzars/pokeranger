#include "Sprite/obj.h"
#include "Sprite/obj_list_ends.h"
#include "Mode/mode_mgr_classes.h"
#include "Sprite/obj_list_link.h"
#include "Sprite/obj_unlink.h"
#include "Sprite/anim_player_construct.h"
#include "Sprite/obj_matrix.h"
#include "Sprite/obj_matrix_read.h"
#include "Sprite/obj_list_vram_search.h"
#include "Sprite/obj_vram_shared.h"
#include "Graphics/obj_chars_vram_mgr.h"
#include "Graphics/obj_palette_vram_mgr.h"
#include "Sprite/obj_anim_set_get.h"
#include "Sprite/anim_player_set.h"
#include "Menu/menu_screens.h"
#include "Sprite/obj_set_desc.h"
#include "Sprite/obj_set_main_sub_desc.h"
#include "Sprite/obj_anim_finished.h"
#include "Sprite/obj_park.h"
#include "Sprite/obj_position_and_draw_settings.h"
#include "Sprite/obj_anim_rewind.h"
#include "Sprite/obj_anim_reset.h"
#include "Sprite/obj_attr_bits_and_parked.h"
#include "Sprite/obj_vram_free.h"
#include "Sprite/obj_size_bits.h"
#include "Sprite/obj_vram_queue.h"
#include "code_020c5034.h"
#include "code_020c4fd4.h"
#include "Graphics/call_queue.h"
#include "Sprite/obj_draw.h"
#include "types.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/character_and_billboard.h"
#include "Sprite/capture_and_obj_draw.h"
#include "Sprite/obj_mgr_bits.h"

#pragma thumb off

Obj **GetParkedObjHead(Obj *obj) {
    return &GetObjMgr(obj)->mParkedObjHead;
}

Obj **GetObjHead(Obj *obj) {
    return &GetObjMgr(obj)->mObjHead;
}

Obj **GetParkedObjTail(Obj *obj) {
    return &GetObjMgr(obj)->mParkedObjTail;
}

Obj **GetObjTail(Obj *obj) {
    return &GetObjMgr(obj)->mObjTail;
}

void LinkObjAtHead(Obj *obj, Obj **head, Obj **tail) {
    if (*head != NULL) {
        (*head)->mPrev = obj;
        obj->mNext = *head;
    } else {
        obj->mNext = NULL;
    }
    obj->mPrev = NULL;
    *head = obj;
    if (*tail == NULL) {
        *tail = obj;
    }
}

void LinkObjAtTail(Obj *obj, Obj **head, Obj **tail) {
    if (*tail != NULL) {
        (*tail)->mNext = obj;
        obj->mPrev = *tail;
    } else {
        obj->mPrev = NULL;
    }
    obj->mNext = NULL;
    *tail = obj;
    if (*head == NULL) {
        *head = obj;
    }
}

// Removes the object from its list, which may be the parked one or the active one.
void UnlinkObj(Obj *obj) {
    Obj *neighbor;
    Obj **list;

    neighbor = obj->mPrev;
    if (neighbor != NULL) {
        neighbor->mNext = obj->mNext;
    } else {
        list = GetParkedObjHead(obj);
        if (*list == obj) {
            *list = obj->mNext;
        } else {
            list = GetObjHead(obj);
            if (*list == obj) {
                *list = obj->mNext;
            }
        }
    }
    neighbor = obj->mNext;
    if (neighbor != NULL) {
        neighbor->mPrev = obj->mPrev;
        return;
    }
    list = GetParkedObjTail(obj);
    if (*list == obj) {
        *list = obj->mPrev;
        return;
    }
    list = GetObjTail(obj);
    if (*list == obj) {
        *list = obj->mPrev;
    }
}

Obj::Obj(u32 flags) : mPaletteOffset(0) {
    Obj **head;
    Obj **tail;

    ResetObj(this);
    mFlags = flags;
    head = GetParkedObjHead(this);
    tail = GetParkedObjTail(this);
    if (mFlags & OBJ_FLAG_LINK_AT_TAIL) {
        LinkObjAtTail(this, head, tail);
    } else {
        LinkObjAtHead(this, head, tail);
    }
}

// Copies an object, sharing its video memory, and links the copy into the object lists.
Obj::Obj(Obj &source) : mPaletteOffset(0) {
    s32 matrix[4];
    BOOL isActive;
    Obj **head;
    Obj **tail;

    mX = source.mX;
    mY = source.mY;
    mVelocityX = source.mVelocityX;
    mVelocityY = source.mVelocityY;
    mAccelerationX = source.mAccelerationX;
    mAccelerationY = source.mAccelerationY;
    mDesc = source.mDesc;
    mCharsVram = source.mCharsVram;
    mPaletteVram = source.mPaletteVram;
    // The source is flagged before its flags are copied, so both end up marked as sharing.
    if (source.mPaletteVram != NULL || source.mCharsVram != NULL) {
        mFlags |= OBJ_FLAG_SHARES_VRAM;
        source.mFlags |= OBJ_FLAG_SHARES_VRAM;
    }
    mFlags = source.mFlags;
    mUploadedCellIndex = source.mUploadedCellIndex;
    if (source.mMatrixIndex == -1) {
        mMatrixIndex = -1;
    } else {
        ReadObjMatrix(&GetObjMgr(this)->mOamBuffer[source.mMatrixIndex], matrix);
        SetObjMatrix(this, matrix);
    }
    mPriority = source.mPriority;
    mAttr0Mode = source.mAttr0Mode;
    mAttrBits = source.mAttrBits;
    mAnim = source.mAnim;
    isActive = mDesc != NULL && (mFlags & OBJ_FLAG_PARKED) == 0;
    if (isActive) {
        head = GetObjHead(this);
        tail = GetObjTail(this);
    } else {
        head = GetParkedObjHead(this);
        tail = GetParkedObjTail(this);
    }
    if (mFlags & OBJ_FLAG_LINK_AT_TAIL) {
        LinkObjAtTail(this, head, tail);
    } else {
        LinkObjAtHead(this, head, tail);
    }
}

BOOL ListHasSameChars(Obj *obj, Obj *other) {
    for (; other != NULL; other = other->mNext) {
        if (other != obj && other->mCharsVram == obj->mCharsVram) {
            break;
        }
    }
    if (other == NULL) {
        return FALSE;
    }
    return TRUE;
}

BOOL ListHasSamePalette(Obj *obj, Obj *other) {
    for (; other != NULL; other = other->mNext) {
        if (other != obj && other->mPaletteVram == obj->mPaletteVram) {
            break;
        }
    }
    if (other == NULL) {
        return FALSE;
    }
    return TRUE;
}

BOOL IsObjCharsShared(Obj *obj) {
    if (ListHasSameChars(obj, *GetParkedObjHead(obj)) == FALSE) {
        if (ListHasSameChars(obj, *GetObjHead(obj)) == FALSE) {
            return FALSE;
        }
    }
    return TRUE;
}

BOOL IsObjPaletteShared(Obj *obj) {
    if (ListHasSamePalette(obj, *GetParkedObjHead(obj)) == FALSE) {
        if (ListHasSamePalette(obj, *GetObjHead(obj)) == FALSE) {
            return FALSE;
        }
    }
    return TRUE;
}

Obj::~Obj() {
    FreeObjMatrix(this);
    if ((mFlags & OBJ_FLAG_SHARES_VRAM) != 0) {
        if (IsObjCharsShared(this) == FALSE) {
            if (mCharsVram != NULL) {
                FreeCharsVramRef(mCharsVram);
            }
        }
        if (IsObjPaletteShared(this) == FALSE) {
            if (mPaletteVram != NULL) {
                FreePaletteVramRef(mPaletteVram);
            }
        }
    } else {
        if (mPaletteVram != NULL) {
            if (mPaletteVram != NULL) {
                FreePaletteVramRef(mPaletteVram);
            }
        }
        if (mCharsVram != NULL) {
            if (mCharsVram != NULL) {
                FreeCharsVramRef(mCharsVram);
            }
        }
    }
    UnlinkObj(this);
}

void SetObjAnim(Obj *obj, s32 anim) {
    SetAnim(&obj->mAnim, obj->mDesc, anim);
}

u8 GetObjAnim(Obj *obj) {
    return obj->mAnim.mAnimIndex;
}

void SetObjDesc(Obj *obj, u8 *desc, u32 paletteCount, BOOL upload) {
    Obj **head;

    if (obj->mDesc == NULL) {
        UnlinkObj(obj);
        if (obj->mFlags & OBJ_FLAG_LINK_AT_TAIL) {
            head = GetObjHead(obj);
            LinkObjAtTail(obj, head, GetObjTail(obj));
        } else {
            head = GetObjHead(obj);
            LinkObjAtHead(obj, head, GetObjTail(obj));
        }
    }
    if (obj->mFlags & OBJ_FLAG_SUB_SCREEN) {
        SetSubObjDesc(obj, desc, paletteCount, upload);
    } else {
        SetMainObjDesc(obj, desc, paletteCount, upload);
    }
}

BOOL IsObjAnimFinished(Obj *obj) {
    return obj->mAnim.IsAnimEnding(obj->mDesc);
}

// Parking moves a sprite to a list that is neither updated nor drawn; one that stays linked only gets the flag.
void SetObjParked(Obj *obj, BOOL parked) {
    Obj **head;
    if (parked != 0) {
        if ((obj->mFlags & OBJ_FLAG_PARKED) == 0 && (obj->mFlags & OBJ_FLAG_STAY_LINKED) == 0) {
            UnlinkObj(obj);
            if ((obj->mFlags & OBJ_FLAG_LINK_AT_TAIL) != 0) {
                head = GetParkedObjHead(obj);
                LinkObjAtTail(obj, head, GetParkedObjTail(obj));
            } else {
                head = GetParkedObjHead(obj);
                LinkObjAtHead(obj, head, GetParkedObjTail(obj));
            }
        }
        obj->mFlags = obj->mFlags | OBJ_FLAG_PARKED;
    } else {
        if ((obj->mFlags & OBJ_FLAG_PARKED) != 0 && (obj->mFlags & OBJ_FLAG_STAY_LINKED) == 0) {
            UnlinkObj(obj);
            if ((obj->mFlags & OBJ_FLAG_LINK_AT_TAIL) != 0) {
                head = GetObjHead(obj);
                LinkObjAtTail(obj, head, GetObjTail(obj));
            } else {
                head = GetObjHead(obj);
                LinkObjAtHead(obj, head, GetObjTail(obj));
            }
        }
        obj->mFlags = obj->mFlags & ~OBJ_FLAG_PARKED;
    }
}

void SetObjAnimPaused(Obj *obj, BOOL paused) {
    if (paused != 0) {
        obj->mFlags |= OBJ_FLAG_ANIM_PAUSED;
    } else {
        obj->mFlags &= ~OBJ_FLAG_ANIM_PAUSED;
    }
}

void SetObjReverseParts(Obj *obj, BOOL reverse) {
    if (reverse != 0) {
        obj->mFlags |= OBJ_FLAG_REVERSE_PARTS;
    } else {
        obj->mFlags &= ~OBJ_FLAG_REVERSE_PARTS;
    }
}

void SetObjPosition(Obj *obj, s32 posX, s32 posY) {
    obj->mX = posX;
    obj->mY = posY;
}

void SetObjPositionVec(Obj *obj, Vec3 *pos) {
    obj->mX = pos->x;
    obj->mY = pos->y;
}

s32 GetObjX(Obj *obj) {
    return obj->mX;
}

s32 GetObjY(Obj *obj) {
    return obj->mY;
}

// Sets the hardware priority the object is drawn with.
void SetObjPriority(Obj *obj, s32 priority) {
    obj->mPriority = priority;
}

void RewindObjAnim(Obj *obj) {
    obj->mAnim.Rewind();
    obj->mVelocityX = obj->mVelocityY = 0;
    obj->mAccelerationX = obj->mAccelerationY = 0;
}

void ResetObjAnim(Obj *obj) {
    obj->mAnim.ResetToDefaults();
    obj->mVelocityY = 0;
    obj->mVelocityX = obj->mVelocityY;
    obj->mAccelerationY = 0;
    obj->mAccelerationX = obj->mAccelerationY;
}

void SetObjAttrBits(Obj *obj, s32 bits) {
    obj->mAttrBits = bits;
}

BOOL IsObjParked(Obj *obj) {
    if (obj->mFlags & OBJ_FLAG_PARKED) {
        return TRUE;
    }
    return FALSE;
}

void FreeObjCharsVram(Obj *obj) {
    if (obj->mCharsVram == NULL) {
        return;
    }
    if ((obj->mFlags & OBJ_FLAG_SHARES_VRAM) != 0) {
        if (IsObjCharsShared(obj) == FALSE) {
            if (obj->mCharsVram != NULL) {
                FreeCharsVramRef(obj->mCharsVram);
            }
        }
        obj->mCharsVram = NULL;
        if (obj->mCharsVram == NULL) {
            if (obj->mPaletteVram == NULL) {
                obj->mFlags &= ~OBJ_FLAG_SHARES_VRAM;
            }
        }
    } else {
        if (obj->mCharsVram != NULL) {
            FreeCharsVramRef(obj->mCharsVram);
        }
        obj->mCharsVram = NULL;
    }
}

void FreeObjPaletteVram(Obj *obj) {
    if (obj->mPaletteVram == NULL) {
        return;
    }
    if ((obj->mFlags & OBJ_FLAG_SHARES_VRAM) != 0) {
        if (IsObjPaletteShared(obj) == FALSE) {
            if (obj->mPaletteVram != NULL) {
                FreePaletteVramRef(obj->mPaletteVram);
            }
        }
        obj->mPaletteVram = NULL;
        if (obj->mCharsVram == NULL) {
            if (obj->mPaletteVram == NULL) {
                obj->mFlags &= ~OBJ_FLAG_SHARES_VRAM;
            }
        }
    } else {
        if (obj->mPaletteVram != NULL) {
            FreePaletteVramRef(obj->mPaletteVram);
        }
        obj->mPaletteVram = NULL;
    }
}

// The sprite attribute shape and size bits for a part's width and height codes.
u32 GetObjSizeBits(u32 firstCode, u32 secondCode) {
    switch (firstCode) {
        case 0:
            switch (secondCode) {
                case 0:
                    return 0;
                case 1:
                    return 0x8000;
                case 2:
                    return 0x40008000;
            }
            break;
        case 1:
            switch (secondCode) {
                case 0:
                    return 0x4000;
                case 1:
                    return 0x40000000;
                case 2:
                    return 0x80008000;
            }
            break;
        case 2:
            switch (secondCode) {
                case 0:
                    return 0x40004000;
                case 1:
                    return 0x80004000;
                case 2:
                    return 0x80000000;
                case 3:
                    return 0xc0008000;
            }
            break;
        case 3:
            switch (secondCode) {
                case 2:
                    return 0xc0004000;
                case 3:
                    return 0xc0000000;
            }
            break;
    }
    return 0;
}

void QueueMainObjChars(Obj *obj, void *data, u32 size) {
    if (obj->mCharsVram != NULL && (obj->mFlags & OBJ_FLAG_STREAM_CHARS) == 0) {
        DC_FlushRange(data, size);
        gCallQueue->QueueCallFourArgs(QUEUED_CALL_FUNCTION_THREE_ARGS, GX_LoadOBJ, data,
                                      obj->mCharsVram->mBlock->mStart, size);
    }
}

void QueueSubObjChars(Obj *obj, void *data, u32 size) {
    if (obj->mCharsVram != NULL && (obj->mFlags & OBJ_FLAG_STREAM_CHARS) == 0) {
        DC_FlushRange(data, size);
        gCallQueue->QueueCallFourArgs(QUEUED_CALL_FUNCTION_THREE_ARGS, GXS_LoadOBJ, data,
                                      obj->mCharsVram->mBlock->mStart, size);
    }
}

void QueueMainObjPalette(Obj *obj, void *data, u16 size) {
    if (obj->mPaletteVram != NULL) {
        DC_FlushRange(data, size);
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_OBJ_PALETTE, data,
                                       obj->mPaletteVram->mEntry->mBlock->mStart, size);
    }
}

void QueueSubObjPalette(Obj *obj, void *data, u16 size) {
    if (obj->mPaletteVram != NULL) {
        DC_FlushRange(data, size);
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_OBJ_PALETTE, data,
                                       obj->mPaletteVram->mEntry->mBlock->mStart, size);
    }
}

// Gives a main screen object new graphics, taking video memory for them and queueing the upload if asked.
void SetMainObjDesc(Obj *obj, u8 *desc, u32 paletteCount, BOOL upload) {
    obj->mFlags |= OBJ_FLAG_CHARS_DIRTY;
    obj->mDesc = (ObjDescEntry *) desc;
    if (obj->mCharsVram != NULL) {
        // Memory kept by flag or shared with a copy of the object is not freed.
        if ((obj->mFlags & OBJ_FLAG_KEEP_CHARS_VRAM) == 0) {
            if (IsObjCharsShared(obj) == FALSE) {
                if (obj->mCharsVram != NULL) {
                    FreeCharsVramRef(obj->mCharsVram);
                }
            }
            obj->mCharsVram = NULL;
        }
    }
    if (obj->mCharsVram == NULL) {
        if ((obj->mFlags & OBJ_FLAG_STREAM_CHARS) == 0) {
            obj->mCharsVram = AllocCharsVram(&gObjMainMgr->mCharsVramMgr, obj->mDesc->mTextures->mSize, 0x20);
        } else {
            obj->mCharsVram = AllocCharsVram(&gObjMainMgr->mCharsVramMgr, obj->mDesc->mCells->mSize << 5, 0x20);
        }
    }
    if (upload != 0) {
        QueueMainObjChars(obj, obj->mDesc->mTextures->mPieces, obj->mDesc->mTextures->mSize);
    }
    if (obj->mPaletteVram != NULL) {
        if ((obj->mFlags & OBJ_FLAG_KEEP_PALETTE_VRAM) == 0) {
            if (IsObjPaletteShared(obj) == FALSE) {
                if (obj->mPaletteVram != NULL) {
                    FreePaletteVramRef(obj->mPaletteVram);
                }
            }
            obj->mPaletteVram = NULL;
        }
    }
    if (obj->mPaletteVram == NULL) {
        if (paletteCount == 0) {
            paletteCount = obj->mDesc->mPalette->mSize;
        } else {
            paletteCount <<= 5;
        }
        obj->mPaletteVram =
            AllocPaletteVram(&gObjMainMgr->mPlttVramMgr, obj->mDesc->mPalette->mColors, 0x10, paletteCount);
    }
    if (upload != 0) {
        QueueMainObjPalette(obj, obj->mDesc->mPalette->mColors, paletteCount);
    }
}

void SetSubObjDesc(Obj *obj, u8 *desc, u32 paletteCount, BOOL upload) {
    obj->mFlags |= OBJ_FLAG_CHARS_DIRTY;
    obj->mDesc = (ObjDescEntry *) desc;
    if (obj->mCharsVram != NULL) {
        if (obj->mCharsVram != NULL) {
            FreeCharsVramRef(obj->mCharsVram);
        }
    }
    if ((obj->mFlags & OBJ_FLAG_STREAM_CHARS) == 0) {
        obj->mCharsVram = AllocCharsVram(&gObjSubMgr->mCharsVramMgr, obj->mDesc->mTextures->mSize, 0x20);
    } else {
        obj->mCharsVram = AllocCharsVram(&gObjSubMgr->mCharsVramMgr, obj->mDesc->mCells->mSize << 5, 0x20);
    }
    if (upload != 0) {
        QueueSubObjChars(obj, obj->mDesc->mTextures->mPieces, obj->mDesc->mTextures->mSize);
    }
    if (obj->mPaletteVram != NULL) {
        if (obj->mPaletteVram != NULL) {
            FreePaletteVramRef(obj->mPaletteVram);
        }
    }
    if (paletteCount == 0) {
        paletteCount = obj->mDesc->mPalette->mSize;
    } else {
        paletteCount <<= 5;
    }
    obj->mPaletteVram = AllocPaletteVram(&gObjSubMgr->mPlttVramMgr, obj->mDesc->mPalette->mColors, 0x10, paletteCount);
    if (upload != 0) {
        QueueSubObjPalette(obj, obj->mDesc->mPalette->mColors, paletteCount);
    }
}

void AdvanceObjAnim(Obj *obj) {
    if ((obj->mFlags & OBJ_FLAG_ANIM_PAUSED) == 0) {
        if ((obj->mFlags & OBJ_FLAG_ANIM_ONCE) != 0) {
            AdvanceAnim(&obj->mAnim, obj->mDesc, &obj->mVelocityX, &obj->mAccelerationX, TRUE);
        } else {
            AdvanceAnim(&obj->mAnim, obj->mDesc, &obj->mVelocityX, &obj->mAccelerationX, FALSE);
        }
        if ((obj->mFlags & OBJ_FLAG_STREAM_CHARS) != 0) {
            u8 cell = obj->mAnim.mCellIndex;
            if ((obj->mFlags & OBJ_FLAG_CHARS_DIRTY) != 0 || obj->mUploadedCellIndex != cell) {
                QueueObjFrameChars(obj, cell);
                obj->mUploadedCellIndex = cell;
            }
        }
        obj->mFlags &= ~OBJ_FLAG_CHARS_DIRTY;
    }
}

// With flag 0x40 VRAM holds just the current frame's tiles, packed in part order.
void Obj::DrawObj() {
    if ((mFlags & OBJ_FLAG_STREAM_CHARS) != 0) {
        DrawObjTileParts(this);
    } else {
        DrawObjAttrParts(this);
    }
}

void SetObjMatrix(Obj *obj, s32 *values) {
    ObjMgrBase *mgr = GetObjMgr(obj);
    ObjMatrix *matrix;
    if (obj->mMatrixIndex == -1) {
        obj->mMatrixIndex = AllocBit(&mgr->mUsedMatrixMask);
    }
    matrix = &mgr->mOamBuffer[obj->mMatrixIndex];
    matrix->mEntries[0].mMatrixElement = values[0] >> 4;
    matrix->mEntries[1].mMatrixElement = values[1] >> 4;
    matrix->mEntries[2].mMatrixElement = values[2] >> 4;
    matrix->mEntries[3].mMatrixElement = values[3] >> 4;
}

void FreeObjMatrix(Obj *obj) {
    if (obj->mMatrixIndex != -1) {
        u32 *usedMask = &GetObjMgr(obj)->mUsedMatrixMask;
        FreeBit(usedMask, obj->mMatrixIndex);
        obj->mMatrixIndex = -1;
    }
}

void ResetObj(Obj *obj) {
    obj->mDesc = NULL;
    obj->mCharsVram = NULL;
    obj->mPaletteVram = NULL;
    obj->mX = obj->mY = 0;
    obj->mFlags = 0;
    obj->mUploadedCellIndex = -1;
    obj->mMatrixIndex = -1;
    obj->mPriority = 0;
    obj->mAttr0Mode = 0;
    obj->mAttrBits = 0;
    RewindObjAnim(obj);
}

#pragma thumb on
