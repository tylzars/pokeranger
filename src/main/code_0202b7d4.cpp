#include "main/code_0202b7d4.h"
#include "main/code_0201cf54.h"
#include "main/code_0201cff4.h"

#pragma thumb off

void SetupBgPalette(Unk0202ba08 *background) {
    u16 flags = background->mFlags;
    if ((flags & BG_FLAG_NO_PALETTE_ALLOC) == 0) {
        u16 setSize = background->mPaletteSize;
        u16 size;
        if (setSize != 0) {
            size = setSize;
        } else {
            size = background->mDesc->mPalette->mSize;
        }
        if ((flags & BG_FLAG_PALETTE_SIZE_SET) == 0 && background->mPaletteBlock != NULL && setSize != size) {
            func_0201cf54(data_020f18c0, background->mPaletteBlock);
            background->mPaletteBlock = NULL;
        }
        if (background->mPaletteBlock == NULL) {
            if ((background->mFlags & BG_FLAG_SUB_SCREEN) != 0 || background->mBgNumber >= BG_SUB_BASE) {
                background->mPaletteBlock = func_0201cf80(data_020f18c0, size, 0);
            } else {
                background->mPaletteBlock = func_0201cf80(data_020f18c0, size, 1);
            }
        }
        background->mPaletteSize = size;
    }
}
