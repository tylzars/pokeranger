#include "main/code_0202bbcc.h"
#include "main/code_0206fd84.h"
#include "main/code_020b6508.h"

#pragma thumb off

void QueueBgPalette(Bg *background, u32 bgNumber, void *src, u32 size) {
    DC_FlushRange(src, size);
    if ((background->mFlags & BG_FLAG_SUB_SCREEN) || bgNumber >= BG_SUB_BASE) {
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG_PALETTE, src, (*background->mPaletteBlock)->mStart,
                                       size);
    } else {
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG_PALETTE, src, (*background->mPaletteBlock)->mStart,
                                       size);
    }
}
