#pragma once

#include "types.h"
#include "main/code_020147d4.h"
#include "main/code_02088c34.h"
#include "main/code_0201f150.h"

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
    virtual void func_v119();

    /* 0034 */ u8 mUnk_0034[0x260c];
    /* 2640 */ Unk02014c24 mUnk_2640;
    /* 5714 */ s32 mUnk_5714;
    /* 5718 */ u8 pad_5718[0x50];
    /* 5768 */ void *mUnk_5768;
    /* 576c */ u8 pad_576c[0x30];
    /* 579c */ Unk020f4754 mUnk_579c;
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
