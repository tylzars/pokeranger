#pragma once

#include "types.h"
#include "main/code_02096248.h"
#include "main/code_0207208c.h"
#include "main/code_02029284.h"
#include "main/code_02003260.h"

struct Unk0201c9c4B;
class UnkStruct_02096d18;

struct Unk020ebd00 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ const u8 *mUnk_04;
    /* 08 */ const u8 *mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 pad_0e[0x2];
};

extern Unk020ebd00 data_020ebd00[];
extern u8 data_020ebcac[];
extern u8 data_020ebd24[];
extern u8 data_020ebd3c[];
extern u8 data_020ebd54[];
extern u8 data_020ebd6c[];
extern u8 data_020ebd84[];
extern u8 data_020ebd9c[];
extern u8 data_020ebdb4[];
extern u8 data_020ebdcc[];
extern u8 data_020ebde4[];
extern u8 data_020ebdfc[];
extern u8 data_020ebe14[];
extern u8 data_020ebe2c[];
extern u8 data_020ebe44[];
extern u8 data_020ebe5c[];
extern u8 data_020ebe74[];
extern u8 data_020ebe8c[];
extern u8 data_020ebea4[];
extern u8 data_020ebebc[];
extern u8 data_020ebed4[];
extern u8 data_020ebeec[];
extern u8 data_020ebf04[];
extern u8 data_020ebf1c[];
extern u8 data_020ebf34[];
extern u8 data_020ebf4c[];
extern u8 data_020ebf64[];
extern u8 data_020ebf7c[];
extern u8 data_020ebf94[];
extern u8 data_020ebfac[];
extern u8 data_020ebfc4[];
extern u8 data_020ebfdc[];
extern u8 data_020ebff4[];
extern u8 data_020ec00c[];
extern u8 data_020ec024[];
extern u8 data_020ec084[];
extern u8 data_020ec09c[];
extern u8 data_020ec0b4[];

Unk02096248B *func_02097440(Unk02096248B **a, s32 b);
void func_02097160(UnkStruct_02096d18 *a, s32 b);
void func_020972dc(UnkStruct_02096d18 *a);

class UnkStruct_020979b0 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    UnkStruct_020979b0();
    virtual ~UnkStruct_020979b0();
    virtual void func_v2();

    /* 004 */ UnkStruct_020979b0 *mUnk_004;
    /* 008 */ UnkStruct_020979b0 *mUnk_008;
    /* 00c */ u8 mUnk_00c;
    /* 00d */ u8 pad_00d[0x3];
    /* 010 */ u8 mUnk_010;
    /* 011 */ u8 mUnk_011;
    /* 012 */ u8 mUnk_012;
    /* 013 */ u8 mUnk_013;
    /* 014 */ u8 mUnk_014;
    /* 015 */ u8 mUnk_015;
    /* 016 */ u8 mUnk_016;
    /* 017 */ u8 mUnk_017;
    /* 018 */ u8 mUnk_018;
    /* 019 */ u8 pad_019[0x7];
    /* 020 */ s32 mUnk_020;
    /* 024 */ u16 mUnk_024[0x300];
    /* 624 */ Unk0201c9c4B *mUnk_624;
    /* 628 */ Unk02096248 mUnk_628;
    /* 64c */ u8 mUnk_64c;
    /* 64d */ u8 mUnk_64d;
    /* 64e */ u16 mUnk_64e[0x201];
    /* a50 */ s32 mUnk_a50;
    /* a54 */ u16 mUnk_a54;
    /* a56 */ u16 mUnk_a56;
    /* a58 */ u16 mUnk_a58;
    /* a5a */ u8 mUnk_a5a;
    /* a5b */ u8 pad_a5b[0x1];
    /* a5c */ u16 mUnk_a5c;
    /* a5e */ u8 mUnk_a5e;
    /* a5f */ u8 pad_a5f[0x1];
    /* a60 */ s32 mUnk_a60;
    /* a64 */ void (*mUnk_a64)(void *, s32, s32);
    /* a68 */ void (*mUnk_a68)(void *, s32, s32);
};

u32 func_020975ec(UnkStruct_020979b0 *a);
u32 func_02097604(UnkStruct_020979b0 *a);
u32 func_02097614(UnkStruct_020979b0 *a);
u32 func_02097620(UnkStruct_020979b0 *a);
void func_02097598(UnkStruct_020979b0 *a);
void func_0209762c(UnkStruct_020979b0 *a);
u32 func_020976e0(UnkStruct_020979b0 *a);
u32 func_020976f4(UnkStruct_020979b0 *a);
void func_02097708(UnkStruct_020979b0 *a, u8 b, u8 c, u8 d);
void func_02097718(UnkStruct_020979b0 *a);
s32 func_02097724(UnkStruct_020979b0 *a);
s32 func_02097738(UnkStruct_020979b0 *a);
void func_0209774c(UnkStruct_020979b0 *a);
void func_02097768(UnkStruct_020979b0 *a);
void func_02097778(UnkStruct_020979b0 *a);
void func_02097794(UnkStruct_020979b0 *a, s32 b);
void func_020977b0(UnkStruct_020979b0 *a);
void func_020977d0(UnkStruct_020979b0 *a);
void func_02097808(UnkStruct_020979b0 *a);
void func_0209782c(UnkStruct_020979b0 *a, u8 b, u8 c);
void func_02097838(UnkStruct_020979b0 *a);
void func_020978d4(UnkStruct_020979b0 *a);

class UnkStruct_020972e8 : public UnkStruct_02029434 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    UnkStruct_020972e8();
    virtual ~UnkStruct_020972e8();

    /* 50 */ s32 mUnk_50;
};

void func_02097aa8(UnkStruct_020972e8 *a, s32 b);

inline Unk020f4fd0::Unk020f4fd0() {
    data_020f4fd0 = this;
    mUnk_00 = 0;
    func_02097440(&mUnk_00, 0);
}

inline Unk020f4fd0::~Unk020f4fd0() {
    Unk02096248B *p = mUnk_00;
    if (p != 0) {
        if (p != 0) {
            if (p->mUnk_04 != 0) {
                func_020b20b0(p->mUnk_04);
            }
            if (p->mUnk_00 != 0) {
                func_020b20b0(p->mUnk_00);
            }
            func_020b20cc(p);
        }
    }
    data_020f4fd0 = 0;
}
