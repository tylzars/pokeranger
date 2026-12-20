#include "main/code_0204f568.h"
#include "main/code_02003260.h"
#include "main/code_02016f20.h"
#include "main/code_0201dba4.h"
#include "main/code_020075cc.h"
#include "main/code_02058918.h"
#include "main/code_020346f0.h"
#include "main/code_020194b0.h"
#include "main/code_020147d4.h"
#include "main/code_0204efa8.h"
#include "main/code_02059db8.h"
#include "main/code_02092d04.h"
#include "main/code_02096248.h"
#include "main/code_0209b1a4.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"

#pragma thumb off

s32 func_0204f568(s32 a) {
    Unk020f18ac *g = data_020f18ac;
    u16 t = g->mUnk_56ec[g->mUnk_56e6[a]].mUnk_9ee;
    return func_020178c4(&g->mUnk_60dc[a]) - t;
}

void func_0204f5b4(UnkStruct_020519cc *a) {
    Unk02003260P *p = a->mUnk_1a68;
    if (p != 0) {
        func_0201e578(&data_020f18c8->mUnk_08, p->mUnk_28);
    }
}

s32 func_0204f5ec(Unk02040018E *a, Unk02003260A *b) {
    if (b->vfunc_08() != 5) {
        return 0;
    }
    if (a->mUnk_1a74 == 0) {
        return 0;
    }
    Unk02003260R *p = a->mUnk_1a78;
    s32 i = 0;
    while (i < a->mUnk_1a74) {
        if (p->mUnk_06 != 0 || p->mUnk_08 != 0) {
            if (p->mUnk_06 == 0 || p->mUnk_06 == b->vfunc_10()) {
                if (p->mUnk_08 == 0 || p->mUnk_08 == b->mUnk_478) {
                    return p->mUnk_00;
                }
            }
        }
        i++;
        p++;
    }
    return 0;
}

void func_0204f6b0(UnkStruct_020519cc *a, s32 b) {
    if (a->mUnk_1a40.func_v6() != 0) {
        a->mUnk_1a40.func_v4(0);
    }
    s32 i = 0;
    while (data_020dd9cc[i].mUnk_00[0] != 0) {
        if (b == data_020dd9cc[i].mUnk_00[0]) {
            a->mUnk_1a3c = 1;
            u16 *s = data_020dd9e2[i].mUnk_00;
            u16 *d = (u16 *) a->mUnk_1a50;
            u32 k = 10;
            do {
                *d++ = *s++;
            } while (--k != 0);
            break;
        }
        i++;
    }
}

void func_0204f760(UnkStruct_020519cc *a, s32 b) {
    if (a->mUnk_1a40.func_v6() != 0) {
        a->mUnk_1a40.func_v4(0);
    }
    s32 i = 0;
    while (data_020dd9cc[i].mUnk_00[0] != 0) {
        if (b == data_020dd9cc[i].mUnk_00[0]) {
            a->mUnk_1a3c = 1;
            u16 *s = data_020dd9ce[i].mUnk_00;
            u16 *d = (u16 *) a->mUnk_1a50;
            u32 k = 10;
            do {
                *d++ = *s++;
            } while (--k != 0);
            break;
        }
        i++;
    }
}

s32 func_0204f810(Unk02040018E *a, s32 b) {
    return 0;
}

// non-matching: size: the pointer loaded at +0x78 stays in r2 and the strb uses it, with no second add and ldr of it; 8
// bytes smaller
void func_0204f818(UnkStruct_020519cc *a, Unk02003260A *b) {
    if (a->mUnk_1a38 != 0) {
        if (b->vfunc_08() == 3) {
            if (a->mUnk_19e4 != 0) {
                func_02058a00(a->mUnk_19e4, b, func_02058cf0(a->mUnk_19e4, b));
            }
            s32 c = b->vfunc_1c();
            s32 d = a->mUnk_1a38 != 0 ? a->mUnk_1a38[c] >> 1 : 0;
            s32 e = d + 1;
            if (e > 100) {
                e = 100;
            }
            a->mUnk_1a38[c] = e * 2 + 1;
        }
    }
}

void func_0204f8cc(Unk02040018E *a, s32 b) {
    UnkStruct_020555a8 *p = a->mUnk_19dc;
    if (p != 0) {
        Unk02096248F *c = a->mUnk_360 != 0 ? a->mUnk_360[b] : 0;
        if (c != 0) {
            func_0205407c(p, c);
        }
    }
}

void func_0204f90c(UnkStruct_020519cc *a, s32 b) {
    if (a->mUnk_19dc != 0) {
        func_020540ec(a->mUnk_19dc, b);
    }
}

void func_0204f930(Unk02040018E *a, s32 b, s32 c) {
    if (b != 0) {
        func_020075cc(&a->mUnk_1a7c[4], 0, 0, 0);
        func_020075cc(&a->mUnk_1a7c[4], 0, 30, c);
    } else {
        func_020075cc(&a->mUnk_1a7c[4], 0, 30, 0);
        func_020075cc(&a->mUnk_1a7c[4], 0, 0, c);
    }
}

void func_0204f9b8(UnkStruct_020519cc *a, s32 b, s32 c) {
    if (b != 0) {
        func_020075cc(&a->mUnk_1a7c[4], 0x7fff, 0, 0);
        func_020075cc(&a->mUnk_1a7c[4], 0x7fff, 30, c);
    } else {
        func_020075cc(&a->mUnk_1a7c[4], 0x7fff, 30, 0);
        func_020075cc(&a->mUnk_1a7c[4], 0x7fff, 0, c);
    }
}

void func_0204fa44(UnkStruct_020519cc *a, s32 b, s32 c) {
    if (b != 0) {
        if (a->func_02050bc4() != 0) {
            func_020075cc(&a->mUnk_1a7c[2], 0, 16, c);
        } else {
            func_020075cc(&a->mUnk_1a7c[2], 0x7fff, 16, c);
        }
    } else {
        func_020075cc(&a->mUnk_1a7c[2], 0x7fff, 0, c);
    }
    a->mUnk_1a2f = b;
    if (c == 0) {
        a->mUnk_1a30 = a->mUnk_1a2f;
    }
}

void func_0204fad4(UnkStruct_020519cc *a, s32 b, s32 c, s32 d) {
    if (d == 0xffff) {
        if (b != 0) {
            d = 0x5210;
        } else {
            d = 0x7fff;
        }
    }
    func_020075cc(&a->mUnk_1a7c[1], d, 31, c);
    a->mUnk_1a2e = b;
}

void func_0204fb34(UnkStruct_020519cc *a, s32 b, s32 c, s32 d) {
    if (d == 0xffff) {
        if (b != 0) {
            d = 0x2d08;
        } else {
            d = 0x7fff;
        }
    }
    func_020075cc(&a->mUnk_1a7c[0], d, 31, c);
    a->mUnk_1a2c = b;
    if (c == 0) {
        a->mUnk_1a2d = a->mUnk_1a2c;
    }
    if (b == 0) {
        func_0205fbe8(&a->mUnk_0374.mUnk_0408);
    }
}

void func_0204fbb4(UnkStruct_020519cc *a, Unk020519ccI *b) {
    if (b == 0) {
        return;
    }
    Unk020519ccI *p = b;
    while (p->mUnk_04 != 0) {
        p = p->mUnk_04;
    }
    if (a->mUnk_1ae4 != 0) {
        p->mUnk_04 = a->mUnk_1ae4;
        a->mUnk_1ae4->mUnk_00 = p;
    }
    a->mUnk_1ae4 = b;
    b->mUnk_00 = 0;
}
