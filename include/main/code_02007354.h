#pragma once

#include "types.h"

// An object kept in a list ordered by depth for drawing translucent polygons.
struct ZSort {
    ZSort();
    virtual ~ZSort();
    virtual Vec3 *vfunc_08() = 0;
    virtual void vfunc_0c();
    /* 0x04 */ ZSort *mUnk_04;
    /* 0x08 */ ZSort *mUnk_08;
    /* 0x0c */ u32 mUnk_0c;
    /* 0x10 */ u8 pad_10[0x10];
    /* 0x20 */ s32 mUnk_20;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ s32 mUnk_28;
    /* 0x2c */ signed char mUnk_2c;
};

void RemoveZSort(ZSort *entry);
