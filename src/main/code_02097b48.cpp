#include "main/code_02097b48.h"
#include "main/code_020346f0.h"
#include "main/code_02088c34.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"
#include "main/code_0209abc0.h"

#pragma thumb off

UnkStruct_02097b48::UnkStruct_02097b48(s32 a) {
    mUnk_00 = 0;
    mUnk_08 = a;
}

UnkStruct_02097b48::~UnkStruct_02097b48() {}

s32 func_02097b48(UnkStruct_02097b48 *a) {
    switch (a->mUnk_00) {
        case 0:
            a->mUnk_04 = func_0209ac38(1, 0x012e0003, 0, 0, 0, 0);
            {
                UnkStruct_0209a610 *p = a->mUnk_04;
                p->mUnk_f4 = 0;
                p->mUnk_f6 = 0;
            }
            data_020f18c8->vfunc_96(a->mUnk_08, 0);
            a->mUnk_00 = 1;
            break;
        case 1:
            if (data_020f18c8->vfunc_97() != 0) {
                a->mUnk_00 = 2;
            }
            break;
        case 2:
            if ((a->mUnk_04->mUnk_4d & 2) > 0) {
                a->mUnk_00 = 3;
                a->mUnk_04->mUnk_4d |= 7;
            }
            break;
        case 3:
            return 1;
    }
    return 0;
}
