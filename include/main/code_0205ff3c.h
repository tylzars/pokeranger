#pragma once

#include "types.h"
#include "main/code_020b63a0.h"

struct Unk0205f2c4F;
struct Unk0205f2c4G;
struct Unk0205f778B;
struct Unk02061324B;
class UnkStruct_020519cc;

class UnkStruct_02060fd4 {
public:
    UnkStruct_02060fd4(UnkStruct_020519cc *a);
    virtual ~UnkStruct_02060fd4();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual void vfunc_5(s32 a);
    virtual void vfunc_6(s32 a);

    /* 04 */ Unk020b63a0 mUnk_04;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 pad_11;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u8 pad_1a[0x2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ UnkStruct_020519cc *mUnk_34;
    /* 38 */ u8 mUnk_38;
    /* 39 */ u8 mUnk_39;
    /* 3a */ u16 mUnk_3a;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ u8 mUnk_44;
    /* 45 */ u8 mUnk_45;
    /* 46 */ u8 mUnk_46;
    /* 47 */ u8 mUnk_47;
    /* 48 */ u8 mUnk_48;
    /* 49 */ u8 mUnk_49;
    /* 4a */ u8 mUnk_4a;
    /* 4b */ u8 mUnk_4b;
};

class UnkStruct_02060c48 : public UnkStruct_02060fd4 {
public:
    UnkStruct_02060c48(UnkStruct_020519cc *a, s32 b);
    virtual ~UnkStruct_02060c48();
    virtual void vfunc_2();

    /* 4c */ s32 mUnk_4c;
    /* 50 */ Vec3 mUnk_50;
    /* 5c */ u8 pad_5c[0x4];
};

void *func_02060c48(void *a, UnkStruct_020519cc *b, s32 c);
void func_0205ff3c(Unk0205f778B *a);
void func_020601ec(Unk0205f778B *a, s32 b);
void func_0206025c(Unk0205f778B *a);
void func_02060260(Unk0205f778B *a);
Unk0205f778B *func_02060290(Unk0205f778B *a);
Unk0205f778B *func_020602a0(Unk0205f778B *a, UnkStruct_020519cc *b);
void func_020602c0(Unk0205f2c4G *a);
void func_02060500(Unk0205f2c4G *a);
void func_02060548(Unk0205f2c4G *a);
Unk0205f2c4G *func_020605a8(Unk0205f2c4G *a);
Unk0205f2c4G *func_020605b8(Unk0205f2c4G *a, UnkStruct_020519cc *b);
void func_020605fc(Unk0205f2c4F *a);
void func_02060960(Unk0205f2c4F *a);
void func_020609d0(Unk0205f2c4F *a);
void func_02060a44(Unk0205f2c4F *a, s32 b);
void func_02060a60(Unk0205f2c4F *a, s32 b);
Unk0205f2c4F *func_02060a7c(Unk0205f2c4F *a);
Unk0205f2c4F *func_02060a94(Unk0205f2c4F *a, UnkStruct_020519cc *b);
void func_02061058(Unk02061324B *a);
void func_0206118c(Unk02061324B *a);
void func_02061278(Unk02061324B *a);

extern s32 data_020e7b6c;
extern s32 data_020e7b70;
extern s32 data_020e7b74;
extern s32 data_020e7b78;
extern s32 data_020e7b7c;
extern s32 data_020e7b80;
