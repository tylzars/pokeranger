#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_02096248.h"
#include "main/code_0202c330.h"
#include "main/code_0208eebc.h"
#include "main/code_0209a3a8.h"

struct Unk020fa3a0B {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 mUnk_02;
    /* 03 */ s8 mUnk_03;
    /* 04 */ u8 pad_04[0x8];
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
    /* 18d0 */ u8 pad_18d0[0x56e0];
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
    UnkStruct_020fc7f8();
    virtual ~UnkStruct_020fc7f8();
};

class UnkStruct_020fc400 : public UnkStruct_020fc7f8 {
public:
    UnkStruct_020fc400();
    virtual ~UnkStruct_020fc400();
    virtual UnkStruct_0201e8d0B * func_v118();
    virtual s32 func_v119(s32 a, s32 b, s32 c);
    void func_ov000_020fc20c();
    void func_ov000_020fc26c(s32 a, s32 b);
    void func_ov000_020fc298(s32 a, s32 b);
    void func_ov000_020fc334();
    s32 func_ov000_020fc344();

    /* 034 */ u8 pad_034[0x58];
    /* 08c */ void *mUnk_08c;
    /* 090 */ u8 pad_090[0x9c];
    /* 12c */ void *mUnk_12c;
    /* 130 */ void *mUnk_130;
    /* 134 */ void *mUnk_134;
    /* 138 */ u16 mUnk_138;
    /* 13a */ u8 mUnk_13a;
    /* 13b */ u8 mUnk_13b;
    /* 13c */ u8 pad_13c[0x4];
    /* 140 */ void *mUnk_140;
    /* 144 */ void *mUnk_144;
    /* 148 */ u8 mUnk_148;
    /* 149 */ u8 pad_149[0x3];
    /* 14c */ void *mUnk_14c;
    /* 150 */ u8 pad_150[0x1c];
    /* 16c */ s32 mUnk_16c;
    /* 170 */ u8 pad_170[0xc];
    /* 17c */ u8 mUnk_17c;
    /* 17d */ u8 mUnk_17d;
    /* 17e */ u8 mUnk_17e;
    /* 17f */ u8 mUnk_17f;
    /* 180 */ u8 pad_180[0x8];
    /* 188 */ s32 mUnk_188;
    /* 18c */ s32 mUnk_18c;
    /* 190 */ void *mUnk_190;
    /* 194 */ Unk020f4724B *mUnk_194;
    /* 198 */ s32 mUnk_198;
    /* 19c */ s32 mUnk_19c;
};

extern UnkStruct_020fc400 *data_ov000_02101ec0;
