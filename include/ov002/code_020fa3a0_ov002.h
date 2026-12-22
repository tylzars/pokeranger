#pragma once

#include "types.h"

struct Unk02003260C;
class ModeField;

struct Unk02003260A;
struct Unk02003260C;
struct Unk020fb90c;
class UnkStruct_02007bc4;
class UnkStruct_020346f0;
class ModeField;

s32 func_ov002_02108820(s32 a);
s32 func_ov002_02108898(s32 a);
void func_ov002_021088dc(s32 a);
UnkStruct_02007bc4 *func_ov002_0210893c(Unk02003260C *a);
void func_ov002_02108994(s32 a, Vec3 b, u8 c, u8 d);
void func_ov002_021089dc(s32 a, Unk02003260A *b);
s32 func_ov002_02108aac(s32 a);
void func_ov002_02108adc(s32 a, Vec3 *b);
void func_ov002_02108b20(s32 a, Vec3 *b);
void func_ov002_02108b70(s32 a, Vec3 *b);
void func_ov002_02108bc0(s32 a);
void func_ov002_02108cb0(s32 a, u8 b);
void func_ov002_02108cdc(s32 a, Vec3 *b);
void func_ov002_02108d70(s32 a, Unk02003260A *b);

class Unk02108820B {
public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual class UnkStruct_02007bc4 *vfunc_0c();
};

struct Unk02108820C {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

class Unk02108820B;
class ModeField;

class Unk021098f0A {
public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(s32 a);
};

class Unk02108820B;
struct Unk02108820C;
class ModeField;

class ModeField;

struct Unk0210a8c0B {
    /* 00 */ s32 mUnk_00[4];
};

struct Unk0210b130C {
    /* 00 */ s32 mUnk_00[13];
};

struct Unk0210b130B {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ Unk0210b130C mUnk_04;
    /* 38 */ s16 mUnk_38;
    /* 3a */ u16 mUnk_3a;
    /* 3c */ s32 mUnk_3c;
};

struct Unk0210b130A {
    void func_ov002_0210b130(s32 b);
    /* 0000 */ u8 pad_0000[0xec4];
    /* 0ec4 */ u8 mUnk_0ec4;
    /* 0ec5 */ u8 pad_0ec5[0x1];
    /* 0ec6 */ u16 mUnk_0ec6;
    /* 0ec8 */ u8 pad_0ec8[0x18];
    /* 0ee0 */ Unk0210b130B mUnk_0ee0[24];
    /* 14e0 */ u8 mUnk_14e0;
    /* 14e1 */ u8 pad_14e1[0x2b];
    /* 150c */ u8 mUnk_150c;
    /* 150d */ u8 pad_150d[0xf];
    /* 151c */ u8 mUnk_151c;
    /* 151d */ u8 pad_151d[0x3];
    /* 1520 */ s32 mUnk_1520;
    /* 1524 */ s32 mUnk_1524;
    /* 1528 */ s32 mUnk_1528;
    /* 152c */ u8 mUnk_152c;
    /* 152d */ u8 mUnk_152d;
    /* 152e */ u8 pad_152e[0x2];
    /* 1530 */ s32 mUnk_1530;
    /* 1534 */ s32 mUnk_1534;
    /* 1538 */ s32 mUnk_1538;
    /* 153c */ s32 mUnk_153c;
    /* 1540 */ s32 mUnk_1540;
    /* 1544 */ s32 mUnk_1544[32];
    /* 15c4 */ s32 mUnk_15c4[32];
    /* 1644 */ u8 mUnk_1644;
    /* 1645 */ u8 pad_1645[0x803];
    /* 1e48 */ u8 mUnk_1e48;
};

#include "main/code_02003260G.h"
#include "main/code_02046e3c.h"
#include "main/code_02053f40.h"
#include "main/code_02096248.h"
#include "main/code_020b7ac8.h"
#include "main/code_020d59ac.h"

struct Unk02003260A;
struct Billboard;
class UnkStruct_020b0264;
class UnkStruct_020b2690;

struct Unk020fb90c;
class UnkStruct_0204774c;
class Map;
struct Unk020519ccB;
struct Unk02092d04E;

struct Unk020fae10F {
    /* 00 */ const char *mUnk_00[3];
};

struct Unk0210b9d8D {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ UnkStruct_020b2690 *mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
};

struct Unk020fb90cF : Unk02003260G {
    Unk020fb90cF() {
        mUnk_00 = 0;
    }
};

class UnkStruct_020fb560 : public Unk020fb90cF {
public:
    UnkStruct_020fb560();
    ~UnkStruct_020fb560();
    void func_ov002_020fb560();
    void func_ov002_020fb6f8(Unk02003260A *a, Vec3 *b, s16 c);

    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 pad_09;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ u8 pad_0e[0x2];
    /* 10 */ Vec3 mUnk_10;
    /* 1c */ Vec3 mUnk_1c;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ UnkStruct_020b7ac8 mUnk_30;
};

class Unk020fae10D : public UnkStruct_020b4d5c {
public:
    Unk020fae10D() {}
    virtual s32 func_v0();
    virtual void func_v1();
};

struct Unk020fae10B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ Map *mUnk_04;
    /* 08 */ UnkStruct_0204774c *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
};

class UnkStruct_020fae10 : public Unk020fae10B {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    UnkStruct_020fae10(Unk020fae10B *a);
    void func_ov002_020fa95c();
    void func_ov002_020faa4c();
    BOOL func_ov002_020fad88();
    ~UnkStruct_020fae10();

    /* 24 */ Billboard *mUnk_24;
    /* 28 */ Billboard *mUnk_28;
    /* 2c */ Billboard *mUnk_2c;
    /* 30 */ Billboard *mUnk_30;
    /* 34 */ u8 *mUnk_34;
    /* 38 */ u8 *mUnk_38;
    /* 3c */ Unk020fae10D mUnk_3c;
    /* 80 */ u32 mUnk_80[7];
    /* 9c */ s32 mUnk_9c;
    /* a0 */ u8 mUnk_a0;
};

#include "main/code_0209b0fc.h"
#include "main/code_020a7828.h"
#include "main/code_0201f150.h"
#include "main/code_02092d04.h"

struct Unk02003260C;
struct Unk02014c24;
struct Unk0210b130A;
class Unk02040018E;
struct Unk020f18ac;
class MapSnatch;
class Map;

struct Unk020af558A;
class ZSortCamera;
class UnkStruct_020fae10;
class ModeField;

struct Unk020fb90cB {
    Unk020fb90cB() {
        mUnk_00.mUnk_00 = 0;
    }

    /* 00 */ Unk02003260G mUnk_00;
    /* 08 */ s32 mUnk_08;
};

struct Unk020fb90cD {
    /* 00 */ s32 mUnk_00[5];
};

