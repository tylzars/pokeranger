#include "main/code_0209f1a8.h"
#include "main/code_02003260.h"
#include "main/code_02002708.h"
#include "main/code_02002770.h"
#include "main/code_02099b80.h"
#include "main/code_0209a000.h"
#include "main/code_020346f0.h"
#include "main/code_02002e6c.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02007bc4.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"
#include "main/code_0209abc0.h"

#pragma thumb on

s32 func_0209f1a8(UnkStruct_020a2fb4 *a) {
    s32 r2 = a->mUnk_34[a->mUnk_28--];
    s32 r4 = a->mUnk_34[a->mUnk_28--];
    s32 r1 = a->mUnk_34[a->mUnk_28--];
    switch (r2) {
        case 0: {
            s32 x = func_0200345c(data_020f1884, r1);
            if (x != -1) {
                Unk02003260A *p = func_02003758(data_020f1884, x);
                if (p != 0) {
                    p->vfunc_c0(r4);
                }
            }
            break;
        }
        case 1: {
            Unk02003260A *p = func_02003758(data_020f1884, r1);
            if (p != 0) {
                if (p->vfunc_08() == 5) {
                    p->vfunc_c0(r4);
                }
            }
            break;
        }
        case 2: {
            Unk02003260A *p = func_02003758(data_020f1884, r1);
            if (p != 0) {
                p->mUnk_46c = r4;
            }
            break;
        }
        case 3: {
            Unk02003260A *p = func_02003758(data_020f1884, r1);
            if (p != 0) {
                func_02002708(data_020f1884, (Unk02002708 *) p);
            }
            break;
        }
        case 4: {
            Unk02003260A *p = func_02003758(data_020f1884, r1);
            if (p != 0) {
                func_02002770(data_020f1884, (Unk02002708 *) p, 0x8000);
            }
            break;
        }
        case 5: {
            Unk02003260A *p = func_02003758(data_020f1884, r1);
            if (p != 0) {
                func_02002770(data_020f1884, (Unk02002708 *) p, r4);
            }
            break;
        }
    }
    return 3;
}

s32 func_0209f2ac(UnkStruct_020a2fb4 *a) {
    a->mUnk_194 = a->mUnk_34[a->mUnk_28--];
    return 3;
}

