#pragma once

#include "types.h"
#include "main/code_02003260.h"
#include "code_020c1750.h"
#include "main/unk_types.h"
#include "main/code_02002e00.h"
#include "main/code_02017b34.h"
#include "main/code_02040018.h"

class UnkStruct_020a2fb4B {
public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0c();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1c();
    virtual void vfunc_20();
    virtual void vfunc_24();
    virtual void vfunc_28();
    virtual void vfunc_2c();
    virtual void vfunc_30();
    virtual void vfunc_34();
    virtual void vfunc_38();
    virtual void vfunc_3c();
    virtual void vfunc_40();
    virtual void vfunc_44();
    virtual void vfunc_48();
    virtual void vfunc_4c();
    virtual void vfunc_50();
    virtual void vfunc_54();
    virtual void vfunc_58();
    virtual void vfunc_5c();
    virtual void vfunc_60();
    virtual void vfunc_64();
    virtual void vfunc_68();
    virtual void vfunc_6c();
    virtual void vfunc_70();
    virtual void vfunc_74();
    virtual void vfunc_78();
    virtual void vfunc_7c();
    virtual void vfunc_80();
    virtual void vfunc_84();
    virtual void vfunc_88();
    virtual void vfunc_8c();
    virtual void vfunc_90();
    virtual void vfunc_94();
    virtual void vfunc_98();
    virtual void vfunc_9c();
    virtual void vfunc_a0();
    virtual void vfunc_a4();
    virtual void vfunc_a8();
    virtual void vfunc_ac();
    virtual void vfunc_b0();
    virtual void vfunc_b4();
    virtual void vfunc_b8();
    virtual void vfunc_bc(s32 a);
    virtual void vfunc_c0();
    virtual void vfunc_c4();
    virtual void vfunc_c8();
    virtual void vfunc_cc();
    virtual void vfunc_d0();
    virtual void vfunc_d4();
    virtual void vfunc_d8();
    virtual void vfunc_dc();
    virtual void vfunc_e0();
    virtual void vfunc_e4();
    virtual void vfunc_e8();
    virtual void vfunc_ec();
    virtual void vfunc_f0();
    virtual void vfunc_f4();
    virtual void vfunc_f8();
    virtual void vfunc_fc();
    virtual void vfunc_100();
    virtual void vfunc_104();
    virtual void vfunc_108();
    virtual void vfunc_10c();
    virtual void vfunc_110();
    virtual void vfunc_114();
    virtual void vfunc_118();
    virtual void vfunc_11c();
    virtual void vfunc_120();
    virtual Vec3 vfunc_124();
    virtual void vfunc_128(Vec3 *a);
    virtual void vfunc_12c();
    virtual Vec3 *vfunc_130();
    virtual void vfunc_134(s32 a);
    virtual s32 vfunc_138();
    /* 0x04 */ u8 mUnk_04[0x2bb];
    /* 0x2bf */ u8 mUnk_2bf;
    /* 0x2c0 */ u8 mUnk_2c0[0x38];
    /* 0x2f8 */ void *mUnk_2f8;
    /* 0x2fc */ u8 mUnk_2fc;
    /* 0x2fd */ u8 mUnk_2fd[0x11b];
    /* 0x418 */ u32 mUnk_418;
};

struct UnkStruct_020a2fb4 {
    /* 0x00 */ u8 mUnk_00[0x28];
    /* 0x28 */ s32 mUnk_28;
    /* 0x2c */ u8 mUnk_2c[8];
    /* 0x34 */ s32 mUnk_34[75];
    /* 0x160 */ s32 mUnk_160;
};

extern s16 data_020df688[];
extern s32 data_020df228[];

void func_02002bcc(UnkStruct_02003b30 *a, UnkStruct_020a2fb4B *b, Vec3 *c);
void func_02002cd8(UnkStruct_02003b30 *a, UnkStruct_020a2fb4B *b, Unk02003260A *c, s32 d);
void func_02002c68(UnkStruct_02003b30 *a, UnkStruct_020a2fb4B *b, Unk02003260A *c, s32 d);
void func_02002d48(UnkStruct_02003b30 *a, UnkStruct_020a2fb4B *b, s32 c, s32 d);
int func_020c1b28(int a, int b);
void func_020b132c(Vec3 *a);
s32 func_020a5304(s32 a);
Vec3 func_0209b054(void *a, s32 b);
s32 func_02003128(UnkStruct_02003b30 *a, s32 b);
s32 func_0205687c(void *a, s32 b);
Vec3 func_02050244(void *a, s32 b);
s32 func_020501e4(void *a, s32 b);
void func_020c80ec(void);
void func_0206f048(void *a, s32 b);
void func_0206be10(void *a, UnkStruct_020a2fb4B *b);