struct Unk020fb90cC {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 mUnk_0a;
    /* 0b */ u8 pad_0b;
    /* 0c */ Unk020fb90cD mUnk_0c;
};

struct Unk020fb90cE {
    Unk020fb90cE() {
        mUnk_08 = 0;
    }

    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 pad_05[0x3];
    union {
        /* 08 */ s32 mUnk_08;
        /* 08 */ Unk02003260G mUnk_08B;
    };
};

struct Unk020fb90cK {
    /* 00 */ s16 mUnk_00;
    /* 02 */ u16 mUnk_02;
};

struct Unk020fb90cH {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 pad_0a[0x2];
    /* 0c */ Unk02003260G mUnk_0c;
};

struct Unk020fb90cI {
    /* 00 */ Unk020fb90cH mUnk_00[8];
};

struct Unk020fb90cL {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

class Unk020fdeb4B;

struct Unk020fb90cJ {
    Unk020fb90cJ() {
        func_0201f4d4((UnkStruct_0201f3d0 *) this);
    }

    /* 00 */ s16 mUnk_00;
};

class Unk0210b9d8C {
public:
    virtual void func_v0();
    virtual void func_v1();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v6();
    virtual void func_v7();
    virtual void func_v8();
    virtual void func_v9();
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17(s32 a, s32 b);
};

struct Unk0210b9d8E {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 pad_01[0x3];
    /* 04 */ s32 mUnk_04;
    /* 08 */ Unk02003260A *mUnk_08;
};

struct Unk020fb90c {
    Unk020fb90c(s32 b, ModeField *c);
    ~Unk020fb90c();

    void func_ov002_020fe8b8_inline() {
        func_020d59ac(mUnk_6c, "");
    }
    void func_ov002_020fb8f4();
    void func_ov002_020fb908(s32 b);
    s32 func_ov002_020fb128();
    void func_ov002_020fb14c();
    void func_ov002_020fb350();
    void func_ov002_020fb74c();
    void func_ov002_020fb778();
    BOOL func_ov002_020fb780();
    BOOL func_ov002_020fb82c();
    void func_ov002_020fb854(BOOL a);
    void func_ov002_020fb898(s32 a, Unk02003260A *b, u8 c);
    s32 func_ov002_020fdeb4();
    s32 func_ov002_020fe284(s32 a, MapSnatch *b);
    s32 func_ov002_020fe4a4(s32 a);
    s32 func_ov002_020fe4c8(s32 a);
    s32 func_ov002_020fe4ec(s32 a);
    s32 func_ov002_020fe510(s32 a);
    s32 func_ov002_020fe534(s32 a);
    s32 func_ov002_020fe558(s32 a);
    void func_ov002_020fe57c();
    void func_ov002_020fe580(s32 a);
    s32 func_ov002_020fe5a0();
    void func_ov002_020fe5c0(s32 a);
    s32 func_ov002_020fe5d4();
    s32 func_ov002_020fe5dc();
    void func_ov002_020fe610(u8 a);
    s32 func_ov002_020fe614(s32 a);
    s32 func_ov002_020fe65c(s32 a);
    s32 func_ov002_020fe668(s32 a, UnkStruct_020346f0 *b, UnkStruct_020346f0 *c, UnkStruct_020346f0 *d);
    s32 func_ov002_020fe6c8(UnkStruct_020346f0 *a, UnkStruct_020346f0 *b);
    s32 func_ov002_020fe710(s32 a, Unk02003260A *b);
    s32 func_ov002_020fe738();
    s32 func_ov002_020fe764();
    s32 func_ov002_020fe7c8(s32 a);
    s32 func_ov002_020fe7e8(s32 a, u8 b);
    s32 func_ov002_020fe81c(s32 a, const char *b, s32 c);
    s32 func_ov002_020fe880(s32 a, u8 b, u8 c);
    s32 func_ov002_020fe8b8(s32 a, UnkStruct_020346f0 *b, u8 c, u8 d);
    s32 func_ov002_020fe9e4(s32 a, const char *b, s32 c);
    s32 func_ov002_020feac0(s32 a, s32 b);
    s32 func_ov002_020febf0(u32 a);
    s32 func_ov002_020feca0(u32 a, s32 b);
    Unk02003260C *func_ov002_020fed34();
    s32 func_ov002_020ff694();
    void func_ov002_020ff7ec();
    void func_ov002_020ff938();
    BOOL func_ov002_020ff9ac();
    s32 func_ov002_020fb90c();
    s32 func_ov002_020fb948();
    void func_ov002_020fb980(s32 b);
    s32 func_ov002_020fb99c();
    u8 func_ov002_020fb9d4();
    s32 func_ov002_020fb9f0();
    void func_ov002_020fbaa8(s32 b);
    void func_ov002_020fbaf8(s32 b);
    s32 func_ov002_020fbbac();
    s32 func_ov002_020fbbbc(s32 b, s32 c);
    void func_ov002_020fbbd4(Unk020fb90cC *b);
    s32 func_ov002_020fbc38();
    s32 func_ov002_020fbca0();
    s32 func_ov002_020fbdac();
    Unk02003260A *func_ov002_020fbf24(s32 b, s32 c);
    void func_ov002_020fc014(s32 b, Unk02003260A *c, Unk02003260A *d, s32 f, s32 e);
    s32 func_ov002_020fc164(s32 b);
    s32 func_ov002_020fc1e4(s32 b);
    s32 func_ov002_020fc264(s32 *b, s32 c);
    void func_ov002_020fc460(u32 b);
    s32 func_ov002_020fc544(u32 b, s32 c);
    s32 func_ov002_020fc5dc(u32 b);
    void func_ov002_020fc654(s32 b);
    s32 func_ov002_020fc6e4(Unk02003260A *b);
    s32 func_ov002_020fc6e8(Unk02003260A *b);
    void func_ov002_020fc738(Unk02003260A *b);
    s32 func_ov002_020fc784(Unk02003260A *b);
    s32 func_ov002_020fd920();
    s32 func_ov002_020fd924();
    s32 func_ov002_020fd938();
    void func_ov002_020ff090();
    void func_ov002_020ff9c8();
    void func_ov002_020ffb50(s32 b);
    s32 func_ov002_020ffbe8();
    void func_ov002_020ffd24(Unk02092d04E *b, u8 c);
    void func_ov002_020ffe4c(Vec3 *b, void *c, u8 d);
    s32 func_ov002_020fff98();
    s32 func_ov002_020fffac();
    s32 func_ov002_0210004c();
    s32 func_ov002_02100084();
    s32 func_ov002_0210009c();
    void func_ov002_021000ac();
    void func_ov002_021000f0();
    void func_ov002_02100110();
    ModeField *func_ov002_02105fcc();
    ModeField *func_ov002_02105fe8();
    ModeField *func_ov002_02106024();
    ModeField *func_ov002_02106034();
    ModeField *func_ov002_021061b4();
    s32 func_ov002_0210623c();
    void func_ov002_02106240();
    void func_ov002_021063cc();
    s32 func_ov002_02106558();
    void func_ov002_0210655c();
    void func_ov002_02106564();
    void func_ov002_02106748(Unk020519ccB *b);
    void func_ov002_021067f8(Unk020519ccB *b);
    s32 func_ov002_02106d04(s32 b);
    void func_ov002_02108e14(s32 b);
    void func_ov002_02108e3c(u32 b);
    s32 func_ov002_020fc3a8();
    void func_ov002_020fc814();

