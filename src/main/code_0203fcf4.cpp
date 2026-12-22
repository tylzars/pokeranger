#include "main/code_0203fcf4.h"

s32 UnkStruct_020346f0::GetRestState() {
    switch (mMoveKind) {
        case 15:
        case 17:
        case 18:
        case 19:
        case 20:
        case 23:
        case 24:
        case 37:
            return 5;
        case 2:
        case 16:
        case 21:
        case 22:
            if (vfunc_76()->y > 0) {
                return 5;
            }
            break;
    }
    return 4;
}
