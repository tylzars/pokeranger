#include "main/code_02042acc.h"
#include "main/code_0203f27c.h"
#include "main/code_0206bd90.h"
#include "main/code_0206efd8.h"

#pragma thumb on

void func_02042acc(UnkStruct_020346f0 *a) {
    a->vfunc_7();
    if (func_0206efd8(&a->mUnk_564)) {
        u16 r = a->mUnk_4b8->mUnk_28->mUnk_00;
        func_0206bd90((Unk020698d4 *) ((u8 *) a->mUnk_2f8 + 0x19b0), r, (s32) a);
        if (r == 0x18e) {
            func_0206bd90((Unk020698d4 *) ((u8 *) a->mUnk_2f8 + 0x19b0), 0x18f, (s32) a);
        }
    }
    Unk0206a318B *p = 0;
    a->mUnk_564.mUnk_00 = p;
    if (p != 0) {
        a->mUnk_564.mUnk_04 = p->mUnk_4c;
    } else {
        a->mUnk_564.mUnk_04 = 0;
    }
}