    /* 000 */ ModeField *mUnk_00;
    /* 004 */ s32 mUnk_04;
    /* 008 */ s32 mUnk_08;
    /* 00c */ u8 mUnk_0c;
    /* 00d */ u8 mUnk_0d;
    /* 00e */ u8 mUnk_0e;
    /* 00f */ u8 mUnk_0f;
    /* 010 */ u8 mUnk_10;
    /* 011 */ u8 mUnk_11;
    /* 012 */ u8 mUnk_12;
    /* 013 */ u8 mUnk_13;
    /* 014 */ u8 mUnk_14;
    /* 015 */ u8 mUnk_15;
    /* 016 */ u8 pad_016[0x2];
    /* 018 */ s32 mUnk_18;
    union {
        /* 01c */ Unk02003260C *mUnk_1c;
        /* 01c */ Map *mUnk_1cB;
        /* 01c */ MapSnatch *mUnk_1cC;
        /* 01c */ Unk02040018E *mUnk_1cD;
    };
    union {
        /* 020 */ s32 mUnk_20;
        /* 020 */ u8 *mUnk_20B;
        /* 020 */ ZSortCamera *mUnk_20C;
    };
    /* 024 */ UnkStruct_020b7ac8 mUnk_24[4];
    /* 064 */ s32 mUnk_64;
    /* 068 */ s32 mUnk_68;
    /* 06c */ char mUnk_6c[0x10];
    /* 07c */ u8 mUnk_7c;
    /* 07d */ u8 mUnk_7d;
    /* 07e */ u8 mUnk_7e;
    /* 07f */ u8 mUnk_7f;
    /* 080 */ Unk02096248F *mUnk_80;
    /* 084 */ s16 mUnk_84;
    /* 086 */ s16 mUnk_86;
    union {
        /* 088 */ s32 mUnk_88;
        /* 088 */ Unk02003260G mUnk_88B;
    };
    union {
        struct {
            /* 090 */ s32 mUnk_90;
            /* 094 */ s32 mUnk_94;
            /* 098 */ s32 mUnk_98;
        };
        /* 090 */ Vec3 mUnk_90B;
    };
    union {
        /* 09c */ Unk0210b9d8C *mUnk_9c;
        /* 09c */ s32 mUnk_9cB;
    };
    /* 0a0 */ s8 mUnk_a0;
    /* 0a1 */ u8 mUnk_a1;
    /* 0a2 */ s16 mUnk_a2;
    union {
        /* 0a4 */ s32 mUnk_a4;
        /* 0a4 */ Unk02003260A *mUnk_a4B;
    };
    /* 0a8 */ u8 mUnk_a8;
    /* 0a9 */ u8 mUnk_a9;
    /* 0aa */ u8 mUnk_aa;
    /* 0ab */ u8 mUnk_ab;
    /* 0ac */ s32 mUnk_ac;
    union {
        /* 0b0 */ s32 mUnk_b0;
        /* 0b0 */ Unk02003260G mUnk_b0B;
    };
    union {
        /* 0b8 */ s32 mUnk_b8;
        /* 0b8 */ Unk02003260G mUnk_b8B;
    };
    /* 0c0 */ s32 mUnk_c0;
    /* 0c4 */ Unk020fb90cL mUnk_c4[0x18];
    /* 184 */ u8 mUnk_184;
    /* 185 */ u8 pad_185[0x3];
    /* 188 */ s32 mUnk_188;
    /* 18c */ s32 mUnk_18c;
    /* 190 */ s32 mUnk_190;
    /* 194 */ s32 mUnk_194;
    /* 198 */ s32 mUnk_198;
    /* 19c */ Unk0210b9d8E mUnk_19c[4];
    /* 1cc */ u8 mUnk_1cc;
    /* 1cd */ u8 pad_1cd[0x3];
    /* 1d0 */ s32 mUnk_1d0;
    /* 1d4 */ u8 mUnk_1d4;
    /* 1d5 */ u8 pad_1d5[0x3];
    union {
        /* 1d8 */ Unk02003260C *mUnk_1d8;
        /* 1d8 */ UnkStruct_0204774c *mUnk_1d8B;
        /* 1d8 */ Unk020fdeb4B *mUnk_1d8C;
        /* 1d8 */ Unk02040018E *mUnk_1d8D;
    };
    /* 1dc */ u8 pad_1dc[0xc];
    /* 1e8 */ UnkStruct_020fae10 *mUnk_1e8;
    /* 1ec */ Unk020fb90cJ mUnk_1ec;
    /* 1ee */ s16 mUnk_1ee;
    /* 1f0 */ s16 mUnk_1f0;
    /* 1f2 */ s16 mUnk_1f2;
    /* 1f4 */ Vec3 mUnk_1f4;
    /* 200 */ s32 mUnk_200;
    /* 204 */ s32 mUnk_204;
    /* 208 */ s32 mUnk_208;
    /* 20c */ s32 mUnk_20c;
    /* 210 */ u16 mUnk_210;
    /* 212 */ u8 mUnk_212;
    /* 213 */ u8 mUnk_213;
    /* 214 */ u8 mUnk_214;
    /* 215 */ u8 mUnk_215;
    /* 216 */ u8 mUnk_216;
    /* 217 */ u8 mUnk_217;
    /* 218 */ u8 mUnk_218;
    /* 219 */ u8 mUnk_219;
    /* 21a */ u8 mUnk_21a;
    /* 21b */ u8 mUnk_21b;
    /* 21c */ Unk020fb90cH mUnk_21c[8];
    union {
        /* 2bc */ u8 mUnk_2bc;
        /* 2bc */ s32 mUnk_2bcB;
    };
    /* 2c0 */ u16 mUnk_2c0;
    /* 2c2 */ u16 mUnk_2c2;
    /* 2c4 */ u16 mUnk_2c4;
    /* 2c6 */ u16 mUnk_2c6;
    /* 2c8 */ u16 mUnk_2c8;
    /* 2ca */ u8 pad_2ca[0x2];
    /* 2cc */ Unk020fb90cE mUnk_2cc[8];
    /* 34c */ s16 mUnk_34c;
    /* 34e */ u16 mUnk_34e;
    /* 350 */ s32 mUnk_350[8];
    /* 370 */ Unk020fb90cK mUnk_370[32];
    /* 3f0 */ u8 mUnk_3f0;
    /* 3f1 */ u8 pad_3f1[0x3];
    /* 3f4 */ Unk020a8f84B mUnk_3f4;
    /* 414 */ u8 mUnk_414;
    /* 415 */ u8 mUnk_415;
    /* 416 */ u8 mUnk_416;
    /* 417 */ u8 mUnk_417;
    /* 418 */ s32 mUnk_418;
    /* 41c */ s32 mUnk_41c;
    /* 420 */ u32 mUnk_420;
    /* 424 */ s32 mUnk_424;
    /* 428 */ UnkStruct_020a7828 *mUnk_428;
    /* 42c */ s32 mUnk_42c;
    /* 430 */ s32 mUnk_430;
    /* 434 */ Unk020fb90cF mUnk_434;
    /* 43c */ Unk020fb90cF mUnk_43c;
    /* 444 */ Unk020fb90cF mUnk_444;
    /* 44c */ Unk020fb90cF mUnk_44c;
    /* 454 */ Unk020fb90cF mUnk_454;
    /* 45c */ u8 pad_45c[0xc];
    /* 468 */ MapFgmHandle mUnk_468;
    /* 488 */ u16 mUnk_488;
    /* 48a */ u16 mUnk_48a;
    /* 48c */ Unk020fb90cB mUnk_48c[6];
    /* 4d4 */ s32 mUnk_4d4;
    /* 4d8 */ Yakumono *mUnk_4d8;
    /* 4dc */ u8 mUnk_4dc;
    /* 4dd */ u8 mUnk_4dd;
    /* 4de */ u8 mUnk_4de;
    /* 4df */ u8 mUnk_4df;
    /* 4e0 */ s32 mUnk_4e0;
    /* 4e4 */ s32 mUnk_4e4;
    /* 4e8 */ s32 mUnk_4e8;
    /* 4ec */ s32 mUnk_4ec;
    /* 4f0 */ s32 mUnk_4f0;
    /* 4f4 */ UnkStruct_020fb560 mUnk_4f4[2];
    /* 574 */ Vec3 mUnk_574;
    /* 580 */ s32 mUnk_580;
    /* 584 */ s32 mUnk_584;
    /* 588 */ s32 mUnk_588;
    /* 58c */ Unk020fb90cF mUnk_58c[8];
    /* 5cc */ s16 mUnk_5cc[8];
    /* 5dc */ Unk02003260C *mUnk_5dc;
    /* 5e0 */ u8 mUnk_5e0;
    /* 5e1 */ u8 pad_5e1;
    /* 5e2 */ s16 mUnk_5e2;
    /* 5e4 */ s32 mUnk_5e4;
    union {
        /* 5e8 */ void *mUnk_5e8;
        /* 5e8 */ Unk020f18ac *mUnk_5e8B;
    };
    /* 5ec */ s32 mUnk_5ec;
    /* 5f0 */ u8 mUnk_5f0;
    /* 5f1 */ u8 mUnk_5f1;
    /* 5f2 */ u8 mUnk_5f2;
    /* 5f3 */ u8 pad_5f3;
    /* 5f4 */ s16 mUnk_5f4;
    /* 5f6 */ u8 pad_5f6[0x2];
    union {
        /* 5f8 */ s32 mUnk_5f8;
        /* 5f8 */ Unk02003260G mUnk_5f8B;
    };
    /* 600 */ UnkStruct_020b7ac8 *mUnk_600;
    /* 604 */ s32 mUnk_604;
    /* 608 */ s32 mUnk_608;
    /* 60c */ u8 mUnk_60c;
    /* 60d */ u8 mUnk_60d;
    /* 60e */ u8 mUnk_60e;
    /* 60f */ u8 pad_60f;
    /* 610 */ s32 mUnk_610;
    /* 614 */ s32 mUnk_614;
    /* 618 */ u8 mUnk_618;
    /* 619 */ u8 mUnk_619;
    /* 61a */ u8 mUnk_61a;
    /* 61b */ u8 mUnk_61b;
    /* 61c */ u8 mUnk_61c;
    /* 61d */ u8 pad_61d;
    /* 61e */ u16 mUnk_61e;
    /* 620 */ Unk020af558A *mUnk_620;
    /* 624 */ s32 mUnk_624;
    /* 628 */ u16 mUnk_628;
    /* 62a */ u16 mUnk_62a;
    /* 62c */ s32 mUnk_62c;
    /* 630 */ UnkStruct_020b0264 *mUnk_630;
    /* 634 */ s32 mUnk_634;
    /* 638 */ s32 mUnk_638;
    /* 63c */ s32 mUnk_63c;
    /* 640 */ s16 mUnk_640;
    /* 642 */ u8 mUnk_642;
    /* 643 */ u8 pad_643;
    /* 644 */ s32 mUnk_644;
    /* 648 */ u32 mUnk_648;
    /* 64c */ s32 mUnk_64c;
    /* 650 */ Unk020f18ac *mUnk_650;
    union {
        /* 654 */ Unk02014c24 *mUnk_654;
        /* 654 */ Unk0210b130A *mUnk_654B;
    };
    /* 658 */ u8 pad_658[0x4];
};

void func_ov002_020ff76c(s32 a);
Vec3 func_ov002_020fe478(Vec3 *a);

#include "main/code_02090d04.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"

struct Unk020fd920C {
    /* 00 */ s32 mUnk_00[3];
};

struct Unk020fd920B {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 pad_01[0x3];
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 mUnk_14;
    /* 15 */ u8 mUnk_15;
    /* 16 */ u8 pad_16[0x2];
    /* 18 */ Vec3 mUnk_18;
    /* 24 */ Vec3 mUnk_24;
    /* 30 */ Vec3 mUnk_30;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
};

Vec3 func_ov002_020fd94c(Unk02003260C *a, Vec3 *b, Vec3 *c);
void func_ov002_020fdb80(Yakumono *a, Character *b);
s32 func_ov002_020fdb88(Yakumono *a);
void func_ov002_020fdb90(Yakumono *a, Character *b);
void func_ov002_020fdc80(void *a, Unk02003260A *b, Unk02003260A *c);
void func_ov002_020fdcb4(void *a, Unk02003260A *b, Unk02003260A *c);

class Unk020fdeb4B {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual void vfunc_5();
    virtual void vfunc_6();
    virtual s32 vfunc_7();
    virtual void vfunc_8();
    virtual void vfunc_9();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual s32 vfunc_21(s32 a);
    virtual void vfunc_22();
    virtual s32 vfunc_23();
    virtual s32 vfunc_24();
    virtual s32 vfunc_25();
    virtual void vfunc_26(s32 a);
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual s32 vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual s32 vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual s32 vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual s32 vfunc_80(Vec3 **a);
};

void func_ov002_020ff76c(s32 a);

#include "main/code_0201a654.h"
#include "main/code_0201dba4.h"
#include "main/code_0206fd84.h"
#include "main/code_02019218.h"
#include "main/code_02019288.h"
#include "main/code_02016f20.h"
#include "main/code_020b20b0.h"

struct Unk02092d04E;
struct Unk020fb90c;

struct Unk020ff9c8K {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ u8 *mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
};

struct Unk020ffd24A {
    /* 00 */ s32 mUnk_00[3];
};

struct Unk02014c24;
class Unk02040018E;
struct Unk020fb90c;
class Unk0210b9d8C;
class UnkStruct_02007bc4;
class ModeField;

s32 func_ov002_021001a4(Unk020fb90c *a);
s32 func_ov002_02108898(s32 a);
void func_ov002_021088dc(s32 a);
void func_ov002_02108b20(s32 a, Vec3 *b);
void func_ov002_02108b70(s32 a, Vec3 *b);
void func_ov002_02108bc0(s32 a);

struct Unk02003260A;
class MapMgr;
struct Unk02017a30;
struct Unk020194b0;
struct Unk0201a5c8;
struct Unk020519ccB;
class Unk020519ccF;
class Unk020519ccG;
class Unk020519ccH;
class Unk020519ccK;
struct Unk02063384;
struct Unk020f18ac;
struct Unk020f18b4;
struct MenuMgr;
struct Unk020f4fb4;
struct Unk020f4fbc;
struct Unk020fb90c;
class UnkStruct_020346f0;
class Map;
struct UnkStruct_020f1878;
class UnkStruct_020f18c8;

class ModeField;

struct Unk02105fa8C {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

struct Unk02105fa8D {
    /* 00 */ u8 pad_00[0x20];
    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u16 mUnk_22;
    /* 24 */ u8 pad_24[0x6];
    /* 2a */ u16 mUnk_2a;
    /* 2c */ u8 pad_2c[0x38];
};

struct Unk02105fa8B {
    s32 func_ov002_0210612c(s32 b);
    /* 00 */ Unk02105fa8C *mUnk_00;
};

Unk020f4fb4 *func_ov002_02105fa8();
UnkStruct_020f18c8 *func_ov002_02105fb4();
void func_ov002_02105ff8(Unk02003260A *a, s32 b);
void func_ov002_02106038(Unk02003260A *a, u8 b);
MenuMgr *func_ov002_02106044();
MapMgr *func_ov002_02106050();
Unk020f18b4 *func_ov002_02106114();
Unk02003260A *func_ov002_02106120();
Unk0201a5c8 *func_ov002_0210614c();
Unk020f4fbc *func_ov002_02106158();
void func_ov002_021061d0(Unk02003260A *a, u8 b);
Unk02017a30 *func_ov002_021061dc(Unk02017a30 *a, s32 b);
Unk02017a30 *func_ov002_021061e8(Unk020f18ac *a);
u16 func_ov002_021061f4(Unk020f18ac *a, s32 b);
UnkStruct_020f1878 *func_ov002_02106204();
Unk020194b0 *func_ov002_02106210(Unk020f18ac *a, s32 b);
Unk020f18ac *func_ov002_02106230();
void func_ov002_021065e0(Unk020fb90c *a, Unk020519ccB *b);

struct Unk02108254A {
    /* 00 */ u8 pad_00[0xa];
    /* 0a */ u8 mUnk_0a;
    /* 0b */ u8 mUnk_0b;
    /* 0c */ u8 pad_0c[0x2];
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 mUnk_0f;
};

class UnkStruct_02007bc4;

struct Unk02108820C;

s32 func_ov002_0210a5e8(s32 a, Unk02108820C *b, Unk02003260A *c);
s32 func_ov002_0210a7d4(UnkStruct_02007bc4 *a);

#include "main/code_02003260.h"
#include "main/code_02014158.h"
#include "main/code_02095958.h"
#include "main/code_02045bc0.h"
#include "main/code_02046ed8.h"
#include "main/code_02063c04.h"
#include "main/code_02096af4.h"
#include "main/code_020147d4.h"
#include "main/code_02098a3c.h"
#include "main/code_02097f4c.h"
#include "main/code_020697bc.h"
#include "main/code_02064648.h"

struct Unk0201c78c;
struct Unk02092d04E;
struct Unk020fb90c;
struct Unk020fb90cC;
class UnkStruct_020346f0;
class ModeField;
class Unk02108820B;
struct Unk02108820C;

class Unk0210b404B {
public:
    virtual void func_v0();
    virtual void func_v1();
    virtual void func_v2();
    virtual void func_v3();
    virtual s32 func_v4();
};

struct Unk0210b870B {
    Unk0210b870B() {}
    ~Unk0210b870B() {}
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
};

void func_ov002_0210b2c0();
s32 func_ov002_0210b364(void *a, s32 b, s32 c, Unk02003260A *d);
void func_ov002_0210b870(ModeField *a, s32 b, s32 c);
void func_ov002_0210c0a4();

class ModeFieldInit : public Mode {
public:
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    ModeFieldInit();
    virtual ~ModeFieldInit() {}
};

struct Unk0210b9d8F : public Unk020f46b4 {
    Unk0210b9d8F() {
        func_02069824(this);
    }
    ~Unk0210b9d8F() {
        func_02069804(this);
    }

