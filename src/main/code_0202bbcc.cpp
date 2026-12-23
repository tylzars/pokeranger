#include "main/code_0202bbcc.h"
#include "main/code_0206fd84.h"
#include "main/code_020b6508.h"

#pragma thumb off

void QueueBgPalette(Bg *background, u32 bgNumber, void *src, u32 size) {
    DC_FlushRange(src, size);
    if ((background->mFlags & BG_FLAG_SUB_SCREEN) || bgNumber >= BG_SUB_BASE) {
        QueueCallThreeArgs(gCallQueue, 103, (s32) src, (*background->mPaletteBlock)->mStart, size);
    } else {
        QueueCallThreeArgs(gCallQueue, 54, (s32) src, (*background->mPaletteBlock)->mStart, size);
    }
}
