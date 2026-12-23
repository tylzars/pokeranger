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
    mDesc = NULL;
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
        FreeBlock(mScreenMap);
    }
    if (mPaletteBlock != NULL) {
        FreeRangeBlock(gRangeAllocator, mPaletteBlock);
    }
    if (mCharsBlock != NULL) {
        FreeMainRegionBlock(gRegionAllocator, &mCharsBlock->mNode);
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
