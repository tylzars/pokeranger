#pragma once

#include "types.h"

#include "main/code_0206549c.h"
#include "main/code_0206a318.h"
#include "main/code_0206f484.h"
#include "main/code_020020d4.h"
#include "main/code_0206e77c.h"
#include "main/code_020b20e8.h"
#include "main/code_020b2bfc.h"

struct Unk020655e0;
class Unk020519ccH;

struct Unk0206a944;

class EffectControl;

typedef struct Unk020655e0 {
    /* 00 */ Vec3 mUnk_00;
    /* 0c */ EffectControl *mUnk_0c;
    /* 10 */ u8 pad_10[0x34 - 0x10];
    /* 34 */ EffectControl *mUnk_34;
    /* 38 */ u8 mUnk_38[0xe];
    /* 46 */ u8 mUnk_46;
} Unk020655e0;

typedef struct Unk020655e0C : Unk0206a318C {
} Unk020655e0C;

u8 IsHitEffectKept(Unk020655e0 *area);
u32 GetHitEffectBonus(Unk020655e0 *area);
