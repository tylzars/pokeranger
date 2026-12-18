#pragma once

#include "types.h"
#include "main/code_020295fc.h"
#include "main/code_02029e68.h"
#include "main/code_02029ee4.h"
#include "main/code_0202a140.h"

struct Unk02063b84 : public Unk020295fc {
    Unk02063b84(u16 a) : Unk020295fc(a) {}
    Unk02063b84(Unk02063b84 &a) : Unk020295fc(a) {}
    virtual ~Unk02063b84();
};

struct Unk02063924 : public Unk02063b84 {
    Unk02063924(u16 a);
    Unk02063924(Unk02063924 &a);
    ~Unk02063924();
    /* 4c */ s32 mUnk_4c;
    /* 50 */ u8 mUnk_50;
    /* 51 */ u8 mUnk_51;
    /* 52 */ u8 mUnk_52;
};

void func_02063924(Unk02063924 *a, int b, int c);
void func_020639a0(Unk02063924 *a, int b, int c);
