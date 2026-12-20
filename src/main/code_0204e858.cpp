#include "main/code_0204e858.h"
#include "main/code_02049e1c.h"
#include "main/code_020346f0.h"
#include "main/code_0202c6c8.h"
#include "main/code_02003260.h"
#include "main/code_02048acc.h"
#include "main/code_0204efa8.h"
#include "main/code_02007bc4.h"

#pragma thumb off

int UnkStruct_02049e1c::func_0204e858() {
    UnkStruct_020346f0 *p = vfunc_10()->mUnk_00;
    while (p != NULL) {
        if (p->mUnk_4a0 != 3) {
            if (p->vfunc_36() == 0 || (p->mUnk_418 & 0x10) != 0) {
                return 0;
            }
        }
        p = p->mUnk_490;
    }
    return 1;
}

int UnkStruct_02049e1c::func_0204e8bc() {
    return func_0202c794((Unk020346f0C *) &mUnk_1924);
}

void UnkStruct_02049e1c::func_0204e8d4() {
    UnkStruct_020519cc::vfunc_9();
}

void UnkStruct_02049e1c::func_0204e8e0() {
    mUnk_19f8.x = mUnk_0324 << 12;
    mUnk_19f8.y = 0;
    mUnk_19f8.z = 0x78000;
    mUnk_19ec = data_020f44bc->func_02047d24(&mUnk_19f8);
}