    /* 08 */ u8 pad_08[0x24];
};

struct Unk02097f4cB : public Unk02097f4c {
    Unk02097f4cB() {
        func_0209892c(this);
    }
};

struct Unk020f4754B : public Unk020f4754 {
    Unk020f4754B() {
        func_02098fac(this);
    }
    ~Unk020f4754B() {
        func_02098f18(this);
    }
};

struct Unk0210b9d8I : public Unk02003260G {
    Unk0210b9d8I() {
        mUnk_00 = 0;
    }
};

struct Unk0210b9d8G : public Unk020f1898 {
    Unk0210b9d8G() {
        func_020147d4(this);
    }
    ~Unk0210b9d8G() {
        func_020147b4((Unk020147b4A *) this);
    }
};

struct Unk0210b9d8H : public Unk02095958A {
    Unk0210b9d8H() {
        func_02095ad8((u8 *) this);
    }
    ~Unk0210b9d8H() {
        func_02095ab8((u8 *) this);
    }
};

class UnkStruct_020fa8f8 : public TPTarget {
public:
    UnkStruct_020fa8f8();
    virtual ~UnkStruct_020fa8f8();
    virtual s32 func_v4(s32 a, s32 b);
    virtual s32 func_v70(s32 a, s32 b);
};

class ModeField : public ModeFieldInit, public TPTargetMgr {
public:
    ModeField();
    void func_ov002_020fa3a0();
    void func_ov002_020fa3b8();
    void func_ov002_020fa3d0();
    s32 func_ov002_020fa3e8(s32 a);
    s32 func_ov002_020fa3fc(s32 a);
    s32 func_ov002_020fa40c(s32 a, s32 b);
    s32 func_ov002_020fa424(s32 a);
    s32 func_ov002_020fa434(s32 a);
    s32 func_ov002_020fa444(s32 a);
    void func_ov002_020fa454();
    s32 *func_ov002_020fa460(s32 a);
    u8 func_ov002_020fa478(s32 a);
    s32 func_ov002_020fa488();
    u8 *func_ov002_020fa498(s32 a);
    u8 func_ov002_020fa4b0(s32 a);
    u8 *func_ov002_020fa4c8(s32 a);
    void func_ov002_020fa4e0(s32 a, s32 b);
    s32 func_ov002_020fa4f8(s32 a);
    void func_ov002_020fa50c(s32 a, s32 b);
    void func_ov002_020fa524(s32 a, s32 b);
    void func_ov002_020fa544(s32 a, u8 b);
    void func_ov002_020fa564(s32 a, s32 b, u8 c);
    s32 func_ov002_020fa584(s32 a);
    void func_ov002_020fa59c(s32 a, s32 b, s32 c, u8 d);
    s32 func_ov002_020fa5d8(s32 a);
    void func_ov002_020fa5f0(s32 a, s32 b, s32 c);
    s32 func_ov002_020fa610(s32 a);
    void func_ov002_020fa628(s32 a, s32 b);
    void func_ov002_020fa640(s32 a, s32 b);
    s32 func_ov002_020fa658();
    s32 func_ov002_020fa664();
    void func_ov002_020fa670(s32 a);
    void func_ov002_020fa68c(s32 a);
    void func_ov002_020fa6a8(s32 a);
    void func_ov002_020fa6b4(u8 a);
    void func_ov002_020fa6c0(u8 a);
    void func_ov002_020fa6cc(Unk02003260A *a);
    void func_ov002_020fa6dc(u8 a);
    u8 func_ov002_020fa6e8();
    void func_ov002_020fa6f4(s32 a, s32 b, u8 c);
    BOOL func_ov002_020fa720(s32 a);
    void func_ov002_020fa748(s32 a);
    void func_ov002_020fa764(s32 a, u8 b);
    void func_ov002_020fa778();
    void func_ov002_020fa77c(s32 a);
    void func_ov002_020fa798(s32 a, Vec3 *b);
    void func_ov002_020fa7d0(s32 a, Vec3 *b);
    void func_ov002_020fa808(s32 a, u8 b);
    void func_ov002_020fa81c(s32 a);
    void func_ov002_020fa834(s32 a);
    void func_ov002_020fa84c(s32 a, u8 b);
    void func_ov002_020fa860(s32 a);
    virtual ~ModeField();
    s32 func_ov002_02107ed0(s32 a, s32 b);
    s32 func_ov002_02107da0(s32 a, UnkStruct_020346f0 *b, s32 c);
    s32 func_ov002_02107d38(s32 a, UnkStruct_020346f0 *b);
    s32 func_ov002_02107ce4(s32 a);
    void func_ov002_02107ca4(s32 a);
    void func_ov002_02107c58(s32 a);
    void func_ov002_02107c30(s32 a, s32 b);
    void func_ov002_02107c00(s32 a, s32 b);
    void func_ov002_02107bc8(s32 a, s32 b);
    void func_ov002_02107bb0(s32 a);
    UnkStruct_0201f3d0 func_ov002_02107914(Vec3 *a, UnkStruct_020346f0 *b);
    s32 func_ov002_02108134(s32 a);
    s32 func_ov002_021078f0(s32 a, u32 b, s32 c);
    s32 func_ov002_021078cc(s32 a, s32 b);
    s32 func_ov002_021078a8(s32 a, s32 b, s32 c);
    s32 func_ov002_02107880(s32 a, s32 b, const char *c, s32 d);
    s32 func_ov002_02107854(s32 a, s32 b, UnkStruct_020346f0 *c, u8 d, u8 e);
    s32 func_ov002_02107824(s32 a, s32 b, u8 c, u8 d);
    s32 func_ov002_021077fc(s32 a, s32 b, const char *c, s32 d);
    s32 func_ov002_021077d8(s32 a, s32 b, u8 c);
    s32 func_ov002_021077b4(s32 a, s32 b);
    s32 func_ov002_02107794(s32 a);
    s32 func_ov002_02107774(s32 a);
    s32 func_ov002_02107754(s32 a);
    s32 func_ov002_02107734(s32 a);
    s32 func_ov002_02107714(s32 a);
    s32 func_ov002_021076f4(s32 a);
    void func_ov002_021076d4(s32 a, s32 b);
    s32 func_ov002_021076b4(s32 a);
    s32 func_ov002_02107694(s32 a);
    void func_ov002_02107674(s32 a, s32 b);
    s32 func_ov002_02107650(s32 a, s32 b, Unk02003260A *c);
    s32 func_ov002_0210762c(s32 a, UnkStruct_020346f0 *b, UnkStruct_020346f0 *c);
    s32 func_ov002_02107600(s32 a, s32 b, UnkStruct_020346f0 *c, UnkStruct_020346f0 *d, UnkStruct_020346f0 *e);
    s32 func_ov002_021075dc(s32 a, s32 b);
    s32 func_ov002_021075b8(s32 a, s32 b);
    void func_ov002_02107598(s32 a, u8 b);
    s32 func_ov002_02107578(s32 a);
    s32 func_ov002_02107558(s32 a);
    s32 func_ov002_02107384(s32 a, UnkStruct_020346f0 *b);
    s32 func_ov002_02107350(s32 a);
    s32 func_ov002_021072d8(s32 a);
    s32 func_ov002_021072a4(s32 a);
    s32 func_ov002_02107244(s32 a);
    s32 func_ov002_021071f8(s32 a, s32 b);
    s32 func_ov002_021071ac(s32 a, s32 b);
    s32 func_ov002_0210713c(s32 a, s32 b);
    s32 func_ov002_02107118(s32 a, u32 b);
    s32 func_ov002_02106f78(s32 a);
    s32 func_ov002_02106f38(s32 a);
    s32 func_ov002_02106eec(s32 a, s32 b);
    void func_ov002_02106edc(s32 a, s32 b);
    s32 func_ov002_02106ebc();
    void func_ov002_02106e80(u8 a);
    void func_ov002_02106e60(u8 a);
    virtual s32 func_v0(s32 a, s32 b);
    virtual s32 func_v1(s32 a, s32 b);
    virtual void func_v2(s32 a, s32 b);
    virtual void func_v3();
    virtual void func_v4(s32 a, s32 b);
    virtual void func_v5(s32 a, s32 b);
    virtual s32 func_v6();
    virtual void func_v7();
    virtual void func_v8();
    virtual void func_v9();
    virtual void func_v10();
    virtual s32 func_v11(s32 a, s32 b, s32 c);
    virtual s32 func_v12(s32 a, s32 b);
    virtual s32 func_v13(s32 a, s32 b, s32 c);
    virtual s32 func_v14(s32 a, s32 b, s32 c);
    virtual s32 func_v15(s32 a, s32 b, s32 c);
    virtual s32 func_v16(s32 a, s32 b, s32 c, s32 d);
    virtual s32 func_v17(s32 a, s32 b, s32 c);
    virtual s32 func_v18(s32 a, s32 b, s32 c);
    virtual s32 func_v19(s32 a, s32 b);
    virtual s32 func_v20(s32 a);
    virtual s32 func_v21(s32 a);
    virtual s32 func_v22(s32 a, s32 b);
    virtual s32 func_v23(s32 a);
    virtual s32 func_v24(s32 a);
    virtual s32 func_v25(s32 a);
    virtual void func_v26(s32 a, s32 b);
    virtual s32 func_v27(s32 a);
    virtual s32 func_v28(s32 a);
    virtual void func_v29(s32 a, s32 b);
    virtual s32 func_v30(s32 a, s32 b, s32 c);
    virtual s32 func_v31(s32 a, s32 b, s32 c);
    virtual s32 func_v32(s32 a, s32 b, s32 c);
    virtual s32 func_v33(s32 a, s32 b);
    virtual s32 func_v34(s32 a, s32 b);
    virtual s32 func_v35(s32 a);
    virtual void func_v36(s32 a, s32 b);
    virtual s32 func_v37(s32 a);
    virtual s32 func_v38(s32 a, Unk02003260A *b);
    virtual s32 func_v39(s32 a);
    virtual s32 func_v40(s32 a);
    virtual s32 func_v41(s32 a);
    virtual s32 func_v42(s32 a);
    virtual s32 func_v43(s32 a, s32 b);
    virtual s32 func_v44(s32 a, s32 b);
    virtual s32 func_v45(s32 a, s32 b);
    virtual s32 func_v46(s32 a);
    virtual s32 func_v47(s32 a);
    virtual s32 func_v48(s32 a);
    virtual s32 func_v49(s32 a);
    virtual UnkStruct_0201f3d0 func_v50(s32 a, s32 b);
    virtual s32 func_v51(s32 a, s32 b, s32 c);
    virtual s32 func_v52(s32 a, s32 b, s32 c);
    virtual s32 func_v53(s32 a);
    virtual s32 func_v54(s32 a);
    virtual s32 func_v55(s32 a);
    virtual s32 func_v56(s32 a);
    virtual s32 func_v57(s32 a);
    virtual void func_v58(s32 a, s32 b);
    virtual s32 func_v59(s32 a);
    virtual void func_v60(s32 a, s32 b);
    virtual void func_v61(s32 a, s32 b);
    virtual void func_v62(s32 a, s32 b);
    virtual s32 func_v63(s32 a);
    virtual s32 func_v64(s32 a);
    virtual s32 func_v65(s32 a);
    virtual s32 func_v66(s32 a, s32 b);
    virtual void func_v67(s32 a);
    virtual void func_v68(s32 a, s32 b, s32 c);
    virtual s32 func_v69(s32 a);
    virtual void func_v70(s32 a, s32 b, s32 c, u8 d);
    virtual s32 func_v71(s32 a);
    virtual void func_v72(s32 a, s32 b, s32 c);
    virtual s32 func_v73(s32 a);
    virtual void func_v74(s32 a, s32 b);
    virtual void func_v75(s32 a, s32 b);
    virtual s32 func_v76(s32 a, s32 b);
    virtual s32 func_v77(s32 a, s32 b, s32 c);
    virtual s32 func_v78(s32 a, s32 b);
    virtual s32 func_v79(s32 a);
    virtual void func_v80(s32 a);
    virtual void func_v81(s32 a);
    virtual void func_v82(s32 a, s32 b);
    virtual void func_v83(s32 a, s32 b);
    virtual void func_v84(s32 a, s32 b);
    virtual void func_v85(s32 a);
    virtual s32 func_v86();
    virtual s32 func_v87();
    virtual s32 func_v88(s32 a, s32 b);
    virtual s32 func_v89(s32 a);
    virtual s32 func_v90(s32 a);
    virtual s32 func_v91(s32 a, s32 b);
    virtual void func_v92(s32 a, s32 b);
    virtual s32 func_v93();
    virtual s32 func_v94(s32 a);
    virtual void func_v95(s32 a, s32 b);
    virtual s32 func_v96(s32 a, s32 b);
    virtual s32 func_v97();
    virtual void func_v98(s32 a);
    virtual void func_v99(s32 a);
    virtual void func_v100(s32 a);
    virtual void func_v101(s32 a);
    virtual void func_v102(s32 a);
    virtual void func_v103(s32 a);
    virtual void func_v104(s32 a);
    virtual void func_v105(s32 a);
    virtual void func_v106(s32 a);
    virtual s32 func_v107();
    virtual void func_v108(s32 a, s32 b, s32 c);
    virtual s32 func_v109(s32 a);
    virtual void func_v110(s32 a);
    virtual void func_v111(s32 a, s32 b);
    virtual void func_v112(s32 a, s32 b, s32 c);
    virtual s32 func_v113(s32 a, s32 b, s32 c, s32 d);
    virtual s32 func_v114(s32 a);
    virtual void func_v115(s32 a);
    virtual UnkStruct_0201e8d0B *func_v118();
    virtual void func_v119();
    virtual void vfunc_2(s32 a);
    virtual void vfunc_3(s32 a, u8 b);
    virtual void vfunc_4(s32 a);
    virtual void vfunc_5(s32 a);
    virtual void vfunc_6(s32 a, s32 b);
    virtual void vfunc_7(s32 a, Vec3 *b);
    virtual void vfunc_8(s32 a, Vec3 *b);
    virtual void vfunc_9(s32 a);
    virtual void vfunc_10(s32 a);
    virtual void vfunc_11(s32 a, s32 b);
    virtual s32 vfunc_12(s32 a, Unk020346f0D *b, Unk02003260A *c);
    virtual s32 vfunc_13(s32 a, Unk02003260A *b);
    virtual s32 vfunc_14(s32 a, Unk02003260A *b);
    s32 func_ov002_02106ca8();
    s32 func_ov002_02106cd8(s32 b, s32 c);
    void func_ov002_02106d2c();
    void func_ov002_02106e8c(u8 b);
    void func_ov002_02106e98(u8 b);
    void func_ov002_02106ea4(u8 b);
    void func_ov002_02106eb0();
    s32 func_ov002_02106fb8(u8 b);
    s32 func_ov002_02106fc8(u8 b);
    void func_ov002_02107020(u8 b);
    void func_ov002_02107048(u8 b, s32 c);
    s32 func_ov002_0210727c(s32 b, Unk02003260C *c);
    s32 func_ov002_0210731c(s32 b);
    s32 func_ov002_02107f2c(s32 b);
    s32 func_ov002_02107fe4(s32 b);
    s32 func_ov002_02108048(s32 b);
    s32 func_ov002_021080ac(s32 b, s32 c);
    void func_ov002_02108238();
    s32 func_ov002_02108254(s32 b, s32 c, Unk02040018E *d, s32 e, s32 f);
    s32 func_ov002_0210a5c8(s32 b, s32 c);
    s32 func_ov002_0210a5d8(s32 b, u8 c);
    void func_ov002_0210a858();
    s32 func_ov002_0210b2fc(s32 b);
    void func_ov002_0210b31c(s32 b);
    void func_ov002_0210b338(s32 b, s32 c, Unk02003260A *d, u8 e);
    s32 func_ov002_0210b37c(Unk020fb90cC *b);
    s32 func_ov002_0210b3a0(Unk02092d04E *b);
    s32 func_ov002_0210b3c8(s32 b, Vec3 *c, Unk0210b404B *d);
    s32 func_ov002_0210b404(s32 b, Vec3 *c, Unk0210b404B *d);
    void func_ov002_0210b4c0();
    void func_ov002_0210b4f8();
    void func_ov002_0210b530();
    void func_ov002_0210b55c(Unk02014c24 *b);
    void func_ov002_0210b598();
    void func_ov002_0210b5e0();
    void func_ov002_0210b6a0(s32 b, s32 c);
    void func_ov002_0210b6f4(s32 b, s32 c);
    void func_ov002_0210b710();
    void func_ov002_0210b7a8(s32 b);
    void func_ov002_0210b854(s32 b, s32 c);
    void func_ov002_0210b8cc(Unk02014c24 *b);
    s32 func_ov002_0210c0d4();
    void func_ov002_0210c0f4();
    s32 func_ov002_0210c2a8(s32 b, s32 c, s32 d, s32 e);
    s32 func_ov002_02108fe0(s32 b, Unk02108820B *c);
    s32 func_ov002_021090c4(s32 b, Unk02108820B *c);
    s32 func_ov002_02109194(s32 b, Unk02108820C *c, Unk02108820B *d);
    s32 func_ov002_021092a0(s32 b, Unk02108820B *c);
    s32 func_ov002_02109314(s32 b, Unk02108820B *c);
    s32 func_ov002_02109318(s32 b, Unk02108820B *c);
    s32 func_ov002_0210931c(s32 b, Unk02108820B *c);
    s32 func_ov002_021093d4(s32 b, Unk02108820B *c);
    s32 func_ov002_02109408(s32 b, Unk02108820B *c);
    s32 func_ov002_0210940c(s32 b, Unk02108820B *c);
    s32 func_ov002_021094b8(s32 b, Unk02108820B *c);
    s32 func_ov002_021094d4(s32 b, Unk02108820B *c);
    s32 func_ov002_0210955c(s32 b, Unk02108820B *c);
    s32 func_ov002_02109684(s32 b, Unk02108820B *c);
    s32 func_ov002_021098f0(s32 b, Unk02108820B *c);
    s32 func_ov002_02109f14(s32 b, Unk02108820C *c, Unk02108820B *d);

