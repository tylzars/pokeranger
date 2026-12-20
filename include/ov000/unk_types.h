#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_02096248.h"
#include "main/code_0202c330.h"
#include "main/code_0208eebc.h"
#include "main/code_0209a3a8.h"
#include "main/code_020b2760.h"
#include "main/code_020b7ac8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_02064648.h"
#include "main/code_02097f74.h"
#include "main/code_02097160.h"
#include "main/code_02098ad4.h"
#include "main/code_020295fc.h"

struct Unk020fa3a0B {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 mUnk_02;
    /* 03 */ s8 mUnk_03;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

class UnkStruct_020fb98c : public UnkStruct_0209a610 {
public:
    UnkStruct_020fb98c(Unk0209a3a8 *a, u8 b, u8 c) : UnkStruct_0209a610(a) {
        mUnk_108 = b;
        mUnk_109 = c;
    }
    virtual ~UnkStruct_020fb98c();

    /* 108 */ u8 mUnk_108;
    /* 109 */ u8 mUnk_109;
};
class UnkStruct_021017fc;
struct Unk02101820B {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ u32 mUnk_10;
};

struct Unk020fdb7cB {
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ Unk02101820B mUnk_08;
    /* 1c */ Unk02101820B mUnk_1c;
};

class UnkStruct_02101820 {
public:
    UnkStruct_02101820();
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
    void func_ov000_020fde14(s32 a, s32 b, s32 c, s16 d, s32 e, u8 f);
    void func_ov000_020fdf3c(s32 a, s32 b, s32 c, s32 d);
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

class UnkStruct_020fb9a8 : public UnkStruct_02071058 {
public:
    UnkStruct_020fb9a8(const Unk020737c8D &a, s32 b);
    virtual ~UnkStruct_020fb9a8();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual void func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();

    void func_ov000_020fa3b4(s32 b);
    void func_ov000_020fa3cc(s32 b);
    void func_ov000_020fa3e4(s32 b);
    void func_ov000_020fa414(s32 b);
    void func_ov000_020fa448();
    void func_ov000_020fa5ac();
    void func_ov000_020faa54();
    void func_ov000_020fab38(s32 a);
    void func_ov000_020fac28(s32 a, s32 b);

    /* 0042 */ u8 pad_0042[0x2];
    /* 0044 */ u32 mUnk_0044;
    /* 0048 */ u8 pad_0048[0x77c];
    /* 07c4 */ Unk02096248 mUnk_07c4;
    /* 07e8 */ u8 mUnk_07e8[0x800];
    /* 0fe8 */ u8 mUnk_0fe8[0x800];
    /* 17e8 */ void *mUnk_17e8;
    /* 17ec */ void *mUnk_17ec;
    /* 17f0 */ Unk0202c330 mUnk_17f0;
    /* 1818 */ Unk0202c330 mUnk_1818;
    /* 1840 */ void *mUnk_1840;
    /* 1844 */ Unk020b5214B **mUnk_1844;
    /* 1848 */ Unk020b5214B **mUnk_1848;
    /* 184c */ UnkStruct_020fb98c *mUnk_184c[4];
    /* 185c */ UnkStruct_0209a610 *mUnk_185c;
    /* 1860 */ UnkStruct_0208eebc mUnk_1860;
    /* 18d0 */ u8 pad_18d0[0x2610];
    /* 3ee0 */ u32 mUnk_3ee0;
    /* 3ee4 */ u32 mUnk_3ee4;
    /* 3ee8 */ u8 pad_3ee8[0x30c8];
    /* 6fb0 */ s32 mUnk_6fb0;
    /* 6fb4 */ void *mUnk_6fb4;
    /* 6fb8 */ void *mUnk_6fb8;
    /* 6fbc */ void *mUnk_6fbc;
    /* 6fc0 */ void *mUnk_6fc0;
    /* 6fc4 */ void *mUnk_6fc4;
    /* 6fc8 */ void *mUnk_6fc8;
    /* 6fcc */ Unk020295fc *mUnk_6fcc[10];
    /* 6ff4 */ Unk020295fc *mUnk_6ff4;
    /* 6ff8 */ Unk020295fc *mUnk_6ff8;
    /* 6ffc */ Unk020295fc *mUnk_6ffc;
    /* 7000 */ Unk020295fc *mUnk_7000;
    /* 7004 */ u16 mUnk_7004;
    /* 7006 */ u16 mUnk_7006;
    /* 7008 */ u8 mUnk_7008;
    /* 7009 */ u8 mUnk_7009;
    /* 700a */ u8 mUnk_700a;
    /* 700b */ u8 mUnk_700b;
    /* 700c */ u8 mUnk_700c;
    /* 700d */ u8 mUnk_700d;
    /* 700e */ u8 pad_700e[0x2];
    /* 7010 */ u64 mUnk_7010;
    /* 7018 */ u16 mUnk_7018[28];
    /* 7050 */ u8 mUnk_7050;
};

class UnkStruct_020fc7f8 : public UnkStruct_0201f360 {
public:
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    UnkStruct_020fc7f8();
    virtual ~UnkStruct_020fc7f8();
};

class UnkStruct_020fdb7c {
public:
    UnkStruct_020fdb7c *func_ov000_020fdb7c();
    UnkStruct_020fdb7c *func_ov000_020fdb38();
    void func_ov000_020fca74(s32 a);
    s32 func_ov000_020fca78();
    void func_ov000_020fca7c(s32 a);
    void func_ov000_020fca84();
    void func_ov000_020fca8c();

