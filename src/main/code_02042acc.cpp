#include "main/code_02042acc.h"
#include "main/code_02047210.h"
#include "main/code_0203f27c.h"
#include "main/code_0206bd90.h"
#include "main/code_0206efd8.h"

#pragma thumb on

void Pokemon::StopRecordEffect() {
    GetNoInKind();
    if (IsEffectAlive(&mRecordEffect)) {
        u16 r = mRecord->mAttackParams->mEffectId;
        RemoveEffectEmittersByIdOwner(&mAccessMap->mEffectMgr, r, this);
        if (r == 0x18e) {
            RemoveEffectEmittersByIdOwner(&mAccessMap->mEffectMgr, 0x18f, this);
        }
    }
    EffectEmitter *p = NULL;
    mRecordEffect.mEmitter = p;
    if (p != NULL) {
        mRecordEffect.mUnk_04 = p->mSerial;
    } else {
        mRecordEffect.mUnk_04 = 0;
    }
}
