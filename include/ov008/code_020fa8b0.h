#pragma once

#include "types.h"
#include "main/code_020a9b4c.h"
#include "ov008/code_020fbe64.h"
#include "main/code_0201f150.h"

struct Unk020fa8b0A;
struct Unk020fa8b0B;

void func_ov008_020fa8b0(Unk020fa8b0A *a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j, u32 k, u32 l);
s32 func_ov008_020fa9c0(Unk020fa8b0B *a);
s32 func_ov008_020fa9d0(Unk020fa8b0B *a);

struct Unk020fc4f4B {
    /* 00 */ Unk020fc4f4A mUnk_00;
    /* 0c */ Unk020fc4f4A mUnk_0c;
    /* 18 */ Unk020fc4f4A mUnk_18;
};

class UnkStruct_020fae88 : public UnkStruct_0201f360 {
public:
    UnkStruct_020fae88();
    virtual ~UnkStruct_020fae88();
    virtual UnkStruct_0201e8d0B * func_v118();
    virtual void func_v119();

    /* 34 */ Unk020fa8b0B *mUnk_34;
    /* 38 */ u32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ u32 mUnk_40;
    /* 44 */ void *mUnk_44;
    /* 48 */ Unk020a9b4cA mUnk_48;
    /* 54 */ Unk020fa8b0A *mUnk_54;
    /* 58 */ Unk020fa8b0A *mUnk_58;
};
