#include "main/code_02046518.h"
#include "main/code_02007bc4.h"
#include "main/code_02013eb4.h"
#include "main/code_02045000.h"
#include "main/code_02017b34.h"
#include "main/code_020b4d5c.h"
#include "main/unk_020dd000.h"
#include "main/code_02002e6c.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_02045a44.h"
#include "main/code_020147d4.h"
#include "main/code_02046e3c.h"
#include "main/code_02001afc.h"

#pragma thumb off

UnkStruct_02045bc0::UnkStruct_02045bc0() : mUnk_04(0) {
    s32 i;
    data_020f44b4 = (Unk02045a44A *) this;
    mUnk_08[0].mUnk_00 = 0;
    mUnk_08[0].mUnk_01 = 1;
    mUnk_08[0].mUnk_05 = 1;
    mUnk_08[0].mUnk_04 = 0;
    mUnk_08[0].mUnk_02 = 0;
    mUnk_08[0].mUnk_03 = 0;
    mUnk_08[0].mUnk_10 = 6;
    for (i = 0; i < 7; i++) {
        mUnk_08[0].mUnk_06[i] = 1;
    }
    vfunc_11(0, mUnk_08[0].mUnk_04 == 0);
}

UnkStruct_02046c30::UnkStruct_02046c30() {
    mUnk_14 = 0;
    mUnk_15 = 0;
    mUnk_16 = 0;
    func_020b4d5c(mUnk_18);
    Vec3 v = {0, 0, 0};
    mUnk_68 = v;
    Vec3 *t = &mUnk_68;
    mUnk_5c = *t;
    Vec4 w = data_020dd95c;
    mUnk_58 = 2;
    mUnk_48 = w.x;
    mUnk_4c = w.y;
    mUnk_50 = w.z;
    mUnk_54 = w.wComponent;
    mUnk_78 = 0;
}

UnkStruct_02045bc0::~UnkStruct_02045bc0() {
    data_020f44b4 = 0;
}

UnkStruct_02046c30::~UnkStruct_02046c30() {}

// non-matching: regs: the second compare of the priority test is cmp fp, r2 vs cmp r2, fp; 1 words differ (first
// +0x1ec)
Unk02003260A *func_020468f0(UnkStruct_02045bc0 *a, Unk020346f0D *b, s32 c, s32 d, u8 e, u8 f) {
    UnkStruct_02046e18 *v1[16];
    UnkStruct_02046e18 *q;
    s32 i;
    s32 n;
    UnkStruct_02046e18 *p;
    s32 m;
    s32 j;
    s32 v2;
    s32 k;
    for (i = 0; i < data_020f18ac->mUnk_56e2; i++) {
        if (d == (data_020f18ac->mUnk_56e6 + 1)[i]) {
            goto found;
        }
    }
    i = 1;
found:
    for (p = a->mUnk_04, n = 0; p != 0; p = p->mUnk_04) {
        if ((p->mUnk_0c & 2) > 0) {
            if (func_02045a9c(a, d, p->mUnk_14)) {
                if (e != 0) {
                    if ((p->mUnk_0c & 4) <= 0) {
                        continue;
                    }
                    goto add;
                }
                if (f != 0 && (p->mUnk_0c & 8) <= 0) {
                    continue;
                }
                if (p->mUnk_10 == 0) {
                    if ((p->mUnk_18 - b->mUnk_00) * (p->mUnk_18 - b->mUnk_00) +
                            (p->mUnk_1c - b->mUnk_04) * (p->mUnk_1c - b->mUnk_04) >
                        *(s32 *) &p->mUnk_24 * *(s32 *) &p->mUnk_24) {
                        continue;
                    }
                    goto add;
                } else if (p->mUnk_10 == 1) {
                    s32 v3 = p->mUnk_18 - b->mUnk_00;
                    s32 v4 = p->mUnk_1c - b->mUnk_04;
                    if (v3 < 0) {
                        v3 = -v3;
                    }
                    if (v3 > p->mUnk_24) {
                        continue;
                    }
                    if (v4 < 0) {
                        v4 = -v4;
                    }
                    if (v4 > p->mUnk_26) {
                        continue;
                    }
                    goto add;
                } else if (p->mUnk_10 == 2) {
                    if (p->func_v4(b->mUnk_00, b->mUnk_04)) {
                        goto add;
                    }
                }
                continue;
            add:
                v1[n++] = p;
                if (n == 16) {
                    break;
                }
            }
        }
    }
    if (n > 0) {
        for (m = n; m > 0;) {
            v2 = -1;
            for (j = 0; j < n; j++) {
                q = v1[j];
                if (q != 0) {
                    if (v2 == -1 || v1[v2]->mUnk_14 > (k = q->mUnk_14) ||
                        (v1[v2]->mUnk_14 == k && v1[v2]->mUnk_20 < q->mUnk_20)) {
                        v2 = j;
                    }
                }
            }
            if (v2 == -1) {
                break;
            }
            q = v1[v2];
            if (q->func_v70(i, c)) {
                return (Unk02003260A *) q;
            }
            v1[v2] = 0;
            m--;
        }
    }
    return 0;
}

