#include "main/code_0206b8cc.h"

#pragma thumb off

void SetEffectPosBySerial(Unk020655e0 *manager, Unk0206a318C *handle, Vec3 *pos) {
    Unk020655e0B *effect = manager->mUnk_0c;
    while (effect != NULL) {
        if (handle->mUnk_04 == effect->mUnk_354) {
            SetBillboardPosition(effect, pos);
        }
        effect = effect->mUnk_360;
    }
}
