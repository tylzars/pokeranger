#pragma once

#include "main/code_020295fc.h"

class Unk0208f8c8A;

class Unk0208fc40 : public Unk020295fc {
public:
    Unk0208fc40(u16 a);
    Unk0208fc40(Unk0208fc40 &a);
    Unk0208fc40(u8 a, s32 b, s32 c, s32 d, s32 e, u32 g);

    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
    /* 5c */ s16 mUnk_5c;
    /* 5e */ s16 mUnk_5e;
    /* 60 */ signed char mUnk_60;
    /* 61 */ signed char mUnk_61;
    /* 62 */ signed char mUnk_62;
    /* 63 */ signed char mUnk_63;
    /* 64 */ signed char mUnk_64;
    /* 65 */ signed char mUnk_65;
    /* 66 */ signed char mUnk_66;
    /* 67 */ signed char mUnk_67;
    /* 68 */ u8 mUnk_68;
    /* 69 */ u8 mUnk_69;
    /* 6a */ u8 mUnk_6a;
    /* 6b */ u8 pad_6b;
    /* 6c */ s32 mUnk_6c;
    /* 70 */ Unk020295fc *mUnk_70;
    /* 74 */ u8 pad_74[0x4];
    /* 78 */ u8 mUnk_78;
    /* 79 */ u8 pad_79[2];
    /* 7b */ u8 mUnk_7b;
    /* 7c */ u8 mUnk_7c;
    /* 7d */ u8 pad_7d[3];
    /* 80 */ Unk0208f8c8A *mUnk_80;
};

void func_0208fc40(Unk0208fc40 *p);
