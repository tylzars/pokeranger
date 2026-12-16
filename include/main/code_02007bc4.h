#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_02002e00.h"
#include "main/code_020140ac.h"
#include "main/code_02017b34.h"
#include "main/code_020b12fc.h"
#include "main/code_020b132c.h"
#include "main/code_020029a8.h"

class UnkStruct_02007bc4;

class UnkStruct_B {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual s32 vfunc_3();
    virtual Vec3 *vfunc_4();

    /* 0x04 */ u8 mUnk_04;
    /* 0x05 */ u8 mUnk_05;
    /* 0x06 */ u8 mUnk_06;
    /* 0x07 */ u8 mUnk_07[0x2d];
    /* 0x34 */ UnkStruct_02007bc4 *mUnk_34;
};

class UnkStruct_02007bc4 : public Unk02003260A {
public:
    virtual void vfunc_134(s32 a);
    virtual s32 vfunc_138();
    virtual void vfunc_13c();
    virtual Vec3 *vfunc_140();
    virtual void vfunc_144();
    virtual void vfunc_148();
    virtual void vfunc_14c(struct Unk0206549c *a);
    virtual void vfunc_150();
    virtual void vfunc_154();
    virtual void vfunc_158();
    virtual void vfunc_15c();
    virtual void vfunc_160();
    virtual void vfunc_164();
    virtual void vfunc_168();
    virtual void vfunc_16c();
    virtual s32 vfunc_170(UnkStruct_02007bc4 *a);
    virtual void vfunc_174();
    virtual void vfunc_178();
    virtual void vfunc_17c();
    virtual void vfunc_180();
    virtual void vfunc_184();
    virtual void vfunc_188();
    virtual s32 vfunc_18c();
    virtual void vfunc_190(s32 a);

    void func_02007bc4(UnkStruct_B *param_1);
    s32 func_0200812c();
    s32 func_02008158();
    s32 func_02008160();
    s32 func_0200818c();
    void func_02008194();
    s32 func_0200820c(s32 param_1);
    s32 func_02008238();
    s32 func_0200827c();
    s32 func_0200828c();
    void func_02008298(s32 param_1);
    void func_020082d4();
    void func_0200a0d8();
    void func_020090d8();
    void func_0200a03c();
    void func_02008308(s32 param_1);
    s32 func_02008364(Unk02003260A *param_1, s32 param_2, s32 param_3);
    Unk02003260A *func_02008488();
    s32 func_02008618(Unk02003260A *param_1);
    s32 func_02008744(Vec3 *param_1);
    s32 func_02008878();
    s32 func_020079d4();
    s32 func_020079e8();
    s32 func_02007a00();
    s32 func_02007a08();
    s32 func_02007a1c();
    s32 func_02007a24();
    void func_02007a30(s32 a);
    s32 func_02007a44(s32 a, s32 b, s32 c);
    u8 *func_02007a70();
    s32 func_0200889c();
    s32 func_020088b0();
    s32 func_020088c0(Unk02003260A *a);
    s32 func_020088f4();
    s32 func_02008918();
    s32 func_02008940();
    s32 func_02008968(s32 a);
    s32 func_02008a48(s32 a, s32 b, s32 c, u8 d);
    s32 func_02008a7c();
    s32 func_02008a84(s32 a, s32 b, s32 c, s32 d);
    s32 func_02008ab8();
    s32 func_02008ac0();
    void func_02008ae4();
};

struct UnkStruct_T {
    u8 mUnk_00;
    u8 mUnk_01[19];
};

extern UnkStruct_T data_020dcd5f[];
extern UnkStruct_T data_020dcd60[];
extern UnkStruct_T data_020dcd61[];
extern UnkStruct_T data_020dcd62[];
extern UnkStruct_T data_020dcd63[];

void func_020117f4();
void func_0200ff9c(UnkStruct_02007bc4 *param_1);
void func_0200fda4(UnkStruct_02007bc4 *param_1);
s32 func_020583fc(void *param_1, Vec3 *param_2);
s32 func_02010fdc();
void func_0200e9dc(UnkStruct_02007bc4 *param_1);
s32 func_0200fb18(UnkStruct_02007bc4 *param_1, s32 param_2);
s32 func_0200e998(UnkStruct_02007bc4 *param_1);
void func_020102b4(UnkStruct_02007bc4 *param_1);
void func_02010114(UnkStruct_02007bc4 *param_1);
void func_0200f29c(UnkStruct_02007bc4 *param_1, Unk02003260A *param_2);
void func_0200f410(UnkStruct_02007bc4 *param_1);
void func_0201044c(UnkStruct_02007bc4 *param_1);
void func_0200dc84(UnkStruct_02007bc4 *param_1);
void func_0200f50c(UnkStruct_02007bc4 *param_1);
void func_0200f3a0(UnkStruct_02007bc4 *param_1);
void func_020102f4(UnkStruct_02007bc4 *param_1, s32 param_2, s32 param_3);
void func_02014094(UnkStruct_02007bc4 *param_1, s32 param_2);
void func_0200eb30(UnkStruct_02007bc4 *param_1, Vec3 *param_2);
void func_0200ebf4(UnkStruct_02007bc4 *param_1);
s32 func_020b1228(Vec3 *param_1);
Vec3 *func_020b13b4(Vec3 *param_1, s32 param_2);

void func_0200f8f8(UnkStruct_02007bc4 *param_1, Vec3 *param_2, s32 param_3);
void func_0200f9dc(UnkStruct_02007bc4 *param_1, Vec3 *param_2, s32 param_3);
void func_0200f984(UnkStruct_02007bc4 *param_1);
void func_0200fa74(UnkStruct_02007bc4 *param_1);

#pragma thumb on
s32 func_02017af0(Unk02017a30 *param_1, Unk02003260A *param_2);
void func_02004ed4(UnkStruct_02007bc4 *param_1, s32 param_2);
#pragma thumb off