    /* 00c8 */ UnkStruct_02064648 mUnk_00c8;
    /* 00d0 */ Unk0201c78c *mUnk_00d0;
    /* 00d4 */ Unk0210b9d8G mUnk_00d4;
    /* 00e4 */ Unk0210b9d8H mUnk_00e4;
    /* 00f4 */ u8 pad_00f4[0x7f0];
    /* 08e4 */ Unk0210b9d8F mUnk_08e4;
    /* 0910 */ MapMgr mUnk_0910;
    /* 7ce0 */ UnkStruct_02096d18 mUnk_7ce0;
    /* b2c4 */ Unk02097f4cB mUnk_b2c4;
    /* b2f0 */ UnkStruct_02097f74 mUnk_b2f0;
    /* b320 */ Unk020f4754B mUnk_b320;
    /* b38c */ UnkStruct_02063c04 mUnk_b38c;
    /* b974 */ s32 mUnk_b974;
    /* b978 */ s32 mUnk_b978;
    /* b97c */ s32 mUnk_b97c;
    /* b980 */ s32 mUnk_b980;
    /* b984 */ s32 mUnk_b984;
    /* b988 */ s32 mUnk_b988;
    /* b98c */ u8 mUnk_b98c;
    /* b98d */ u8 mUnk_b98d;
    /* b98e */ u8 mUnk_b98e;
    /* b98f */ u8 mUnk_b98f;
    /* b990 */ Unk0210b9d8I mUnk_b990;
    /* b998 */ u8 mUnk_b998;
    /* b999 */ u8 mUnk_b999;
    /* b99a */ u8 mUnk_b99a;
    /* b99b */ u8 mUnk_b99b;
    /* b99c */ u8 mUnk_b99c;
    /* b99d */ u8 mUnk_b99d;
    /* b99e */ u8 mUnk_b99e;
    /* b99f */ u8 mUnk_b99f;
    /* b9a0 */ u8 mUnk_b9a0;
    /* b9a1 */ u8 pad_b9a1[0x1];
    /* b9a2 */ u16 mUnk_b9a2;
    /* b9a4 */ u16 mUnk_b9a4;
    /* b9a6 */ u8 mUnk_b9a6;
    /* b9a7 */ u8 mUnk_b9a7;
    /* b9a8 */ Unk020b5214B **mUnk_b9a8;
    /* b9ac */ void *mUnk_b9ac;
    /* b9b0 */ Unk02014c24 *mUnk_b9b0;
    /* b9b4 */ s32 mUnk_b9b4;
    /* b9b8 */ UnkStruct_02047104 mUnk_b9b8[1];
    /* bf90 */ s32 mUnk_bf90;
    /* bf94 */ u16 mUnk_bf94;
    /* bf96 */ u8 pad_bf96[0x2];
    /* bf98 */ s32 mUnk_bf98;
    /* bf9c */ union {
        s32 mUnk_bf9c;
        u16 mUnk_bf9cB[2];
    };
    /* bfa0 */ union {
        s32 mUnk_bfa0;
        u8 mUnk_bfa0B;
    };
    /* bfa4 */ Unk020fb90c *mUnk_bfa4[1];
    /* bfa8 */ MenuMgr *mUnk_bfa8;
    /* bfac */ UnkStruct_020fa8f8 mUnk_bfac;
};
