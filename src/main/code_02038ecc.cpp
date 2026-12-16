#include "main/code_02038ecc.h"
#include "main/code_020346f0.h"
#include "main/code_02044ab4.h"

#pragma thumb on

s32 func_02038ecc(UnkStruct_020346f0 *a, s32 b) {
    s32 c;
    s32 d;

    switch (a->mUnk_4a4) {
        case 19:
            c = (b >> 2) * data_020df688[(((a->mUnk_6fc & 0xffff) >> 4)) << 1] >> 12;
            a->mUnk_6fc += 0x200;
            return c;
        case 15:
        case 17:
            c = b * data_020df688[(((a->mUnk_6fc & 0xffff) >> 4)) << 1] >> 12;
            a->mUnk_6fc += 0x800;
            return c;
        case 37:
            if ((a->mUnk_6fc & 0xffff) == 0) {
                d = b >> 2;
                a->mUnk_700 = d + func_02044ab4(d);
            }
            c = a->mUnk_700 * data_020df688[(((a->mUnk_6fc & 0xffff) >> 4)) << 1] >> 12;
            a->mUnk_6fc += 0x400;
            return c;
        case 23:
            break;
    }
    c = (b >> 2) * data_020df688[(((a->mUnk_6fc & 0xffff) >> 4)) << 1] >> 12;
    a->mUnk_6fc += 0x200;
    return c;
}
