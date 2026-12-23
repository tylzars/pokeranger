#include "main/code_02042acc.h"
#include "main/code_0203f27c.h"
#include "main/code_0206bd90.h"
#include "main/code_0206efd8.h"

#pragma thumb on

void UnkStruct_020346f0::StopRecordEffect() {
    vfunc_7();
    if (IsEffectAlive(&mRecordEffect)) {
        u16 r = mRecord->mUnk_28->mEffectId;
        RemoveEffectEmittersByIdOwner((Unk020519ccH *) ((u8 *) mUnk_2f8 + 0x19b0), r, (s32) this);
        if (r == 0x18e) {
            RemoveEffectEmittersByIdOwner((Unk020519ccH *) ((u8 *) mUnk_2f8 + 0x19b0), 0x18f, (s32) this);
        }
    }
    Unk0206a318B *p = NULL;
    mRecordEffect.mUnk_00 = p;
    if (p != NULL) {
        mRecordEffect.mUnk_04 = p->mUnk_4c;
    } else {
        mRecordEffect.mUnk_04 = 0;
    }
}
