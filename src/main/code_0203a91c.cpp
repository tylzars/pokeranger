#include "main/code_0203a91c.h"

void UnkStruct_020346f0::AddHeadingStep(Vec3 *move, int length, int angle) {
    s32 trig;
    s32 index;

    if (angle >= 0) {
        trig = gSinCosTable[((((angle << 16) / 0x6488) & 0xffff) >> 4) << 1];
    } else {
        trig = -gSinCosTable[((((-angle << 16) / 0x6488) & 0xffff) >> 4) << 1];
    }
    if (angle < 0) {
        angle = -angle;
    }
    move->x = move->x + (-(trig * length) >> 12);
    index = (((angle << 16) / 0x6488) & 0xffff) >> 4;
    trig = gSinCosTable[(index << 1) + 1];
    move->z = move->z + (-(trig * length) >> 12);
}
