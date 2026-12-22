#include "main/code_0203a99c.h"

void UnkStruct_020346f0::ApplyFall(Vec3 *move) {
    if (vfunc_76()->y > 0) {
        move->y += mVelocityY;
        if (move->y + vfunc_76()->y < 0) {
            move->y = -vfunc_76()->y;
            mVelocityY = 0;
        } else {
            mVelocityY += mFallAccel;
        }
    }
}
