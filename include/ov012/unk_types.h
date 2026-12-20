#pragma once

#include "types.h"
#include "main/unk_types.h"

class UnkStruct_0209a610;

class UnkStruct_020fad90 : public UnkStruct_0201f360 {
public:
    UnkStruct_020fad90();
    virtual ~UnkStruct_020fad90();
};

class UnkStruct_020faa78 : public UnkStruct_020fad90 {
public:
    UnkStruct_020faa78();
    virtual ~UnkStruct_020faa78();
    virtual UnkStruct_0201e8d0B * func_v118();
    virtual s32 func_v119(s32 a, s32 b, s32 c);

    /* 0034 */ u8 pad_0034[0x5734];
    /* 5768 */ void *mUnk_5768;
    /* 576c */ u8 pad_576c[0x9c];
    /* 5808 */ UnkStruct_0209a610 *mUnk_5808;
    /* 580c */ u8 pad_580c[0x800];
    /* 600c */ void *mUnk_600c;
    /* 6010 */ u8 pad_6010[0x28];
    /* 6038 */ s32 mUnk_6038;
    /* 603c */ void *mUnk_603c;
    /* 6040 */ void *mUnk_6040;
    /* 6044 */ u16 mUnk_6044;
    /* 6046 */ u8 mUnk_6046;
};
