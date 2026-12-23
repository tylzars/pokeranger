#include "main/code_02042acc.h"
#include "main/code_02047210.h"
#include "main/code_0203f27c.h"
#include "main/code_0206bd90.h"
#include "main/code_0206efd8.h"

#pragma thumb on

void UnkStruct_020346f0::StopRecordEffect() {
    vfunc_7();
    if (IsEffectAlive(&mRecordEffect)) {
        u16 r = mRecord->mUnk_28->mEffectId;
        RemoveEffectEmittersByIdOwner(&mUnk_2f8->mUnk_19b0, r, (s32) this);
        if (r == 0x18e) {
            RemoveEffectEmittersByIdOwner(&mUnk_2f8->mUnk_19b0, 0x18f, (s32) this);
        }
    }
    EffectEmitter *p = NULL;
    mRecordEffect.mUnk_00 = p;
    if (p != NULL) {
        mRecordEffect.mUnk_04 = p->mSerial;
    } else {
        mRecordEffect.mUnk_04 = 0;
    }
}
