#include "main/code_0206b8cc.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void SetEffectPosBySerial(Unk020519ccH *manager, Unk0206a318C *handle, Vec3 *pos) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mUnk_04 == effect->mUnk_354) {
            SetBillboardPosition(effect, pos);
        }
        effect = effect->mUnk_360;
    }
}
