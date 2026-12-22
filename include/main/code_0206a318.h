#pragma once

#include "types.h"
#include "main/code_02003260G.h"

struct Unk0206549c;
struct Unk020655e0;
struct Unk020698d4;

typedef struct Unk0206a318B {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ Vec3 mUnk_04;
    /* 10 */ Vec3 mUnk_10;
    /* 1c */ Vec3 mUnk_1c;
    /* 28 */ u16 mUnk_28;
    /* 2a */ u16 mUnk_2a;
    /* 2c */ u16 mUnk_2c;
    /* 2e */ u16 mUnk_2e;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s16 mUnk_34;
    /* 36 */ s16 mUnk_36;
    /* 38 */ s16 mUnk_38;
    /* 3a */ u8 mUnk_3a;
    /* 3b */ u8 mUnk_3b;
    /* 3c */ u8 mUnk_3c;
    /* 3d */ u8 mUnk_3d_0 : 4;
    /* 3d */ u8 mUnk_3d_4 : 3;
    /* 3d */ u8 mUnk_3d_7 : 1;
    /* 3e */ u8 mUnk_3e_0 : 5;
    /* 3e */ u8 mUnk_3e_5 : 1;
    /* 3e */ u8 mUnk_3e_6 : 1;
    /* 3e */ u8 mUnk_3e_7 : 1;
    /* 3f */ u8 mUnk_3f;
    /* 40 */ u8 mUnk_40;
    /* 41 */ u8 mUnk_41_0 : 7;
    /* 41 */ u8 mUnk_41_7 : 1;
    /* 42 */ s16 mUnk_42;
    /* 44 */ u16 mUnk_44;
    /* 46 */ u8 pad_46[2];
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ Unk02003260G mUnk_50;
    union {
        /* 58 */ struct Unk020655e0 *mUnk_58;
        /* 58 */ struct Unk020698d4 *mUnk_58_p;
    };
    /* 5c */ void (*mUnk_5c)(struct Unk0206549c *, struct Unk0206549c *);
} Unk0206a318B;

typedef struct Unk0206a318 {
    /* 00 */ u8 pad_00[4];
    /* 04 */ Unk0206a318B *mUnk_04;
    /* 08 */ u8 pad_08[0x12];
    /* 1a */ u16 mUnk_1a;
} Unk0206a318;

typedef struct Unk0206a318C {
    /* 00 */ Unk0206a318B *mUnk_00;
    /* 04 */ s32 mUnk_04;
} Unk0206a318C;

Unk0206a318B *AllocEffectEmitter(Unk0206a318 *manager);
void SetEmitterUniformScale(Unk0206a318C *handle, s32 scale);
void func_0206f048(Unk0206a318C *handle, Unk0206a318B *emitter);
