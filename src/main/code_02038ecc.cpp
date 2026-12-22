#include "main/code_02038ecc.h"
#include "main/code_020346f0.h"
#include "main/code_02044ab4.h"

#pragma thumb on

s32 UnkStruct_020346f0::NextBobOffset(s32 speed) {
    s32 offset;
    s32 quarter;

    switch (mMoveKind) {
        case 19:
            offset = (speed >> 2) * data_020df688[(((mBobAngle & 0xffff) >> 4)) << 1] >> 12;
            mBobAngle += 0x200;
            return offset;
        case 15:
        case 17:
            offset = speed * data_020df688[(((mBobAngle & 0xffff) >> 4)) << 1] >> 12;
            mBobAngle += 0x800;
            return offset;
        case 37:
            if ((mBobAngle & 0xffff) == 0) {
                quarter = speed >> 2;
                mBobHeight = quarter + func_02044ab4(quarter);
            }
            offset = mBobHeight * data_020df688[(((mBobAngle & 0xffff) >> 4)) << 1] >> 12;
            mBobAngle += 0x400;
            return offset;
        case 23:
            break;
    }
    offset = (speed >> 2) * data_020df688[(((mBobAngle & 0xffff) >> 4)) << 1] >> 12;
    mBobAngle += 0x200;
    return offset;
}
