#pragma once

#include "types.h"
#include "main/code_020b7ac8.h"

struct Unk02058848A;

class MapFgmHandle : public UnkStruct_020b7ac8 {
public:
    MapFgmHandle();
    virtual ~MapFgmHandle();
    virtual s32 func_v2(s32 a, ...);
    virtual s32 func_v3(s32 a, ...);
    virtual void func_v8(s32 a, ...);

    /* 10 */ Unk02058848A *mUnk_10;
    /* 14 */ MapFgmHandle *mUnk_14;
    /* 18 */ MapFgmHandle *mUnk_18;
    /* 1c */ s32 mUnk_1c;
};

class Control;

Control *func_020027b8(void *a, s32 b);

typedef Vec3 Unk020067acB;
