#include "main/code_020297c0.h"
#include "main/code_02029ab4.h"
#include "main/code_02095b14.h"
#include "main/code_0202a360.h"
#include "main/code_02095d48.h"
#include "main/code_0201dba4.h"

#pragma thumb off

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
        QueueMainObjPalette(obj, obj->mDesc->mPalette->mColors, (u16) paletteCount);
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
        QueueSubObjPalette(obj, obj->mDesc->mPalette->mColors, (u16) paletteCount);
    }
}
