#include "main/code_0203a99c.h"

void Pokemon::ApplyFall(Vec3 *move) {
    if (GetPosition()->y > 0) {
        move->y += mVelocityY;
        if (move->y + GetPosition()->y < 0) {
            move->y = -GetPosition()->y;
            mVelocityY = 0;
        } else {
            mVelocityY += mFallAccel;
        }
    }
}
