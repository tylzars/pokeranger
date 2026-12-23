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
        if (IsObjCharsShared(this) == 0) {
            if (mCharsVram != 0) {
                FreeCharsVramRef(mCharsVram);
            }
        }
        if (IsObjPaletteShared(this) == 0) {
            if (mPaletteVram != 0) {
                FreePaletteVramRef(mPaletteVram);
            }
        }
    } else {
        if (mPaletteVram != 0) {
            if (mPaletteVram != 0) {
                FreePaletteVramRef(mPaletteVram);
            }
        }
        if (mCharsVram != 0) {
            if (mCharsVram != 0) {
                FreeCharsVramRef(mCharsVram);
            }
        }
    }
    UnlinkObj(this);
}

#pragma thumb on
