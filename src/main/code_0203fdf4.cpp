#include "main/code_0203fdf4.h"
#include "main/unk_types.h"
#include "main/code_0202d20c.h"
#include "main/code_0203f27c.h"

#pragma thumb on

int func_0203fdf4(UnkStruct_020346f0 *a) {
    switch (a->vfunc_4()) {
        case 230:
        case 231:
        case 232:
        case 233:
        case 234:
        case 235:
            return 1;
    }
    return 0;
}

void func_0203fe28(UnkStruct_020346f0 *a) {
    switch (a->mUnk_4b8->mUnk_30->mUnk_10) {
        case 0:
            ((Unk0202d20cE *) &a->mUnk_4fc)->mUnk_00[0].func_v2(19);
            break;
        case 1:
            ((Unk0202d20cE *) &a->mUnk_4fc)->mUnk_00[0].func_v2(20);
            break;
        case 2:
            ((Unk0202d20cE *) &a->mUnk_4fc)->mUnk_00[0].func_v2(21);
            break;
    }
}
