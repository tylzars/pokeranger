#pragma once

#include "types.h"
#include "main/unk_types.h"

class UnkStruct_020fb614 {
public:
    virtual s32 func_v0();
    virtual s32 func_v1();
    virtual s32 func_v2();

    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 pad_06[0x2];
    /* 08 */ void *mUnk_08;
    /* 0c */ u8 pad_0c[0x4];
    /* 10 */ void *mUnk_10;
};

class UnkStruct_020fb83c {
public:
    virtual s32 func_v0();
    virtual s32 func_v1();
    virtual s32 func_v2();

    /* 04 */ void *mUnk_04;
};

class UnkStruct_020fb8f4 {
public:
    virtual s32 func_v0();
    virtual s32 func_v1();
    virtual s32 func_v2();

    /* 04 */ u8 pad_04[0x4];
    /* 08 */ void *mUnk_08;
};

class UnkStruct_020fb130 : public UnkStruct_0201f360 {
public:
    UnkStruct_020fb130();
    virtual ~UnkStruct_020fb130();
};

class UnkStruct_020faf60 : public UnkStruct_020fb130 {
public:
    UnkStruct_020faf60();
    virtual ~UnkStruct_020faf60();
    virtual UnkStruct_0201e8d0B * func_v118();
    virtual s32 func_v119(s32 a, s32 b, s32 c);

    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ void *mUnk_3c;
    /* 40 */ u8 pad_40[0x4];
    /* 44 */ void *mUnk_44;
    /* 48 */ u8 pad_48[0x9c];
    /* e4 */ s32 mUnk_e4;
};
