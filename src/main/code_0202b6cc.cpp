#include "main/code_0202b6cc.h"

#pragma thumb off

void SetBgScreenEntryCount(Unk0202b6cc *background, u32 entryCount) {
    background->mFlags |= BG_FLAG_ENTRY_COUNT_SET;
    background->mScreenEntryCount = entryCount;
}

void SetBgCharsSize(Unk0202b6cc *background, u16 size) {
    background->mFlags |= BG_FLAG_CHARS_SIZE_SET;
    background->mCharsSize = size;
}

void SetBgPaletteSize(Unk0202b6cc *background, u16 size) {
    background->mFlags |= BG_FLAG_PALETTE_SIZE_SET;
    background->mPaletteSize = size;
}
