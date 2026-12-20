#include "main/code_020b2760.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"

#pragma thumb off

UnkStruct_020b2760 *func_020b2760(UnkStruct_020b2760 *a, u32 b, u32 c) {
    *(void **) a = data_020e4134;
    a->mUnk_04 = 0;
    a->mUnk_08 = 0;
    a->mUnk_0c = 0;
    *(void **) a = data_020e4094;
    a->mUnk_10 = data_020e40f8;
    a->mUnk_14 = 0;
    a->mUnk_18 = 0;
    a->mUnk_1c = 0;
    UnkStruct_020b2690 *d = func_020b26b0(data_020f1864, b, c, &data_020f1864->mUnk_04);
    a->vfunc_14((u8 *) d + 16);
    return a;
}
