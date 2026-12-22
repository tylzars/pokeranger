#pragma once

#include "types.h"
#include "main/code_020655e0.h"

struct Unk0206b4acC {
    /* 0x00 */ u16 mEffectId;
    /* 0x02 */ u8 pad_02[0x4a];
    /* 0x4c */ s32 mSerial;
    /* 0x50 */ u8 pad_50[0x10];
};

struct Unk0206b4ac {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ Unk0206b4acC *mEmitters;
    /* 0x08 */ u8 pad_08[4];
    /* 0x0c */ Unk020655e0B *mActiveList;
    /* 0x10 */ u8 pad_10[0xa];
    /* 0x1a */ u16 mEmitterCount;
};

struct Unk0206b4acD {
    /* 0x00 */ u8 pad_00[0x58];
    /* 0x58 */ Unk0206b4ac *mManager;
};

struct Unk0206b4acB {
    /* 0x00 */ Unk0206b4acD *mEmitter;
    /* 0x04 */ s32 mSerial;
};

void func_0206b4ac(Unk0206b4ac *manager, Unk0206b4acB *handle);
