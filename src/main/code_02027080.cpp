#include "main/code_02027080.h"
#include "main/code_02023168.h"

void func_02027080(CaptureLine *a, Unk02003260A *b, Vec3 *c, s32 d, s32 e) {
    s32 f = 0;
    switch (d) {
        case 2:
            f = 0x163;
            break;
        case 4:
            f = 0x164;
            break;
        case 7:
            f = 0x165;
            break;
        case 9:
            f = 0x166;
            break;
        case 10:
            f = 0x167;
            break;
        case 11:
            f = 0x168;
            break;
        case 14:
            f = 0x169;
            break;
        case 12:
            f = 0x16a;
            break;
        case 13:
            f = 0x16b;
            break;
        case 16:
            f = 0x16c;
            break;
        case 0:
            f = 0x16d;
            break;
    }
    if (f != 0) {
        func_02023634(a, b, f, c, d, e);
    }
}
