#include "main/code_0206b8cc.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void SetEffectPosBySerial(EffectMgr *manager, EffectHandle *handle, Vec3 *pos) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mSerial == effect->mSerial) {
            SetBillboardPosition(*effect, *pos);
        }
        effect = effect->mNextEffect;
    }
}
