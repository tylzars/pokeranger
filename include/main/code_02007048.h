#pragma once

#include "types.h"
#include "main/code_020020d4.h"
#include "main/code_02007558.h"
#include "main/code_02007354.h"

struct Unk02007048 : public Unk02007354 {
    Unk02007048();

    /* 0x030 */ void *mUnk_30;
    /* 0x034 */ s32 mUnk_34;
    /* 0x038 */ s32 mUnk_38;
    /* 0x03c */ u8 pad_03c[0xc];
    /* 0x048 */ s32 mUnk_48;
    /* 0x04c */ s32 mUnk_4c;
    /* 0x050 */ s32 mUnk_50;
    /* 0x054 */ s32 mUnk_54;
    /* 0x058 */ u32 mUnk_58;
    /* 0x05c */ u32 mUnk_5c;
    /* 0x060 */ u32 mUnk_60;
    /* 0x064 */ u32 mUnk_64;
    /* 0x068 */ u32 mUnk_68;
    /* 0x06c */ u32 mUnk_6c;
    /* 0x070 */ s32 mUnk_70;
    /* 0x074 */ s32 mUnk_74;
    /* 0x078 */ s32 mUnk_78;
    /* 0x07c */ s16 mUnk_7c;
    /* 0x07e */ s16 mUnk_7e;
    /* 0x080 */ s16 mUnk_80;
    /* 0x082 */ s16 mUnk_82;
    /* 0x084 */ s16 mUnk_84;
    /* 0x086 */ u8 mUnk_86;
    /* 0x087 */ u8 mUnk_87;
    /* 0x088 */ u16 mUnk_88;
    /* 0x08a */ u8 pad_08a[0x2];
    /* 0x08c */ Unk02007558 mUnk_8c;
    /* 0x09e */ u8 pad_09e[0x202];
    /* 0x2a0 */ Unk020020d4 mUnk_2a0;
};

void func_02007048(Unk02007048 *a);
void func_02007088(Unk02007048 *a);
