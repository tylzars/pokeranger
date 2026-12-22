#pragma once

#include "types.h"
#include "main/code_0205f2c4.h"
#include "main/code_020b62ac.h"

struct Unk0205f738;
struct Unk0205f2c4F;
struct Unk0205f2c4G;
struct Unk0205f778B;
struct Unk02061324B;
class Map;

class MapWeatherSmoke {
public:
    MapWeatherSmoke(Map *a);
    virtual ~MapWeatherSmoke();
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
    /* 34 */ Map *mUnk_34;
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

class MapWeatherSmokeWhite : public MapWeatherSmoke {
public:
    MapWeatherSmokeWhite(Map *a, s32 b);
    virtual ~MapWeatherSmokeWhite();
    virtual void vfunc_2();

    /* 4c */ s32 mUnk_4c;
    /* 50 */ Vec3 mUnk_50;
    /* 5c */ u8 pad_5c[0x4];
};

void *func_02060c48(void *a, Map *b, s32 c);
void func_0205ff3c(Unk0205f778B *a);
void func_020601ec(Unk0205f778B *a, s32 b);
void func_0206025c(Unk0205f778B *a);
void func_02060260(Unk0205f778B *a);
Unk0205f778B *func_02060290(Unk0205f778B *a);
Unk0205f778B *func_020602a0(Unk0205f778B *a, Map *b);
void func_020602c0(Unk0205f2c4G *a);
void func_02060500(Unk0205f2c4G *a);
void func_02060548(Unk0205f2c4G *a);
Unk0205f2c4G *func_020605a8(Unk0205f2c4G *a);
Unk0205f2c4G *func_020605b8(Unk0205f2c4G *a, Map *b);
void func_020605fc(Unk0205f2c4F *a);
void func_02060960(Unk0205f2c4F *a);
void func_020609d0(Unk0205f2c4F *a);
void func_02060a44(Unk0205f2c4F *a, s32 b);
void func_02060a60(Unk0205f2c4F *a, s32 b);
Unk0205f2c4F *func_02060a7c(Unk0205f2c4F *a);
Unk0205f2c4F *func_02060a94(Unk0205f2c4F *a, Map *b);
void func_02061058(Unk02061324B *a);
void func_0206118c(Unk02061324B *a);
void func_02061278(Unk02061324B *a);

extern s32 data_020e7b6c;
extern s32 data_020e7b70;
extern s32 data_020e7b74;
extern s32 data_020e7b78;
extern s32 data_020e7b7c;
extern s32 data_020e7b80;

struct Unk02061324 {
    /* 00 */ u8 pad_00[0x11];
    /* 11 */ u8 mUnk_11;
    /* 12 */ u8 pad_12[2];
    /* 14 */ s32 mUnk_14;
    /* 18 */ u8 pad_18[4];
    /* 1c */ u16 mUnk_1c;
    /* 1e */ u16 mUnk_1e;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
};

class Map;

struct Unk02061324B {
    /* 00 */ Map *mUnk_00;
    /* 04 */ Unk020b63a0 mUnk_04;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 mUnk_11;
    /* 12 */ u8 pad_12[2];
    /* 14 */ s32 mUnk_14;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u16 mUnk_1a;
    /* 1c */ u16 mUnk_1c;
    /* 1e */ u16 mUnk_1e;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
};

void func_02061324(Unk02061324 *a, s32 b);
void func_02061344(Unk02061324 *a, s32 b);

Unk02061324B *func_0206136c(Unk02061324B *a);
Unk02061324B *func_0206137c(Unk02061324B *a, Map *b);
void func_020613a0(Unk0205f2c4C *a);

class Unk020519ccC;

struct Unk020613ccB {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ u8 *mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
};

struct Unk020e7c0c {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
};

extern Unk020e7c0c data_020e7c0c[];

void func_020613cc(Map *a, Unk020b63a0 *b, u32 c, s32 d, s32 e, s32 f, s32 g);
void func_0206159c(Unk0205f2c4C *a);
void func_02061604(Unk0205f2c4C *a);
void func_02061694(Unk0205f2c4C *a, s32 b);
void func_020616b0(Unk0205f2c4C *a, s32 b);
Unk0205f2c4C *func_020616d4(Unk0205f2c4C *a);
Unk0205f2c4C *func_020616e4(Unk0205f2c4C *a, Map *b);
Unk0205f2c4D *func_02061700(Unk0205f2c4D *a, Map *b);
void func_02061718(Unk0205f2c4D *a);
void func_02061b08(Unk0205f2c4D *a);
void func_02061b0c(Unk0205f2c4D *a);
Unk0205f2c4D *func_02061b74(Unk0205f2c4D *a);
Unk0205f2c4E *func_02061b88(Unk0205f2c4E *a);
Unk0205f2c4E *func_02061b9c(Unk0205f2c4E *a, Map *b, s32 c, s32 d, s32 e);
Unk0205f2c4D *func_02061be8(Unk0205f2c4D *a, Map *b, s32 c, s32 d, s32 e);
void func_02061c34(Unk0205f2c4B *a);
void func_02061e9c(Unk0205f2c4B *a);
void func_02061eec(Unk0205f2c4B *a);
Unk0205f2c4B *func_02061ef0(Unk0205f2c4B *a);
Unk0205f2c4B *func_02061f08(Unk0205f2c4B *a, Map *b);
void func_02061f70(Unk020519ccC *a, Unk020b63a0 *b, const char *c, s32 d);
void func_02062064(Unk020519ccC *a);
u8 *func_020620d0(Unk020519ccC *a, u8 *b, u32 c);

class Unk020519ccC;
class Map;

struct Unk0205f778B {
    /* 00 */ Map *mUnk_00;
    /* 04 */ Unk020b63a0 mUnk_04;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 mUnk_11;
    /* 12 */ u16 mUnk_12;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
};

struct Unk0205f778C {
    /* 00 */ Map *mUnk_00;
    /* 04 */ Unk020b63a0 mUnk_04;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u8 mUnk_18;
    /* 19 */ u8 mUnk_19;
    /* 1a */ s16 mUnk_1a;
    /* 1c */ s16 mUnk_1c;
    /* 1e */ u16 mUnk_1e;
    /* 20 */ u16 mUnk_20;
    /* 22 */ u8 pad_22[0x2];
};

struct Unk0205f778D {
    /* 00 */ Map *mUnk_00;
    /* 04 */ Unk020b63a0 mUnk_04;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 mUnk_11;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
};

extern char data_020e7c6c[];
extern char data_020e7c7c[];
extern char data_020e7ce0[];

void func_0205f778(Unk0205f738 *a, s32 b, s32 c);
void func_0205f9e0(Unk0205f778C *a);
void func_0205f9e8(Unk0205f778C *a);
void func_0205fb54(Unk0205f778C *a);
void func_0205fb94(Unk0205f778C *a);
Unk0205f778C *func_0205fbb4(Unk0205f778C *a);
Unk0205f778C *func_0205fbc4(Unk0205f778C *a, Map *b);
void func_0205fbe8(Unk0205f778D *a);
void func_0205fbf4(Unk0205f778D *a);
void func_0205fbfc(Unk0205f778D *a);
void func_0205fc04(Unk0205f778D *a);
void func_0205fe94(Unk0205f778D *a);
void func_0205fed4(Unk0205f778D *a);
Unk0205f778D *func_0205fee8(Unk0205f778D *a);
Unk0205f778D *func_0205fef8(Unk0205f778D *a, Map *b);
s32 func_0205ff18(Unk0205f778B *a);
void func_0205ff30(Unk0205f778B *a);
