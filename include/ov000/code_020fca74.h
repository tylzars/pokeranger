#pragma once

#include "types.h"
#include "main/code_02096248.h"
#include "main/code_020b7ac8.h"

struct Unk02101820B {
    Unk02101820B *func_ov000_02100ebc(s32 a, void *b, s32 c, s32 d, void *e, s32 f);
    Unk02101820B *func_ov000_02100d68(s32 a, const char *b, s32 c, s32 d, const char *e, s32 f);
    void func_ov000_02100c84(s32 b, s32 c, s32 d);
    void func_ov000_02100b68(s32 b, s32 c, s32 d, s32 e);

    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ u32 mUnk_10;
};

struct Unk020fdb7cB {
    Unk020fdb7cB();
    ~Unk020fdb7cB();
    void func_ov000_021005d0(s32 b);
    void func_ov000_02100500(s32 b, s32 c, s32 d, s32 e, s32 f);

    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ Unk02101820B mUnk_08;
    /* 1c */ Unk02101820B mUnk_1c;
};

#include "registers.h"
#include "main/code_02003260.h"

enum Unk020ffee4 { Unk020ffee4_0, Unk020ffee4_1, Unk020ffee4_2 };

static inline void func_ov000_020fdf3c_inline(Unk020ffee4 d, s32 c, s32 b, u32 a, u32 e) {
    reg_G3_TEXIMAGE_PARAM = ((b << 23) | ((c << 20) | ((a >> 3) | (d << 26) | 0x40000000))) | (e << 16) | 0x20000000;
}

class Back {
public:
    Back();
    virtual void func_v0(u32 a) = 0;
    void func_ov000_0210021c(s32 b);

    /* 04 */ Unk02101820B mUnk_04;
    /* 18 */ Unk02101820B mUnk_18;
    /* 2c */ Unk02101820B mUnk_2c;
    /* 40 */ Unk02101820B mUnk_40;
    /* 54 */ Unk02101820B mUnk_54;
    /* 68 */ Unk02101820B mUnk_68;
};

class Land : public Back {
public:
    Land();
    virtual void func_v0(u32 b);
    void func_ov000_020ffcfc(s32 b, s16 c, s16 d);
    void func_ov000_020ffbf4(s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);

    /* 7c */ Unk02101820B mUnk_7c;
    /* 90 */ Unk02101820B mUnk_90;
    /* a4 */ Unk02101820B mUnk_a4;
    /* b8 */ Unk02101820B mUnk_b8;
    /* cc */ Unk02101820B mUnk_cc;
    /* e0 */ Unk02101820B mUnk_e0;
    /* f4 */ Unk02101820B mUnk_f4;
};

class Sea : public Back {
public:
    Sea();
    virtual void func_v0(u32 b);
    void func_ov000_020ff448(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
    void func_ov000_020ff5d8(s32 a, s32 b, s32 c, s32 d);

    /* 7c */ Unk02101820B mUnk_7c;
    /* 90 */ Unk02101820B mUnk_90;
    /* a4 */ Unk02101820B mUnk_a4;
    /* b8 */ Unk02101820B mUnk_b8;
    /* cc */ Unk02101820B mUnk_cc;
    /* e0 */ Unk02101820B mUnk_e0;
};

class Forest : public Back {
public:
    Forest();
    virtual void func_v0(u32 a);
    void func_ov000_020fde14(s16 a, s16 b, s32 c, s16 d, s32 e, u8 f);
    void func_ov000_020fdf3c(s16 a, s16 b, s32 c, s32 d);

    /* 7c */ Unk02101820B mUnk_7c;
    /* 90 */ Unk02101820B mUnk_90;
    /* a4 */ Unk02101820B mUnk_a4;
    /* b8 */ Unk02101820B mUnk_b8;
    /* cc */ Unk02101820B mUnk_cc;
    /* e0 */ Unk02101820B mUnk_e0;
    /* f4 */ Unk02101820B mUnk_f4;
    /* 108 */ Unk02101820B mUnk_108;
    /* 11c */ Unk02101820B mUnk_11c;
    /* 130 */ Unk02101820B mUnk_130;
    /* 144 */ Unk02101820B mUnk_144;
    /* 158 */ Unk02101820B mUnk_158;
    /* 16c */ Unk02101820B mUnk_16c;
    /* 180 */ Unk02101820B mUnk_180;
    /* 194 */ Unk02101820B mUnk_194;
};

void func_ov000_020ff30c(s32 a, s32 b, s32 c, s32 d, u32 e, s32 *f, s32 *g, s32 *h);
void func_ov000_02100910(Unk02101820B *a, s32 b, s16 c, s32 d, s16 e, s32 f, s32 g, s32 h, s32 i);
void func_ov000_02100a5c(Unk02101820B *a, s32 b, s32 c, s32 d, s16 e, s32 f, s32 g, s32 h);
void func_ov000_020ffee4(void *a, Unk02101820B *b, s32 c, s32 d, s16 e);
void func_ov000_020ffb78(s32 a, s16 b, s16 c);

extern "C" s32 _s32_div_f(s32 a, s32 b);
s16 func_ov000_02100f84(s32 a);
s16 func_ov000_02100f6c(s32 a);
extern "C" s32 func_ov000_02100fa0(s32 a);

class UnkStruct_020fdb7c {
public:
    UnkStruct_020fdb7c();
    ~UnkStruct_020fdb7c();
    void func_ov000_020fcc28();
    void func_ov000_020fca74(s32 a);
    s32 func_ov000_020fca78();
    void func_ov000_020fca7c(s32 a);
    void func_ov000_020fca84();
    void func_ov000_020fca8c();

    /* 00 */ Unk020fdb7cB *mUnk_00;
    /* 04 */ Back *mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 mUnk_0f;
    /* 10 */ u8 mUnk_10[0x4];
    /* 14 */ u32 mUnk_14;
    /* 18 */ u32 mUnk_18;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 pad_1d[0x3];
    /* 20 */ UnkStruct_020b7ac8 mUnk_20;
};

void func_ov000_020fcb50(s32 a, s16 b);
