#include "main/code_02096674.h"
#include "main/code_02096af4.h"
#include "main/code_02097160.h"
#include "main/code_02001af4.h"
#include "main/code_02001afc.h"
#include "main/code_02073eb8.h"
#include "main/code_020a5c54.h"

#pragma thumb on

s32 func_02096674(UnkStruct_02096674 *a) {
    s32 r6 = 0;
    switch (a->mUnk_2004[a->mUnk_2404]) {
        case 0:
            a->mUnk_2404 = -1;
            a->mUnk_2408 = 4;
            break;
        case 4:
            a->mUnk_2429 = 1;
            a->mUnk_2404++;
            func_02096ab8(a);
            break;
        case 5:
            a->mUnk_2429 = r6;
            a->mUnk_2404++;
            func_02096a98(a);
            break;
        case 10:
            func_02097768(a->mUnk_0000);
            if (a->mUnk_2429 != 0) {
                a->mUnk_240c = r6;
            } else {
                a->mUnk_240c = a->mUnk_2410;
            }
            a->mUnk_2404++;
            if (a->mUnk_240c == 0 || a->mUnk_2428 != 0) {
                r6 = 1;
            }
            break;
        case 12:
            func_02097778(a->mUnk_0000);
            a->mUnk_2404++;
            break;
        case 13: {
            a->mUnk_2408 = 3;
            UnkStruct_02096d18 *r5 = data_020f4744;
            u32 r7 = func_020976f4(a->mUnk_0000);
            func_02096d34(r5, r7 + 8, func_020976e0(a->mUnk_0000) + 9);
            a->mUnk_2404++;
            break;
        }
        case 24:
            a->mUnk_2408 = 6;
            a->mUnk_2404++;
            break;
        case 6:
            a->mUnk_2404 = a->mUnk_2404 + 1;
            a->mUnk_240c = a->mUnk_2004[a->mUnk_2404] << 4;
            a->mUnk_2404++;
            break;
        case 7:
            a->mUnk_2404 = a->mUnk_2404 + 1;
            a->mUnk_240c = a->mUnk_2004[a->mUnk_2404];
            a->mUnk_2404++;
            break;
        case 8:
        case 9:
        case 11:
            a->mUnk_2404 = a->mUnk_2404 + 1;
            a->mUnk_2404++;
            break;
        case 0xff01:
        case 0xff02:
        case 0xff03:
        case 0xff04:
        case 0xff05:
            a->mUnk_2404++;
            break;
        default:
            func_02097794(a->mUnk_0000, a->mUnk_2004[a->mUnk_2404]);
            if (a->mUnk_2429 != 0) {
                a->mUnk_240c = 0;
            } else {
                a->mUnk_240c = a->mUnk_240e;
            }
            a->mUnk_2404++;
            if (a->mUnk_240c == 0 || a->mUnk_2428 != 0 || a->mUnk_2429 != 0) {
                r6 = 1;
            }
            break;
    }
    return r6;
}

static inline s32 func_02096890_inline(Unk02001af4 *p) {
    if ((func_02001af8(p) & func_02001b84(p)) != 0) {
        return 1;
    }
    return 0;
}

static inline s32 func_02096890_inline_b(Unk02001af4 *p) {
    if ((func_02001af4(p) & func_02001b84(p)) != 0) {
        return 1;
    }
    return 0;
}

void func_02096890(UnkStruct_02096674 *a) {
    s32 t;
    s32 r1;
    if (func_02096c58(&a->mUnk_2440) != 0) {
        return;
    }
    if (a->mUnk_2423 != 8 && a->mUnk_2423 != 2) {
        t = func_02096890_inline(&data_020f1878->mUnk_1c);
    } else {
        t = func_02096890_inline(&data_020f1878->mUnk_38);
    }
    if (t != 0) {
        if (a->mUnk_2424 < 10) {
            a->mUnk_2424++;
        } else {
            a->mUnk_2428 = 1;
        }
    }
    if (a->mUnk_240c != 0 && a->mUnk_2428 == 0) {
        a->mUnk_240c = a->mUnk_240c - 1;
        return;
    }
    if (a->mUnk_2423 != 8 && a->mUnk_2423 != 2) {
        r1 = func_02096890_inline_b(&data_020f1878->mUnk_1c);
    } else {
        r1 = func_02096890_inline_b(&data_020f1878->mUnk_38);
    }
    switch (a->mUnk_2408) {
        case 1:
            func_02096df4(data_020f4744, a->mUnk_0000);
            func_0209782c(a->mUnk_0000, a->mUnk_2421, a->mUnk_2422);
            ((UnkStruct_020b7ac8 *) &a->mUnk_2430)->func_v2(31);
            a->mUnk_2408 = 2;
            break;
        case 3:
            if (r1 != 0) {
                func_02096d18(data_020f4744);
                ((UnkStruct_020b7ac8 *) &a->mUnk_2430)->func_v2(34);
                func_020a5ce0(data_020f4fb8, 0);
                a->mUnk_2424 = 0;
                a->mUnk_2428 = 0;
                a->mUnk_2408 = 2;
            }
            break;
        case 4:
            if (r1 != 0) {
                a->mUnk_2408 = 5;
            }
            break;
        case 5:
            if ((r1 & 0x100) != 0) {
                a->mUnk_2408 = 7;
            }
            break;
        case 7:
            func_02096c60(&a->mUnk_2440);
            func_020977d0(a->mUnk_0000);
            a->mUnk_2408 = 8;
            break;
        case 8:
            func_02096dbc(data_020f4744, a->mUnk_0000);
            ((UnkStruct_020b7ac8 *) &a->mUnk_2430)->func_v2(32);
            a->mUnk_2408 = 0;
            break;
        case 2:
            if (func_02097738(a->mUnk_0000) != 0) {
                func_0209774c(a->mUnk_0000);
            } else {
                while (func_02096674(a) != 0) {
                }
            }
            break;
    }
}

void func_02096a98(UnkStruct_02096674 *a) {
    a->mUnk_242c = 0;
    func_02097708(a->mUnk_0000, 1, 2, 15);
}

void func_02096ab8(UnkStruct_02096674 *a) {
    u8 r1;
    switch (a->mUnk_242c) {
        case 1:
            r1 = 5;
            break;
        case 2:
            r1 = 3;
            break;
        case 3:
            r1 = 7;
            break;
        default:
            r1 = 1;
            break;
    }
    func_02097708(a->mUnk_0000, r1, r1 + 1, 15);
}