    /* 00 */ Unk020fdb7cB *mUnk_00;
    /* 04 */ UnkStruct_021017fc *mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 mUnk_0f;
    /* 10 */ u8 pad_10[0x4];
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 pad_1d[0x3];
    /* 20 */ UnkStruct_020b7ac8 mUnk_20;
};

class UnkStruct_020fc400B : public UnkStruct_020b2760 {
public:
    virtual void vfunc_18();
    virtual void vfunc_1c();
    virtual void vfunc_20();

    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u8 mUnk_22;
    /* 23 */ u8 mUnk_23;
    /* 24 */ Unk020b2624 mUnk_24;
    /* 2c */ void *mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ void *mUnk_34;
};

class UnkStruct_020fc400C {
public:
    virtual ~UnkStruct_020fc400C();
};

class UnkStruct_020fc400 : public UnkStruct_020fc7f8 {
public:
    UnkStruct_020fc400();
    virtual ~UnkStruct_020fc400();
    virtual UnkStruct_0201e8d0B *func_v118();
    virtual void func_v119();
    void func_ov000_020fc20c();
    void func_ov000_020fc26c(s32 a, s32 b);
    void func_ov000_020fc298(s32 a, s32 b);
    void func_ov000_020fc334();
    s32 func_ov000_020fc344();

    /* 034 */ UnkStruct_02064648 mUnk_34;
    /* 03c */ UnkStruct_0202b57c mUnk_3c;
    /* 08c */ Unk020f4fd0 mUnk_8c;
    /* 090 */ UnkStruct_02097f74 mUnk_90;
    /* 0c0 */ Unk020f4754 mUnk_c0;
    /* 12c */ u8 mUnk_12c[0x30];
    /* 15c */ void *mUnk_15c;
    /* 160 */ u8 pad_160[0xc];
    /* 16c */ void *mUnk_16c;
    /* 170 */ u8 pad_170[0x20];
    /* 190 */ void *mUnk_190;
    /* 194 */ Unk020f4724B *mUnk_194;
    /* 198 */ s32 mUnk_198;
    /* 19c */ s32 mUnk_19c;
};

extern UnkStruct_020fc400 *data_ov000_02101ec0;
extern s32 data_ov000_02101788;
extern s32 data_ov000_0210178c;
extern u8 data_ov000_02101820[];
extern u8 data_ov000_021017fc[];
extern s32 data_ov000_021017a4;
extern u8 data_ov000_02101e34[];
extern u8 data_ov000_02101e14[];
extern u8 data_ov000_02101df0[];
extern u8 data_ov000_02101dcc[];
extern u8 data_ov000_02101dac[];
extern u8 data_ov000_02101d8c[];
extern u8 data_ov000_02101d6c[];
extern u8 data_ov000_02101d4c[];
extern u8 data_ov000_02101008[];
extern u8 data_ov000_02100fc4[];
extern u8 data_ov000_02101d34[];
extern u8 data_ov000_02101d1c[];
extern u8 data_ov000_02101e94[];
extern u8 data_ov000_02101e7c[];
extern u8 data_ov000_02101e68[];
extern u8 data_ov000_02101e54[];
extern u8 data_ov000_02101d04[];
extern u8 data_ov000_02101cec[];
extern u8 data_ov000_02101cd8[];
extern u8 data_ov000_02101cc4[];
extern u8 data_ov000_02101cb0[];
extern u8 data_ov000_02101c9c[];
extern u8 data_ov000_02101c88[];
extern u8 data_ov000_02101c74[];
extern u8 data_ov000_02101c60[];
extern u8 data_ov000_02101c4c[];
extern u8 data_ov000_02101c38[];
extern u8 data_ov000_02101c24[];
extern u8 data_ov000_02101c0c[];
extern u8 data_ov000_02101bf4[];
extern Unk020fdb7cB *data_ov000_02101ec4;
