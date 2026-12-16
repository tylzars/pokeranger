#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_02001af4.h"
#include "main/code_02074ad4.h"
#include "main/code_020194b0.h"

struct Unk02045bc0B {
    /* 00 */ u8 pad_00[0x88];
    /* 88 */ s32 mUnk_88;
    /* 8c */ s32 mUnk_8c;
};

class UnkStruct_02045bc0 {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual void vfunc_5();
    virtual void vfunc_6();
    virtual void vfunc_7();
    virtual void vfunc_8();
    virtual void vfunc_9();
    virtual void vfunc_10(s32 a);

    void func_02045bc0(s32 a);

    /* 04 */ u8 pad_04[0x4];
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 pad_09[0x1];
    /* 0a */ u8 mUnk_0a;
    /* 0b */ u8 pad_0b[0x85];
    /* 90 */ u8 mUnk_90;
};
