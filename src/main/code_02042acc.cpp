#include "main/code_02042acc.h"
#include "main/code_02047210.h"
#include "main/code_0203f27c.h"
#include "main/code_0206bd90.h"
#include "main/code_0206efd8.h"

#pragma thumb on

void Pokemon::StopRecordEffect() {
    GetNoInKind();
    if (IsEffectAlive(&mRecordEffect)) {
        u16 effectId = mRecord->mAttackParams->mEffectId;
        RemoveEffectEmittersByIdOwner(&mAccessMap->mEffectMgr, effectId, this);
        if (effectId == 0x18e) {
            RemoveEffectEmittersByIdOwner(&mAccessMap->mEffectMgr, 0x18f, this);
        }
    }
    EffectEmitter *noEmitter = NULL;
    mRecordEffect.mEmitter = noEmitter;
    if (noEmitter != NULL) {
        mRecordEffect.mUnk_04 = noEmitter->mSerial;
    } else {
        mRecordEffect.mUnk_04 = 0;
    }
}
