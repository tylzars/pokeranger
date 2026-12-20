#pragma once

#include "types.h"
#include "main/unk_types.h"

class UnkStruct_0209a610;

class UnkStruct_020fb9a8 : public UnkStruct_02071058 {
public:
    virtual ~UnkStruct_020fb9a8();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual void func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7(s32 a, s32 b, s32 c);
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

    /* 0042 */ u8 pad_0042[0x17a6];
    /* 17e8 */ void *mUnk_17e8;
    /* 17ec */ void *mUnk_17ec;
    /* 17f0 */ u8 pad_17f0[0x50];
    /* 1840 */ void *mUnk_1840;
    /* 1844 */ void *mUnk_1844;
    /* 1848 */ void *mUnk_1848;
    /* 184c */ u8 pad_184c[0x10];
    /* 185c */ UnkStruct_0209a610 *mUnk_185c;
    /* 1860 */ u8 pad_1860[0x6c];
    /* 18cc */ s32 mUnk_18cc;
    /* 18d0 */ u8 pad_18d0[0x56e4];
    /* 6fb4 */ void *mUnk_6fb4;
    /* 6fb8 */ void *mUnk_6fb8;
    /* 6fbc */ void *mUnk_6fbc;
    /* 6fc0 */ void *mUnk_6fc0;
    /* 6fc4 */ void *mUnk_6fc4;
    /* 6fc8 */ void *mUnk_6fc8;
    /* 6fcc */ u8 pad_6fcc[0x28];
    /* 6ff4 */ void *mUnk_6ff4;
    /* 6ff8 */ void *mUnk_6ff8;
    /* 6ffc */ void *mUnk_6ffc;
    /* 7000 */ void *mUnk_7000;
    /* 7004 */ u8 pad_7004[0x7];
    /* 700b */ u8 mUnk_700b;
    /* 700c */ u8 mUnk_700c;
};

class UnkStruct_020fb98c : public UnkStruct_0209a610 {
public:
    virtual ~UnkStruct_020fb98c();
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
    /* 194 */ void *mUnk_194;
    /* 198 */ s32 mUnk_198;
    /* 19c */ s32 mUnk_19c;
};

extern UnkStruct_020fc400 *data_ov000_02101ec0;
