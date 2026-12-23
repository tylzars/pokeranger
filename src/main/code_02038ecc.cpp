#include "main/code_02038ecc.h"
#include "main/code_020346f0.h"
#include "main/code_02044ab4.h"

#pragma thumb on

s32 Pokemon::NextBobOffset(s32 speed) {
    s32 offset;
    s32 quarter;

    switch (mMoveKind) {
        case 19:
            offset = FROM_FIXED12((speed >> 2) * SIN_OF_ANGLE(mBobAngle & 0xffff));
            mBobAngle += 0x200;
            return offset;
        case 15:
        case 17:
            offset = FROM_FIXED12(speed * SIN_OF_ANGLE(mBobAngle & 0xffff));
            mBobAngle += 0x800;
            return offset;
        case POKEMON_MOVE_KIND_RANDOM_BOB:
            if ((mBobAngle & 0xffff) == 0) {
                quarter = speed >> 2;
                mBobHeight = quarter + MapRandomBelow(quarter);
            }
            offset = FROM_FIXED12(mBobHeight * SIN_OF_ANGLE(mBobAngle & 0xffff));
            mBobAngle += 0x400;
            return offset;
        case POKEMON_MOVE_KIND_ZIGZAG_FLY:
            break;
    }
    offset = FROM_FIXED12((speed >> 2) * SIN_OF_ANGLE(mBobAngle & 0xffff));
    mBobAngle += 0x200;
    return offset;
}
