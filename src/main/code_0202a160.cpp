#include "main/code_020295fc.h"
#include "main/code_02029640.h"
#include "main/code_0202a360.h"
#include "main/code_0202a460.h"
#include "main/code_02095b14.h"
#include "main/code_02095d48.h"

#pragma thumb off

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

#pragma thumb on
