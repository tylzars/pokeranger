#include "main/code_0203a91c.h"

void func_0203a91c(UnkStruct_020346f0 *a, Vec3 *b, int c, int d) {
    s32 e;
    s32 f;

    if (d >= 0) {
        e = data_020df688[((((d << 16) / 0x6488) & 0xffff) >> 4) << 1];
    } else {
        e = -data_020df688[((((-d << 16) / 0x6488) & 0xffff) >> 4) << 1];
    }
    if (d < 0) {
        d = -d;
    }
    b->x = b->x + (-(e * c) >> 12);
    f = (((d << 16) / 0x6488) & 0xffff) >> 4;
    e = data_020df688[(f << 1) + 1];
    b->z = b->z + (-(e * c) >> 12);
}
