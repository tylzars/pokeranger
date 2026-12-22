#pragma once

#include "types.h"

namespace std {
class type_info;
}

struct Unk020dadacB {
    /* 00 */ s32 mUnk_00;
    /* 04 */ std::type_info *mUnk_04;
};

struct Unk020dadacC;

struct Unk020dadacD {
    /* 00 */ Unk020dadacC *mUnk_00;
    /* 04 */ s32 mUnk_04;
};

struct Unk020dadacC {
    /* 00 */ u8 *mUnk_00;
    /* 04 */ std::type_info *mUnk_04;
    /* 08 */ Unk020dadacC *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ Unk020dadacD mUnk_10[1];
};

struct Unk020dadacE {
    /* 00 */ u8 *mUnk_00;
    /* 04 */ std::type_info *mUnk_04;
    /* 08 */ std::type_info *mUnk_08;
    /* 0c */ u8 *mUnk_0c;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 mUnk_11;
    /* 12 */ u8 mUnk_12;
    /* 14 */ u8 *mUnk_14;
    /* 18 */ u8 mUnk_18;
    /* 19 */ u8 mUnk_19;
    /* 1c */ u8 *mUnk_1c;
    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 mUnk_21;
};

struct Unk020dadacF {
    /* 00 */ u8 *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

extern Unk020dadacB data_020f1608;
extern Unk020dadacB data_020f1618;
extern Unk020dadacB data_020f1628;

extern "C" u8 *__dynamic_cast(u8 **a, std::type_info *b, std::type_info *c);
void func_020dae88(u8 *a, Unk020dadacC *b, Unk020dadacE *c);
