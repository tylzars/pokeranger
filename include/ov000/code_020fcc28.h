#pragma once

#include "types.h"
#include "main/code_02096248.h"

struct Unk02101820B {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ u32 mUnk_10;
};

struct Unk020fcc28C {
    /* 00 */ void *mUnk_00;
    /* 04 */ Unk02101820B mUnk_04[21];
};

class UnkStruct_020fcc28D {
public:
    virtual ~UnkStruct_020fcc28D();
    virtual void func_v2(s32 a);
};

struct Unk020fdb7cB {
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ Unk02101820B mUnk_08;
    /* 1c */ Unk02101820B mUnk_1c;
};

struct Unk020fcc28 {
    /* 00 */ Unk020fdb7cB *mUnk_00;
    /* 04 */ Unk020fcc28C *mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 mUnk_0f;
    /* 10 */ u8 mUnk_10[0x4];
    /* 14 */ u32 mUnk_14;
    /* 18 */ u32 mUnk_18;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 pad_1d[0x3];
    /* 20 */ UnkStruct_020fcc28D mUnk_20;
};

void func_ov000_020fcc28(Unk020fcc28 *a);

extern u8 data_ov000_02101820[];
extern u8 data_ov000_021017fc[];
extern char data_ov000_02101e34[];
extern char data_ov000_02101e14[];
extern char data_ov000_02101df0[];
extern char data_ov000_02101dcc[];
extern char data_ov000_02101dac[];
extern char data_ov000_02101d8c[];
extern char data_ov000_02101d6c[];
extern char data_ov000_02101d4c[];
extern u8 data_ov000_02101008[];
extern u8 data_ov000_02100fc4[];
extern char data_ov000_02101d34[];
extern char data_ov000_02101d1c[];
extern char data_ov000_02101e94[];
extern char data_ov000_02101e7c[];
extern char data_ov000_02101e68[];
extern char data_ov000_02101e54[];
extern char data_ov000_02101d04[];
extern char data_ov000_02101cec[];
extern char data_ov000_02101cd8[];
extern char data_ov000_02101cc4[];
extern char data_ov000_02101cb0[];
extern char data_ov000_02101c9c[];
extern char data_ov000_02101c88[];
extern char data_ov000_02101c74[];
extern char data_ov000_02101c60[];
extern char data_ov000_02101c4c[];
extern char data_ov000_02101c38[];
extern char data_ov000_02101c24[];
extern char data_ov000_02101c0c[];
extern char data_ov000_02101bf4[];
extern Unk020fdb7cB *data_ov000_02101ec4;

#include "registers.h"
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

void func_ov000_020ff30c(s32 a, s32 b, s32 c, s32 d, u32 e, s32 *f, s32 *g, s32 *h);

extern s32 data_ov000_02101788;
extern s32 data_ov000_021017a4;

struct Unk020fdb7cB;
struct Unk02101820B;
class UnkStruct_021017fc;

extern s32 data_ov000_02101790;
extern s32 data_ov000_02101794;
extern s32 data_ov000_02101798;
extern s32 data_ov000_0210179c;
extern s32 data_ov000_021017a0;

void func_ov000_02100910(Unk02101820B *a, s32 b, s16 c, s32 d, s16 e, s32 f, s32 g, s32 h, s32 i);
void func_ov000_021005d0(Unk020fdb7cB *a, s32 b);
void func_ov000_02100500(Unk020fdb7cB *a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_ov000_0210021c(UnkStruct_021017fc *a, s32 b);
void func_ov000_020fff9c(UnkStruct_021017fc *a, u32 b);
void func_ov000_020ffee4(void *a, Unk02101820B *b, s32 c, s32 d, s16 e);
void func_ov000_020ffcfc(UnkStruct_021017fc *a, s32 b, s16 c, s16 d);
void func_ov000_020ffbf4(UnkStruct_021017fc *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
void func_ov000_020ffb78(s32 a, s16 b, s16 c);
void func_ov000_020ff6f0(UnkStruct_021017fc *a, s32 b);

struct Unk02101820B;

Unk02101820B *func_ov000_02100ebc(Unk02101820B *g, s32 a, void *b, s32 c, s32 d, void *e, s32 f);
Unk02101820B *func_ov000_02100d68(Unk02101820B *g, s32 a, const char *b, s32 c, s32 d, const char *e, s32 f);
extern "C" s32 _s32_div_f(s32 a, s32 b);
s16 func_ov000_02100f84(s32 a);
s16 func_ov000_02100f6c(s32 a);
void func_ov000_02100c84(Unk02101820B *a, s32 b, s32 c, s32 d);
void func_ov000_02100b68(Unk02101820B *a, s32 b, s32 c, s32 d, s32 e);
s32 func_ov000_02100fa0(s32 a);
