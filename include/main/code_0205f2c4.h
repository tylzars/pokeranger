#pragma once

#include "types.h"
#include "main/code_02061324.h"

struct Unk0205ed84H;
class Unk020519ccC;
class UnkStruct_020519cc;

struct Unk0205f2c4B {
    /* 00 */ u8 pad_00[0x14];
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ u8 pad_20[0xc];
};

struct Unk0205f2c4C {
    /* 00 */ u8 pad_00[0x2c];
};

struct Unk0205f2c4D {
    /* 00 */ u8 pad_00[0x1d];
    /* 1d */ u8 mUnk_1d;
    /* 1e */ u8 pad_1e[0xa];
    /* 28 */ s32 mUnk_28;
    /* 2c */ u8 pad_2c[0xc];
};

struct Unk0205f2c4E : public Unk0205f2c4D {};

struct Unk0205f2c4F {
    /* 00 */ u8 pad_00[0xc];
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u8 pad_18[0xa4];
};

struct Unk0205f2c4G {
    /* 00 */ u8 pad_00[0x3c];
};

struct Unk0205f2c4H;

struct Unk0205f2c4V {
    /* 00 */ void *mUnk_00;
    /* 04 */ void *mUnk_04;
    /* 08 */ void (*mUnk_08)(Unk0205f2c4H *);
    /* 0c */ void (*mUnk_0c)(Unk0205f2c4H *);
    /* 10 */ void (*mUnk_10)(Unk0205f2c4H *);
};

struct Unk0205f2c4H {
    /* 00 */ Unk0205f2c4V *mUnk_00;
    /* 04 */ u8 pad_04[0x5c];
};

struct Unk0205f778B;
struct Unk0205f778C;
struct Unk0205f778D;

extern Unk0205ed84H data_020e7b5c;

// Declared here until the code that defines them is added.
void func_02061c34(Unk0205f2c4B *a);
void func_02061e9c(Unk0205f2c4B *a);
void func_02061eec(Unk0205f2c4B *a);
void func_020613a0(Unk0205f2c4C *a);
void func_0206159c(Unk0205f2c4C *a);
void func_02061604(Unk0205f2c4C *a);
void func_02061718(Unk0205f2c4D *a);
void func_02061b08(Unk0205f2c4D *a);
void func_02061b0c(Unk0205f2c4D *a);
void func_02061058(Unk02061324 *a);
void func_0206118c(Unk02061324 *a);
void func_02061278(Unk02061324 *a);
void func_020605fc(Unk0205f2c4F *a);
void func_02060960(Unk0205f2c4F *a);
void func_020609d0(Unk0205f2c4F *a);
void func_020602c0(Unk0205f2c4G *a);
void func_02060500(Unk0205f2c4G *a);
void func_02060548(Unk0205f2c4G *a);
void func_0205ff3c(Unk0205f778B *a);
void func_0206025c(Unk0205f778B *a);
void func_02060260(Unk0205f778B *a);
void func_02062064(Unk020519ccC *a);

Unk0205ed84H *func_0205f2c4();
void func_0205f2cc(Unk020519ccC *a);
void func_0205f37c(Unk020519ccC *a);
void func_0205f42c(Unk020519ccC *a);
void func_0205f4e0(Unk020519ccC *a, Vec3 *b);