static inline s32 func_02046638_inline(s32 r) {
    if (r >= 0) {
        return data_020df688[((((r << 16) / 0x6488) & 0xffff) >> 4) << 1];
    }
    return -data_020df688[((((-r << 16) / 0x6488) & 0xffff) >> 4) << 1];
}

// non-matching: size, frame: the two-word locals t and u kept in registers, frame 16 vs 32 with stores to sp+0, +4, +8
// and +12 and a reload of the word at sp+4 for the store through the second argument; size 0x2a4 vs 0x2b8, 77 words
// apart
int func_02046638(s32 a, Unk020346f0D *b, s32 c) {
    UnkStruct_02007bc4 *p = func_02017b74(&data_020f18ac->mUnk_60dc[a], 0);
    Unk02040018E *q;
    s32 d;
    s32 r;
    s32 s;
    if (p == 0) {
        return 0;
    }
    if (p->vfunc_08() != 1) {
        return 0;
    }
    if (p->mUnk_464 != 0) {
        return 0;
    }
    q = p->mUnk_2f8;
    if (q == 0) {
        return 0;
    }
    d = p->vfunc_138();
    if (d < 0) {
        d += 0x6488;
    }
    if (d < 0x648) {
        r = 0;
    } else if (d < 0x12d9) {
        r = 0xc91;
    } else if (d < 0x1f6a) {
        r = 0x1922;
    } else if (d < 0x2bfb) {
        r = 0x25b3;
    } else if (d < 0x388c) {
        r = 0x3244;
    } else if (d < 0x451d) {
        r = 0x3ed5;
    } else if (d < 0x51ae) {
        r = 0x4b66;
    } else if (d < 0x5e3f) {
        r = 0x57f7;
    } else {
        r = 0;
    }
    Vec3 w = *p->vfunc_130();
    s = -func_02046638_inline(r);
    w.x += (c * s) >> 12;
    if (r < 0) {
        r = -r;
    }
    w.z += (c * -data_020df688[(((((r << 16) / 0x6488) & 0xffff) >> 4) << 1) + 1]) >> 12;
    Unk020346f0D t;
    Unk020346f0D u;
    t.mUnk_00 = ((w.x - q->mUnk_1a10.x - q->mUnk_19ec.x) >> 9) + 128;
    t.mUnk_04 = (((w.z - q->mUnk_1a10.z - q->mUnk_19ec.z) >> 9) - ((w.y - q->mUnk_1a10.y - q->mUnk_19ec.y) >> 9)) + 96;
    u = t;
    *b = u;
    b->mUnk_04 -= 12;
    return 1;
}

int func_020465b4(UnkStruct_02045bc0 *a, s32 b) {
    Unk020f18ac *g = data_020f18ac;
    UnkStruct_02007bc4 *p;
    s32 i;
    for (i = 0; i < g->mUnk_56e2; i++) {
        if (b == (g->mUnk_56e6 + 1)[i]) {
            goto found;
        }
    }
    i = 1;
found:
    p = func_02017b34(&g->mUnk_60dc[i]);
    if (p != 0) {
        if (func_02014038(p) != 0) {
            return 1;
        }
    }
    return 0;
}

int func_02046518(UnkStruct_02045bc0 *a, s32 b) {
    Unk020f18ac *g;
    UnkStruct_02007bc4 *p;
    s32 i;
    if (a->mUnk_08[b].mUnk_02 != 0) {
        return 0;
    }
    g = data_020f18ac;
    for (i = 0; i < g->mUnk_56e2; i++) {
        if (b == (g->mUnk_56e6 + 1)[i]) {
            goto found;
        }
    }
    i = 1;
found:
    p = func_02017b34(&g->mUnk_60dc[i]);
    if (p != 0) {
        if (func_02013fdc(p) != 0) {
            return 1;
        }
    }
    return 0;
}
