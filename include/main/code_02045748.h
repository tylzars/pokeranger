#pragma once

#include "types.h"
#include "main/code_02007048.h"
#include "main/code_020346f0.h"
#include "main/code_02044af8.h"

struct Unk02045748C {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u8 pad_02[2];
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
};

struct Unk02045748E {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
};

struct Unk02045748D {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u8 mUnk_02;
    /* 0x03 */ u8 pad_03[5];
    /* 0x08 */ const Unk02045748C *mUnk_08;
    /* 0x0c */ Unk02045748E *mUnk_0c;
};

struct Unk02045748B {
    Unk02045748B();
    ~Unk02045748B();

    /* 0x00 */ Billboard *mUnk_00;
    /* 0x04 */ u8 **mUnk_04;
    /* 0x08 */ u8 pad_08[2];
    /* 0x0a */ s16 mUnk_0a;
    /* 0x0c */ s16 mUnk_0c;
    /* 0x0e */ s16 mUnk_0e;
    /* 0x10 */ s16 mUnk_10;
    /* 0x12 */ u8 pad_12[6];
    /* 0x18 */ s32 mUnk_18;
    /* 0x1c */ u8 pad_1c[0xc];
};

struct Unk02045748 {
    Unk02045748(UnkStruct_020346f0 *b, s32 c);
    static void *operator new(unsigned long a) {
        return AllocSegmentChain(a);
    }

    /* 0x000 */ const Unk02045748D *mUnk_00;
    /* 0x004 */ UnkStruct_020346f0 *mUnk_04;
    /* 0x008 */ Billboard *mUnk_08[10];
    /* 0x030 */ u8 *mUnk_30[2][4];
    /* 0x050 */ u16 mUnk_50;
    /* 0x052 */ u16 mUnk_52;
    /* 0x054 */ Vec3 mUnk_54;
    /* 0x060 */ u8 pad_60[4];
    /* 0x064 */ u8 mUnk_64;
    /* 0x065 */ u8 mUnk_65;
    /* 0x066 */ u8 mUnk_66;
    /* 0x067 */ u8 mUnk_67;
    /* 0x068 */ s32 mUnk_68;
    /* 0x06c */ s32 mUnk_6c[32];
    /* 0x0ec */ u8 pad_ec[0x214 - 0xec];
    /* 0x214 */ Unk02045748B mUnk_214[10];
};
