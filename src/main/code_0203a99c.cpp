#include "main/code_0203a99c.h"

void Pokemon::ApplyFall(Vec3 *move) {
    if (vfunc_08()->y > 0) {
        move->y += mVelocityY;
        if (move->y + vfunc_08()->y < 0) {
            move->y = -vfunc_08()->y;
            mVelocityY = 0;
        } else {
            mVelocityY += mFallAccel;
        }
    }
}
