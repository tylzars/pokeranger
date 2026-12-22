#include "main/code_0202b6cc.h"

#pragma thumb off

void SetBgScreenEntryCount(Bg *background, u32 entryCount) {
    background->mFlags |= BG_FLAG_ENTRY_COUNT_SET;
    background->mScreenEntryCount = entryCount;
}

void SetBgCharsSize(Bg *background, u16 size) {
    background->mFlags |= BG_FLAG_CHARS_SIZE_SET;
    background->mCharsSize = size;
}

void SetBgPaletteSize(Bg *background, u16 size) {
    background->mFlags |= BG_FLAG_PALETTE_SIZE_SET;
    background->mPaletteSize = size;
}
