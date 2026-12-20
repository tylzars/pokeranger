#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_0202ba08.h"

class UnkStruct_0206fdb4;

class UnkStruct_020fcb04 : public UnkStruct_0201f360 {
public:
    UnkStruct_020fcb04();
    virtual ~UnkStruct_020fcb04();
};

class UnkStruct_020fc498 : public UnkStruct_020fcb04 {
public:
    UnkStruct_020fc498();
    virtual ~UnkStruct_020fc498();
    virtual UnkStruct_0201e8d0B * func_v118();
    virtual void func_v119();
    void func_ov014_020fbf08(u32 a);

    /* 0034 */ u8 pad_0034[0x4468];
    /* 449c */ u8 mUnk_449c;
    /* 449d */ u8 pad_449d[0x3];
    /* 44a0 */ void *mUnk_44a0;
    /* 44a4 */ u16 mUnk_44a4;
    /* 44a6 */ u8 pad_44a6[0x4e2e];
    /* 92d4 */ u8 mUnk_92d4;
    /* 92d5 */ u8 pad_92d5[0x7ff];
    /* 9ad4 */ void *mUnk_9ad4;
    /* 9ad8 */ void *mUnk_9ad8;
    /* 9adc */ void *mUnk_9adc;
    /* 9ae0 */ void *mUnk_9ae0;
    /* 9ae4 */ void *mUnk_9ae4;
    /* 9ae8 */ u8 pad_9ae8[0x78];
    /* 9b60 */ Unk0202ba08 mUnk_9b60;
    /* 9b88 */ s32 mUnk_9b88;
    /* 9b8c */ void *mUnk_9b8c;
    /* 9b90 */ void *mUnk_9b90;
    /* 9b94 */ void *mUnk_9b94;
    /* 9b98 */ void *mUnk_9b98;
    /* 9b9c */ void *mUnk_9b9c;
    /* 9ba0 */ void *mUnk_9ba0;
    /* 9ba4 */ void *mUnk_9ba4;
    /* 9ba8 */ void *mUnk_9ba8;
    /* 9bac */ void *mUnk_9bac;
    /* 9bb0 */ void *mUnk_9bb0;
    /* 9bb4 */ void *mUnk_9bb4;
    /* 9bb8 */ void *mUnk_9bb8;
    /* 9bbc */ u8 pad_9bbc[0x14];
    /* 9bd0 */ void *mUnk_9bd0;
    /* 9bd4 */ u8 pad_9bd4[0x14];
    /* 9be8 */ UnkStruct_0206fdb4 *mUnk_9be8;
    /* 9bec */ void *mUnk_9bec;
    /* 9bf0 */ void *mUnk_9bf0;
    /* 9bf4 */ void *mUnk_9bf4;
    /* 9bf8 */ u8 pad_9bf8[0x30];
    /* 9c28 */ void *mUnk_9c28;
    /* 9c2c */ s32 mUnk_9c2c;
    /* 9c30 */ u8 pad_9c30[0x50];
    /* 9c80 */ u8 mUnk_9c80;
    /* 9c81 */ u8 pad_9c81[0x3];
    /* 9c84 */ s32 mUnk_9c84;
    /* 9c88 */ s16 mUnk_9c88;
    /* 9c8a */ u8 mUnk_9c8a;
    /* 9c8b */ u8 pad_9c8b[0x1];
    /* 9c8c */ s32 mUnk_9c8c;
    /* 9c90 */ u8 mUnk_9c90;
    /* 9c91 */ u8 mUnk_9c91;
};
