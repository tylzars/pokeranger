#include "main/code_02038ecc.h"
#include "main/code_020346f0.h"
#include "main/code_02044ab4.h"

#pragma thumb on

s32 UnkStruct_020346f0::func_02038ecc(s32 b) {
    s32 c;
    s32 d;

    switch (mUnk_4a4) {
        case 19:
            c = (b >> 2) * data_020df688[(((mUnk_6fc & 0xffff) >> 4)) << 1] >> 12;
            mUnk_6fc += 0x200;
            return c;
        case 15:
        case 17:
            c = b * data_020df688[(((mUnk_6fc & 0xffff) >> 4)) << 1] >> 12;
            mUnk_6fc += 0x800;
            return c;
        case 37:
            if ((mUnk_6fc & 0xffff) == 0) {
                d = b >> 2;
                mUnk_700 = d + func_02044ab4(d);
            }
            c = mUnk_700 * data_020df688[(((mUnk_6fc & 0xffff) >> 4)) << 1] >> 12;
            mUnk_6fc += 0x400;
            return c;
        case 23:
            break;
    }
    c = (b >> 2) * data_020df688[(((mUnk_6fc & 0xffff) >> 4)) << 1] >> 12;
    mUnk_6fc += 0x200;
    return c;
}
