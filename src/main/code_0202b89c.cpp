#include "main/code_0202b89c.h"
#include "main/code_0201c968.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201ce4c.h"

#pragma thumb off

void SetupBgChars(Unk0202b89c *background, u32 bgNumber) {
    u16 flags = background->mFlags;
    if ((flags & BG_FLAG_NO_CHARS_ALLOC) == 0) {
        u16 setSize = background->mCharsSize;
        u16 size = setSize != 0 ? setSize : background->mDesc->mChars->mSize;
        if (background->mDesc != NULL && (flags & BG_FLAG_CHARS_SIZE_SET) == 0 && background->mCharsBlock != NULL &&
            setSize != size) {
            func_0201c970(data_020f18bc, (Unk020b5214B **) background->mCharsBlock);
            background->mCharsBlock = NULL;
        }
        if (background->mCharsBlock == NULL) {
            if ((background->mFlags & BG_FLAG_SUB_SCREEN) != 0) {
                background->mCharsBlock = func_0201c9a8(data_020f18bc, bgNumber, size, 0x20);
            } else if (bgNumber >= BG_SUB_BASE) {
                background->mCharsBlock = func_0201c9a8(data_020f18bc, bgNumber - BG_SUB_BASE, size, 0x20);
            } else {
                background->mCharsBlock = func_0201c9b8(data_020f18bc, bgNumber, size, 0x20);
            }
        }
        background->mCharsSize = size;
    }
}
