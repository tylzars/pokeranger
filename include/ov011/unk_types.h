#pragma once

#include "types.h"
#include "main/unk_types.h"

class UnkStruct_020fabdc : public UnkStruct_0201f360 {
public:
    UnkStruct_020fabdc();
    virtual ~UnkStruct_020fabdc();
};

class UnkStruct_020fa8b4 : public UnkStruct_020fabdc {
public:
    UnkStruct_020fa8b4();
    virtual ~UnkStruct_020fa8b4();
    virtual UnkStruct_0201e8d0B * func_v118();
    virtual s32 func_v119(s32 a, s32 b, s32 c);

    /* 034 */ s32 mUnk_034;
    /* 038 */ s32 mUnk_038;
    /* 03c */ u8 pad_03c[0x50];
    /* 08c */ s32 mUnk_08c;
    /* 090 */ s32 mUnk_090;
    /* 094 */ s32 mUnk_094;
    /* 098 */ s32 mUnk_098;
    /* 09c */ s32 mUnk_09c;
    /* 0a0 */ u8 pad_0a0[0xbc];
    /* 15c */ void *mUnk_15c;
    /* 160 */ void *mUnk_160;
};
