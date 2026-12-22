#include "main/code_02042acc.h"
#include "main/code_0203f27c.h"
#include "main/code_0206bd90.h"
#include "main/code_0206efd8.h"

#pragma thumb on

void UnkStruct_020346f0::func_02042acc() {
    vfunc_7();
    if (func_0206efd8(&mUnk_564)) {
        u16 r = mUnk_4b8->mUnk_28->mUnk_00;
        RemoveEffectEmittersByIdOwner((Unk020698d4 *) ((u8 *) mUnk_2f8 + 0x19b0), r, (s32) this);
        if (r == 0x18e) {
            RemoveEffectEmittersByIdOwner((Unk020698d4 *) ((u8 *) mUnk_2f8 + 0x19b0), 0x18f, (s32) this);
        }
    }
    Unk0206a318B *p = NULL;
    mUnk_564.mUnk_00 = p;
    if (p != NULL) {
        mUnk_564.mUnk_04 = p->mUnk_4c;
    } else {
        mUnk_564.mUnk_04 = 0;
    }
}
