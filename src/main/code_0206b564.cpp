#include "main/code_0206b564.h"

#pragma thumb off

u16 GetEffectLifeBySerial(Unk020655e0 *manager, Unk0206a318C *handle) {
    Unk020655e0B *effect = manager->mUnk_0c;
    while (effect != NULL) {
        if (handle->mUnk_04 == effect->mUnk_354) {
            return effect->mUnk_2b8;
        }
        effect = effect->mUnk_360;
    }
    return 0xffff;
}
