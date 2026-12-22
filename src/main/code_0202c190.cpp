#include "main/code_0201c9c4.h"
#include "main/code_0201cf54.h"
#include "main/code_0202c330.h"
#include "main/code_0201ce4c.h"
#include "main/code_0201cff4.h"
#include "main/code_0201c968.h"
#include "main/code_02003260.h"
#include "main/code_020b51f8.h"

#pragma thumb off

Bg::Bg(u16 flags) {
    mDesc = 0;
    mCharsBlock = NULL;
    mPaletteBlock = NULL;
    mScreenMap = NULL;
    mFlags = flags;
    mScreenEntryCount = 0;
    mCharsSize = 0;
    mPaletteSize = 0;
    AddBgToList(this, GetBgListHead(this));
}

Bg::~Bg() {
    if ((mFlags & BG_FLAG_EXTERNAL_SCREEN_MAP) == 0 && mScreenMap != NULL) {
        func_020b20b0(mScreenMap);
    }
    if (mPaletteBlock != NULL) {
        func_0201cf54(data_020f18c0, mPaletteBlock);
    }
    if (mCharsBlock != NULL) {
        func_0201c970(data_020f18bc, &mCharsBlock->mUnk_00);
    }
    if (mNext != NULL) {
        mNext->mPrev = mPrev;
    }
    if (mPrev != NULL) {
        mPrev->mNext = mNext;
    } else {
        *GetBgListHead(this) = mNext;
    }
}
