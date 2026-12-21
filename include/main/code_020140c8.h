#pragma once

#include "types.h"
#include "main/code_02002398.h"
#include "main/code_02002970.h"
#include "main/code_02012ef4.h"

class UnkStruct_02012c6c : public UnkStruct_0200568c {
public:
    virtual ~UnkStruct_02012c6c();
    virtual void func_v2(UnkStruct_02064f60 *a);
    virtual void vfunc_14();
    virtual s32 func_v70(s32 a, s32 b);

    UnkStruct_02012c6c(Unk02003260D *b, Unk02003260C *c);

    /* 480 */ s32 mUnk_480;
    /* 484 */ s32 mUnk_484;
    /* 488 */ s32 mUnk_488;
    /* 48c */ s32 mUnk_48c;
    /* 490 */ Unk02012ef4C mUnk_490;
    /* 4d4 */ Unk02012ef4E mUnk_4d4;
    /* 508 */ UnkStruct_02002970 mUnk_508[2];
};
