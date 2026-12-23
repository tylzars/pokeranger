#include "main/code_0203a91c.h"

void Pokemon::AddHeadingStep(Vec3 *move, s32 length, s32 angle) {
    s32 trig;

    trig = LookupSin(angle);
    if (angle < 0) {
        angle = -angle;
    }
    move->x = move->x + (-(trig * length) >> 12);
    trig = gSinCosTable[RADIANS_SIN_COS_INDEX(angle) + 1];
    move->z = move->z + (-(trig * length) >> 12);
}
