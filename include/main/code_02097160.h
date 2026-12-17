#pragma once

#include "types.h"
#include "main/code_02096af4.h"
#include "main/code_020b20b0.h"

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
