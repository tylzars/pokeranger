#pragma once

#include "types.h"
#include "main/unk_types.h"

class UnkStruct_0209a610;

class UnkStruct_020fadf8 : public UnkStruct_0201f360 {
public:
    UnkStruct_020fadf8();
    virtual ~UnkStruct_020fadf8();
};

class UnkStruct_020fa8d4 : public UnkStruct_020fadf8 {
public:
    UnkStruct_020fa8d4();
    virtual ~UnkStruct_020fa8d4();
    virtual UnkStruct_0201e8d0B * func_v118();
    virtual s32 func_v119(s32 a, s32 b, s32 c);

    /* 0034 */ u8 pad_0034[0x38];
    /* 006c */ s32 mUnk_006c;
    /* 0070 */ s32 mUnk_0070;
    /* 0074 */ s32 mUnk_0074;
    /* 0078 */ s32 mUnk_0078;
    /* 007c */ s32 mUnk_007c;
    /* 0080 */ u8 pad_0080[0x3150];
    /* 31d0 */ void *mUnk_31d0;
    /* 31d4 */ u8 pad_31d4[0xc8];
    /* 329c */ UnkStruct_0209a610 *mUnk_329c;
    /* 32a0 */ u8 pad_32a0[0x800];
    /* 3aa0 */ void *mUnk_3aa0;
    /* 3aa4 */ u8 pad_3aa4[0x56b4];
    /* 9158 */ u16 mUnk_9158;
    /* 915a */ u8 pad_915a[0x2ee];
    /* 9448 */ u16 mUnk_9448;
    /* 944a */ u8 pad_944a[0x2da];
    /* 9724 */ s32 mUnk_9724;
    /* 9728 */ u8 mUnk_9728;
};

class UnkStruct_020fb318 : public UnkStruct_02066b4c {
public:
    UnkStruct_020fb318();
    virtual ~UnkStruct_020fb318();
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v6();

    /* 2b6 */ u16 mUnk_2b6;
    /* 2b8 */ u16 mUnk_2b8;
    /* 2ba */ u8 mUnk_2ba;
    /* 2bb */ u8 pad_2bb[0x1];
    /* 2bc */ void *mUnk_2bc;
    /* 2c0 */ u8 pad_2c0[0x14];
    /* 2d4 */ s32 mUnk_2d4;
    /* 2d8 */ s32 mUnk_2d8;
    /* 2dc */ s32 mUnk_2dc;
    /* 2e0 */ s32 mUnk_2e0;
    /* 2e4 */ s32 mUnk_2e4;
    /* 2e8 */ s32 mUnk_2e8;
    /* 2ec */ u8 mUnk_2ec;
    /* 2ed */ u8 mUnk_2ed;
};

class UnkStruct_ov007_020fa3a0 : public UnkStruct_02066b4c {
public:
    virtual ~UnkStruct_ov007_020fa3a0();
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v6();

    /* 2b6 */ u16 mUnk_2b6;
    /* 2b8 */ u16 mUnk_2b8;
    /* 2ba */ u8 mUnk_2ba;
    /* 2bb */ u8 pad_2bb[0x5];
    /* 2c0 */ u16 mUnk_2c0;
    /* 2c2 */ u8 pad_2c2[0x4];
    /* 2c6 */ u8 mUnk_2c6;
    /* 2c7 */ u8 pad_2c7[0xd];
    /* 2d4 */ s32 mUnk_2d4;
    /* 2d8 */ s32 mUnk_2d8;
    /* 2dc */ u8 pad_2dc[0x4];
    /* 2e0 */ void *mUnk_2e0;
    /* 2e4 */ u8 pad_2e4[0x4];
    /* 2e8 */ s32 mUnk_2e8;
    /* 2ec */ u8 mUnk_2ec;
    /* 2ed */ u8 mUnk_2ed;
};
