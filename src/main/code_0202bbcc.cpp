#include "main/code_0202bbcc.h"
#include "main/code_0206fd84.h"
#include "main/code_020b6508.h"

#pragma thumb off

void QueueBgPalette(Unk0202ba08 *background, u32 bgNumber, void *src, u32 size) {
    DC_FlushRange(src, size);
    if ((background->mFlags & BG_FLAG_SUB_SCREEN) || bgNumber >= BG_SUB_BASE) {
        func_020b6674(data_020f5008, 103, (s32) src, (*background->mPaletteBlock)->mUnk_00, size);
    } else {
        func_020b6674(data_020f5008, 54, (s32) src, (*background->mPaletteBlock)->mUnk_00, size);
    }
}
