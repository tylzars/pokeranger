#include "main/code_020417f0.h"
#include "main/code_0202cb30.h"
#include "main/code_02007bc4.h"
#include "main/code_02058084.h"

#pragma thumb on

void UnkStruct_020346f0::func_020417f0() {
    u32 r = func_020583fc(&mUnk_2fc, vfunc_76());
    switch (r) {
        case 2:
        case 0x80:
        case 0x100:
        case 0x200000:
            ((Unk0202d20cE *) &mUnk_4fc)->mUnk_00[0].func_v2(94);
            break;
        case 4:
        case 8:
        case 0x10:
            ((Unk0202d20cE *) &mUnk_4fc)->mUnk_00[0].func_v2(93);
            break;
    }
}
