#include "ov002/code_02108254.h"
#include "main/code_0204fef8.h"
#include "main/code_02017b9c.h"
#include "main/code_02015cb4.h"
#include "main/code_02047c6c.h"
#include "main/code_02017a30.h"
#include "main/code_02017b34.h"
#include "main/code_0200e164.h"
#include "main/code_02007bc4.h"
#include "main/code_0205f51c.h"
#include "main/code_020147d4.h"
#include "ov002/code_02108820.h"
#include "main/code_0204efa8.h"
#include "main/code_02001afc.h"

#pragma thumb on
static inline s32 func_ov002_02108254_inline(Unk0205f51cC *p) {
    if (p != 0) {
        if (p->mUnk_16 != 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

static inline s32 func_ov002_02108254_inlineB(Unk0205f51cC *p) {
    if (p != 0) {
        if (p->mUnk_15 != 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

// non-matching: size, frame: no store of the element address to [sp, #24] vs str r0, [sp, #24] and ldr r0, [sp, #24];
// b * 104 kept in r4 for the first call vs a second multiply into r6 from [sp, #8]; the loop from 1 reaches the
// element through r4 and r6 vs movs r6, #104 and adds r3, #85 in the loop; the slot at +0x30: [sp, #64] vs [sp, #68]; 8
// bytes smaller
s32 func_ov002_02108254(ModeField *a, s32 b, s32 c, Unk02040018E *d, s32 e, s32 f) {
    s32 i;
    s32 n;
    s32 r;
    s32 k;
    UnkStruct_02007bc4 *o;
    Unk02017a30 *g;
    r = 0;
    k = 0;
    n = data_020f18ac->mUnk_60dc[b].mUnk_20;
    if (d->mUnk_1a2b != 0) {
        k = 1;
    }
    Vec3 v = func_02050244(d, c);
    g = &data_020f18ac->mUnk_60dc[b];
    func_02017bdc(g, &v, func_020501e4(d, c));
    func_0201665c(&data_020f18ac->mUnk_60dc[b]);
    func_02047c6c(data_020f44bc, b, d, k);
    if (func_ov002_02108254_inline(d->mUnk_1a68) != 0 || func_ov002_02108254_inlineB(d->mUnk_1a68) != 0) {
        for (i = 0; i < n; i++) {
            if (func_02017a5c(&data_020f18ac->mUnk_60dc[b], i) != 0) {
                o = func_02017b74(&data_020f18ac->mUnk_60dc[b], i);
                if (o != 0) {
                    o->vfunc_cc();
                }
            }
        }
    }
    i = 1;
    if (i < n) {
        do {
            if (data_020f18ac->mUnk_60dc[b].mUnk_24[i].mUnk_31 != 0) {
                r = 1;
            }
            i++;
        } while (i < n);
    }
    if (f != 0) {
        if (((Unk02108254A *) c)->mUnk_0e == 1) {
            func_02015b70(&data_020f18ac->mUnk_60dc[b], 0);
            r = 1;
            for (i = 0; i < n; i++) {
                o = func_02017b74(&data_020f18ac->mUnk_60dc[b], i);
                if (o != 0) {
                    if (o->vfunc_08() == 1) {
                        func_0200ee64(o, 0, 0);
                    } else if (o->vfunc_08() != 2) {
                        o->vfunc_08();
                    }
                }
            }
        } else if (((Unk02108254A *) c)->mUnk_0e == 2) {
            func_02015b70(&data_020f18ac->mUnk_60dc[b], 0);
            r = 1;
            for (i = 0; i < n; i++) {
                o = func_02017b74(&data_020f18ac->mUnk_60dc[b], i);
                if (o != 0) {
                    if (o->vfunc_08() == 1) {
                        func_0200ee64(o, 18, 200);
                    } else if (o->vfunc_08() != 2) {
                        o->vfunc_08();
                    }
                }
            }
        } else if (((Unk02108254A *) c)->mUnk_0a == 100 || e == 1) {
            func_02015b70(&data_020f18ac->mUnk_60dc[b], 0);
            r = 1;
            for (i = 0; i < n; i++) {
                o = func_02017b74(&data_020f18ac->mUnk_60dc[b], i);
                if (o != 0) {
                    v = *o->vfunc_130();
                    if (o->vfunc_08() == 1 || o->vfunc_08() == 2) {
                        v.y += (i * 40 + 92) << 9;
                        func_02017c34(&data_020f18ac->mUnk_60dc[b].mUnk_24[i], &v);
                        o->vfunc_128(&v);
                        o->vfunc_3c(44);
                    } else {
                        o->vfunc_08();
                    }
                }
            }
        } else if (((Unk02108254A *) c)->mUnk_0a == 101) {
            func_02015b70(&data_020f18ac->mUnk_60dc[b], 0);
            r = 1;
            for (i = 0; i < n; i++) {
                o = func_02017b74(&data_020f18ac->mUnk_60dc[b], i);
                if (o != 0) {
                    v = *o->vfunc_130();
                    if (o->vfunc_08() == 1 || o->vfunc_08() == 2) {
                        v.y += (i * 40 + 92) << 9;
                        o->vfunc_128(&v);
                        o->vfunc_3c(42);
                    } else {
                        o->vfunc_08();
                    }
                }
            }
        } else if (((Unk02108254A *) c)->mUnk_0a == 102) {
            func_02015b70(&data_020f18ac->mUnk_60dc[b], 0);
            r = 1;
            for (i = 0; i < n; i++) {
                o = func_02017b74(&data_020f18ac->mUnk_60dc[b], i);
                if (o != 0) {
                    if (o->vfunc_08() == 1) {
                        o->vfunc_3c(55);
                    } else if (o->vfunc_08() != 2) {
                        o->vfunc_08();
                    }
                }
            }
        } else if (((Unk02108254A *) c)->mUnk_0a == 103) {
            func_02015b70(&data_020f18ac->mUnk_60dc[b], 0);
            r = 1;
            for (i = 0; i < n; i++) {
                o = func_02017b74(&data_020f18ac->mUnk_60dc[b], i);
                if (o != 0) {
                    if (o->vfunc_08() == 1) {
                        o->vfunc_3c(57);
                    } else if (o->vfunc_08() != 2) {
                        o->vfunc_08();
                    }
                }
            }
        } else if (((Unk02108254A *) c)->mUnk_0a == 104) {
            for (i = 0; i < n; i++) {
                o = func_02017b74(&data_020f18ac->mUnk_60dc[b], i);
                if (o != 0) {
                    if (o->vfunc_08() == 1) {
                        o->vfunc_3c(58);
                    } else if (o->vfunc_08() != 2) {
                        o->vfunc_08();
                    }
                }
            }
        } else if (((Unk02108254A *) c)->mUnk_0b != 8) {
            func_02015b70(&data_020f18ac->mUnk_60dc[b], 0);
            r = 1;
            for (i = 0; i < n; i++) {
                o = func_02017b74(&data_020f18ac->mUnk_60dc[b], i);
                if (o != 0) {
                    if (o->vfunc_08() == 1) {
                        o->vfunc_3c(53);
                    } else if (o->vfunc_08() != 2) {
                        o->vfunc_08();
                    }
                }
            }
        } else {
            f = 0;
            if (func_02016ed4(&data_020f18ac->mUnk_60dc[b]) == 3) {
                if (func_ov002_02108254_inlineB(d->mUnk_1a68) == 0) {
                    f = 1;
                    func_ov002_02108994(b, v, 1, 1);
                }
            }
        }
    }
    if (((Unk02108254A *) c)->mUnk_0f != 0 && d->mUnk_1ae0 != 0) {
        d->mUnk_1ae0->func_v26();
    }
    if (f == 0) {
        for (i = 0; i < n; i++) {
            o = func_02017b74(&data_020f18ac->mUnk_60dc[b], i);
            if (o != 0) {
                if (o->vfunc_08() == 1 || o->vfunc_08() == 2) {
                    o->vfunc_3c(52);
                }
            }
        }
    }
    if (r == 0 && d->mUnk_1a2b != 0) {
        func_02015b70(&data_020f18ac->mUnk_60dc[b], 0);
        r = 1;
    }
    return r;
}
#pragma thumb off
