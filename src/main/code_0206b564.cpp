#include "main/code_0206b564.h"
#include "main/code_0206e34c.h"

#pragma thumb off

u16 GetEffectLifeBySerial(Unk020519ccH *manager, Unk0206a318C *handle) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mUnk_04 == effect->mUnk_354) {
            return effect->mUnk_2b8;
        }
        effect = effect->mUnk_360;
    }
    return 0xffff;
}