// non-matching: size: 0x18 bytes smaller; the address of the word at +0x28 is formed after its first load, and every
// later pop reads that word directly at +0x28 while the decrement goes through the address register
s32 func_0209f2c4(UnkStruct_020a2fb4 *a) {
    s32 t = a->mUnk_34[a->mUnk_28--];
    s32 *v1 = &a->mUnk_28;
    switch (t) {
        case 0: {
            s32 v = func_0209ba74((UnkStruct_020a2fb4 *) data_020f475c, a->mUnk_34[(*v1)--]);
            a->mUnk_34[++a->mUnk_28] = v;
            break;
        }
        case 1: {
            s32 x = a->mUnk_34[(*v1)--];
            s32 y = a->mUnk_34[(*v1)--];
            func_0209b7a8((UnkStruct_020a2fb4 *) data_020f475c, a->mUnk_160, y, x);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 2:
            data_020f475c->mUnk_454 |= a->mUnk_34[(*v1)--];
            ++*v1;
            a->mUnk_34[a->mUnk_28] = 0;
            break;
        case 3: {
            s32 v = func_0209ba30((UnkStruct_020a2fb4 *) data_020f475c, a->mUnk_34[(*v1)--]);
            a->mUnk_34[++a->mUnk_28] = v;
            break;
        }
        case 4: {
            s32 x = a->mUnk_34[(*v1)--];
            data_020f475c->mUnk_458 = x;
            ++*v1;
            a->mUnk_34[a->mUnk_28] = 0;
            break;
        }
        case 5: {
            Unk02003260A *p = func_02003758(data_020f1884, a->mUnk_34[(*v1)--]);
            if (p != 0) {
                data_020f475c->mUnk_460 = p->vfunc_30();
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 6: {
            s32 x = a->mUnk_34[(*v1)--];
            data_020f475c->mUnk_464 = x;
            ++*v1;
            a->mUnk_34[a->mUnk_28] = 0;
            break;
        }
        case 7: {
            s32 x = a->mUnk_34[(*v1)--];
            data_020f475c->mUnk_468 = x;
            ++*v1;
            a->mUnk_34[a->mUnk_28] = 0;
            break;
        }
        case 8: {
            s32 x = a->mUnk_34[(*v1)--];
            data_020f18c8->vfunc_75(a->mUnk_160, x);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 9: {
            s32 x = a->mUnk_34[(*v1)--];
            data_020f475c->mUnk_45c = x;
            ++*v1;
            a->mUnk_34[a->mUnk_28] = 0;
            break;
        }
    }
    return 3;
}

// non-matching: regs, sched: in the two counting loops the counter is r3 and the bound r5, here r2 and r5 (and the
// counter init follows the bound load in one); 7 words differ
s32 func_0209f4f0(UnkStruct_020a2fb4 *a) {
    s32 r5 = a->mUnk_34[a->mUnk_28--];
    Unk020346f0H *p = data_020f18c8->vfunc_54(0);
    s32 r0 = 0;
    switch (r5) {
        case 0:
            r0 = p->mUnk_06;
            break;
        case 1:
            r0 = p->mUnk_08;
            break;
        case 2:
            r0 = p->mUnk_0a;
            break;
        case 3: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 i = 0;
            s32 n = p->mUnk_06;
            for (; i < n; i++) {
                if (x == p->mUnk_10[i].mUnk_00) {
                    r0++;
                }
            }
            break;
        }
        case 4: {
            s32 n = p->mUnk_06;
            s32 i = 0;
            for (; i < n; i++) {
                if (p->mUnk_10[i].mUnk_04 != 0) {
                    r0++;
                }
            }
            break;
        }
        case 5: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 n = p->mUnk_06;
            s32 i = 0;
            for (; i < n; i++) {
                if (p->mUnk_10[i].mUnk_04 != 0) {
                    if (x == p->mUnk_10[i].mUnk_00) {
                        r0++;
                    }
                }
            }
            break;
        }
        case 6:
            r0 = p->mUnk_0c;
            break;
    }
    a->mUnk_34[++a->mUnk_28] = r0;
    return 3;
}

// non-matching: size: 4 bytes smaller; the address of the word at +0x28 is formed with adds r0, #40 instead of adds r1,
// r4, #0; adds r1, #40, and the following instructions use r1 where r0 is used
s32 func_0209f5d4(UnkStruct_020a2fb4 *a) {
    s32 t = a->mUnk_34[a->mUnk_28--];
    s32 *v1 = &a->mUnk_28;
    switch (t) {
        case 0: {
            s32 x = a->mUnk_34[(*v1)--];
            s32 y = a->mUnk_34[(*v1)--];
            s32 v = x != 0 ? 1 : 0;
            data_020f18c8->vfunc_70(a->mUnk_160, a->mUnk_34[(*v1)--], y, v);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 1: {
            s32 v = data_020f18c8->vfunc_71(a->mUnk_160) != 0 ? 1 : 0;
            a->mUnk_34[++a->mUnk_28] = v;
            break;
        }
        case 2: {
            s32 x = a->mUnk_34[(*v1)--];
            s32 y = a->mUnk_34[(*v1)--];
            data_020f18c8->vfunc_72(a->mUnk_160, a->mUnk_34[(*v1)--], x);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 3: {
            s32 v = data_020f18c8->vfunc_73(a->mUnk_160) != 0 ? 1 : 0;
            a->mUnk_34[++a->mUnk_28] = v;
            break;
        }
    }
    return 3;
}

s32 func_0209f708(UnkStruct_020a2fb4 *a, s32 b) {
    s32 r7 = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    s32 z = a->mUnk_34[a->mUnk_28--];
    s32 r6 = a->mUnk_34[a->mUnk_28--];
    if (b == 0) {
        Unk02003260A *p = func_02003758(data_020f1884, r6);
        if (p != 0) {
            p->mUnk_418 &= 0xfffffc1f;
            p->mUnk_418 |= 0x100;
            UnkStruct_0209a610 *r4 = a->mUnk_190;
            if (r4 != 0) {
                delete r4;
            }
            if (r7 != 0) {
                a->mUnk_190 = func_0209ac60(1, r6, z);
            } else {
                a->mUnk_190 = func_0209ac60(1, r6, y);
            }
            if ((a->mUnk_198 | a->mUnk_19c) != 0) {
                func_02099b80(a->mUnk_190, a->mUnk_19c, a->mUnk_198);
                a->mUnk_198 = 0;
                a->mUnk_19c = 0;
            }
            if (a->mUnk_194 == 0) {
                UnkStruct_0209a610 *t = a->mUnk_190;
                t->mUnk_51 = 2;
                t->mUnk_52 = 1;
            }
        }
        return 1;
    }
    u8 v = a->mUnk_190->mUnk_4d;
    if ((v & 2) <= 0 && (v & 8) <= 0) {
        return 1;
    }
    return 3;
}

s32 func_0209f828(UnkStruct_020a2fb4 *a) {
    s32 r5 = a->mUnk_34[a->mUnk_28--];
    Unk02003260A *p = func_02003758(data_020f1884, a->mUnk_34[a->mUnk_28--]);
    Unk02003260A *q = func_02003758(data_020f1884, r5);
    if (p != 0 && q != 0) {
        p->vfunc_4c((s32) q, 0);
        p->vfunc_58();
    }
    return 3;
}

#pragma thumb off
