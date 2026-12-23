#include "main/code_02097e70.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "cpu_copy_fill_2.h"

#pragma thumb on

MessageTextMgr *gMessageTextMgr;
MessageBitmap *gMessageBitmap;

MessageBitmap::MessageBitmap() {
    gMessageBitmap = this;
    mFlags = MESSAGE_BITMAP_PROPORTIONAL;
}

#pragma thumb off

#pragma thumb on

MessageBitmap::~MessageBitmap() {
    if ((mFlags & MESSAGE_BITMAP_OWNS_PIXELS) != 0) {
        func_020b20b0(mPixels);
    }
}
#pragma thumb off

#pragma thumb on

static inline void *AllocMessageBytes(s32 count, s32 size) {
    return func_020b20e8(count * size);
}

void SetMessageProportional(MessageBitmap *bitmap, s32 proportional) {
    if (proportional != 0) {
        bitmap->mFlags |= MESSAGE_BITMAP_PROPORTIONAL;
    } else {
        bitmap->mFlags &= ~MESSAGE_BITMAP_PROPORTIONAL;
    }
}

void InitMessageBitmap(MessageBitmap *bitmap, s32 tileWidth, s32 tileHeight, u8 *pixels) {
    bitmap->mFlags = MESSAGE_BITMAP_PROPORTIONAL;
    bitmap->mTileWidth = tileWidth;
    bitmap->mTileHeight = tileHeight;
    if (pixels == NULL) {
        bitmap->mPixels = (u8 *) new PixelByte[bitmap->GetPixelsSize()];
        bitmap->mFlags |= MESSAGE_BITMAP_OWNS_PIXELS;
    } else {
        bitmap->mPixels = pixels;
    }
}

void MessageBitmap::Reset() {
    u8 color = mBackColor;
    s32 size = GetPixelsSize();
    MI_CpuFill8(mPixels, (u8) (color | (color << 4)), size);
    mPenX = 0;
    mPenY = 0;
}

s32 MessageBitmap::GetPixelsSize() {
    return mTileWidth * mTileHeight * 32;
}

#pragma thumb off
