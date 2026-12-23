#include "main/code_0206b8cc.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void SetEffectPosBySerial(EffectMgr *manager, Unk0206a318C *handle, Vec3 *pos) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mUnk_04 == effect->mSerial) {
            SetBillboardPosition(*effect, *pos);
        }
        effect = effect->mNextEffect;
    }
}
