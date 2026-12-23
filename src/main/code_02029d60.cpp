#include "main/code_02029d60.h"
#include "main/code_0202a360.h"
#include "main/code_02095b14.h"
#include "main/code_02095d48.h"

#pragma thumb off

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
