#pragma once

#include "types.h"
#include "main/code_02002398.h"
#include "main/code_02002970.h"
#include "main/code_02012ef4.h"

class Player : public Character {
public:
    virtual ~Player();
    virtual void func_v2(CollCommon *a);
    virtual void vfunc_14();
    virtual s32 func_v70(s32 a, s32 b);

    Player(Unk02003260D *b, Unk02003260C *c);

    /* 480 */ s32 mUnk_480;
    /* 484 */ s32 mUnk_484;
    /* 488 */ s32 mUnk_488;
    /* 48c */ s32 mUnk_48c;
    /* 490 */ Unk02012ef4C mUnk_490;
    /* 4d4 */ Unk02012ef4E mUnk_4d4;
    /* 508 */ MapFgmHandle mUnk_508[2];
};
