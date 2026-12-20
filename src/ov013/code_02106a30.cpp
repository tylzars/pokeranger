#include "ov013/code_02106a30.h"
#include "main/code_02074ad4.h"
#include "main/code_02001af4.h"
#include "code_020c7d94.h"
#include "ov013/code_02106a00.h"
#include "ov013/code_02106be8.h"
#include "main/code_02006e80.h"
#include "ov013/code_020fa3a0_ov013.h"

UnkStruct_02106a30::UnkStruct_02106a30() {
    s32 i;
    s32 t = OS_GetTickLo();
    mUnk_00 = new Unk020b2bfc(t | 1);
    for (i = 0; i < 2; i++) {
        mUnk_04[i] = new UnkStruct_02106cf0(i);
        mUnk_0c[i] = 0;
        mUnk_0e[i] = 0;
    }
}

s32 UnkStruct_02106cf0::func_ov013_02106a84(s32 a, s32 b) {
    if (mUnk_2ea == 1) {
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            Vec3 v = *(Vec3 *) vfunc_08();
            v.x = (v.x >> 5) + 128;
            v.y = 96 - (v.y >> 5);
            if (a >= v.x - 16 && a <= v.x + 16 && b >= v.y - 48 && b <= v.y) {
                return 1;
            }
        }
    }
    return 0;
}
