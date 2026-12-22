#include "main/code_0206fa70.h"
#include "main/code_02048acc.h"
#include "main/code_0206e29c.h"
#include "cpu_copy_fill_2.h"

#pragma thumb on

Unk0206fa4c *gEffectSoundQueue;

s32 func_0206fab8(Unk0206fa94 *flyingEffects) {
    if (flyingEffects->mArrivedCount != 0) {
        flyingEffects->mArrivedCount = flyingEffects->mArrivedCount - 1;
        return TRUE;
    }
    return FALSE;
}

void func_0206fa94(Unk0206fa94 *flyingEffects) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (func_0206fc5c(&flyingEffects->mEffects[i]) != 0) {
            flyingEffects->mArrivedCount = flyingEffects->mArrivedCount + 1;
        }
    }
}

Unk02048accE::Unk02048accE() {
    gEffectSoundQueue = mUnk_00;
    MI_CpuFill8(this, 0, 12);
}

Unk02048accE::~Unk02048accE() {
    gEffectSoundQueue = NULL;
}
