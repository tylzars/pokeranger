#pragma once

#include "types.h"

// The polygon attribute part of a sorted object.
struct Unk020071f8 {
    /* 0x00 */ u8 pad_00[0xc];
    /* 0x0c */ u32 mAttr;
    /* 0x10 */ s32 mLight;
    /* 0x14 */ s32 mPolygonMode;
    /* 0x18 */ s32 mCullMode;
    /* 0x1c */ s32 mPolygonId;
    /* 0x20 */ s32 mAlpha;
    /* 0x24 */ s32 mMiscFlags;
};

void SetZSortPolygonAttr(void *self, s32 light, s32 polygonMode, s32 cullMode, s32 polygonId, s32 alpha, s32 miscFlags);
