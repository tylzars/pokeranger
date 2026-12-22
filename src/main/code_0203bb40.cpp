#include "main/code_0203bb40.h"
#include "main/code_0206efd8.h"
#include "main/code_02040018.h"

#pragma thumb on

void UnkStruct_020346f0::func_0203bb40(u16 *b) {
    switch (vfunc_7()) {
        case 0xcf:
        case 0xd0:
        case 0xd1:
        case 0xd2:
            if (func_0206efd8(&mUnk_564) == 0) {
                if (func_02040288(this) != 0) {
                    *b = 9;
                }
            }
            break;
    }
}
