#pragma once

#include "types.h"
#include "registers.h"
#include "ov000/code_020fcc28.h"
#include "main/code_02003260.h"

enum Unk020ffee4 { Unk020ffee4_0, Unk020ffee4_1, Unk020ffee4_2 };

static inline void func_ov000_020fdf3c_inline(Unk020ffee4 d, s32 c, s32 b, u32 a, u32 e) {
    reg_G3_TEXIMAGE_PARAM = ((b << 23) | ((c << 20) | ((a >> 3) | (d << 26) | 0x40000000))) | (e << 16) | 0x20000000;
}

class UnkStruct_02101820 {
public:
    UnkStruct_02101820();
    virtual void func_v0(s32 a);
    virtual ~UnkStruct_02101820();

    /* 04 */ u8 pad_04[0x4d];
    /* 51 */ u8 mUnk_51;
    /* 52 */ u8 mUnk_52;
    /* 53 */ u8 pad_53[0x2];
    /* 55 */ u8 mUnk_55;
    /* 56 */ u8 mUnk_56;
    /* 57 */ u8 pad_57[0x25];
};

class UnkStruct_021017fc : public UnkStruct_02101820 {
public:
    static void *operator new(unsigned long a) {
        return func_020b20e8(a);
    }
    void func_ov000_020fde14(s16 a, s16 b, s32 c, s16 d, s32 e, u8 f);
    void func_ov000_020fdf3c(s16 a, s16 b, s32 c, s32 d);
    void func_ov000_020ff448(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
    void func_ov000_020ff5d8(s32 a, s32 b, s32 c, s32 d);
    s32 func_ov000_020fc9e4(s32 a, s32 b);
    void func_ov000_020fe058(s32 a);

    /* 7c */ Unk02101820B mUnk_7c;
    /* 90 */ Unk02101820B mUnk_90;
    /* a4 */ Unk02101820B mUnk_a4;
    /* b8 */ Unk02101820B mUnk_b8;
    /* cc */ Unk02101820B mUnk_cc;
    /* e0 */ Unk02101820B mUnk_e0;
    /* f4 */ Unk02101820B mUnk_f4;
    union {
        /* 108 */ Unk02101820B mUnk_108;
        struct {
            /* 108 */ u8 pad_108;
            /* 109 */ u8 mUnk_109;
        };
    };
    /* 11c */ Unk02101820B mUnk_11c;
    /* 130 */ Unk02101820B mUnk_130;
    /* 144 */ Unk02101820B mUnk_144;
    /* 158 */ Unk02101820B mUnk_158;
    /* 16c */ Unk02101820B mUnk_16c;
    /* 180 */ Unk02101820B mUnk_180;
    /* 194 */ Unk02101820B mUnk_194;
};
