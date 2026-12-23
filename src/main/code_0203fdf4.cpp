#include "main/code_0203fdf4.h"
#include "main/code_0202cb30.h"
#include "main/code_0203f27c.h"

#pragma thumb on

void UnkStruct_020346f0::PlayFgmByKind() {
    switch (mRecord->mUnk_30->mFgmKind) {
        case 0:
            mUnk_4fc[0].func_v2(19);
            break;
        case 1:
            mUnk_4fc[0].func_v2(20);
            break;
        case 2:
            mUnk_4fc[0].func_v2(21);
            break;
    }
}

int UnkStruct_020346f0::func_0203fdf4() {
    switch (vfunc_4()) {
        case 230:
        case 231:
        case 232:
        case 233:
        case 234:
        case 235:
            return TRUE;
    }
    return FALSE;
}
