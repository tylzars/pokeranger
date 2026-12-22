#include "main/code_02097e70.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "cpu_copy_fill_2.h"

#pragma thumb on

MessageBitmap *gMessageBitmap;

MessageBitmap::MessageBitmap() {
    gMessageBitmap = this;
    mUnk_04 = 2;
}

#pragma thumb off

#pragma thumb on

MessageBitmap::~MessageBitmap() {
    if ((mUnk_04 & MESSAGE_BITMAP_OWNS_PIXELS) != 0) {
        func_020b20b0(mUnk_0c);
    }
}
#pragma thumb off

#pragma thumb on

static inline void *AllocMessageBytes(s32 count, s32 size) {
    return func_020b20e8(count * size);
}

void func_02097ed8(MessageBitmap *bitmap, s32 proportional) {
    if (proportional != 0) {
        bitmap->mUnk_04 |= 2;
    } else {
        bitmap->mUnk_04 &= ~2;
    }
}

void func_02097ea4(MessageBitmap *bitmap, s32 tileWidth, s32 tileHeight, u8 *pixels) {
    bitmap->mUnk_04 = 2;
    bitmap->mUnk_08 = tileWidth;
    bitmap->mUnk_09 = tileHeight;
    if (pixels == NULL) {
        bitmap->mUnk_0c = (u8 *) new Unk02097e70[bitmap->func_v1()];
        bitmap->mUnk_04 |= MESSAGE_BITMAP_OWNS_PIXELS;
    } else {
        bitmap->mUnk_0c = pixels;
    }
}

void MessageBitmap::func_v0() {
    u8 color = mUnk_11;
    s32 size = func_v1();
    MI_CpuFill8(mUnk_0c, (u8) (color | (color << 4)), size);
    mUnk_13 = 0;
    mUnk_14 = 0;
}

s32 MessageBitmap::func_v1() {
    return mUnk_08 * mUnk_09 * 32;
}

#pragma thumb off
