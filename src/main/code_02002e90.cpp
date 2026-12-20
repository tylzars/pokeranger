#include "main/code_02002e90.h"
#include "main/code_0202d20c.h"
#include "main/code_0204fef8.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_02007bc4.h"
#include "main/code_020af688.h"
#include "main/code_02006e80.h"
#include "main/code_02058918.h"

#pragma thumb on

// non-matching: regs: b is in r4 instead of r7; the first loop pointer is in r6 instead of r4 and its counter in r7
// instead of r6; the second loop index is in r6 instead of r4 and its pointer in r7 instead of r6
s32 func_02003128(UnkStruct_02003b30 *a, u32 b) {
    Unk02003260G *p;
    u32 i;
    Unk02003260A *q;
    u32 j;
    Unk02003260A *r;

    if (b >= 0x4000) {
        b = (u16) b;
        p = a->mUnk_10;
        for (i = 0; i < a->mUnk_04; i++, p++) {
            if (func_02007818(p) != 0) {
                if (func_020077fc(p) == 3 || func_020077fc(p) == 4) {
                    if (b == func_020077e0(p)) {
                        return i;
                    }
                }
            }
        }
        q = a->mUnk_08;
        for (j = 0; j < a->mUnk_04; j++) {
            r = &q[j];
            if (r->mUnk_04 != 0) {
                if (r->vfunc_08() == 3 || r->vfunc_08() == 4) {
                    if (b == r->mUnk_478) {
                        return func_02003810(a, (s32) r);
                    }
                }
            }
        }
    } else {
        p = a->mUnk_10;
        for (i = 0; i < a->mUnk_04; i++, p++) {
            if (func_02007818(p) != 0) {
                if (func_020077fc(p) == 3 || func_020077fc(p) == 4) {
                    if (b == func_020077ec(p)) {
                        return i;
                    }
                }
            }
        }
        q = a->mUnk_08;
        for (j = 0; j < a->mUnk_04; j++) {
            r = &q[j];
            if (r->mUnk_04 != 0) {
                if (r->vfunc_08() == 3 || r->vfunc_08() == 4) {
                    if (b == r->vfunc_10()) {
                        return func_02003810(a, (s32) r);
                    }
                }
            }
        }
    }
    return -1;
}

static inline Unk02003260C *func_0200305c_inline(Vec3 *c) {
    Unk02003260F *m;
    Unk02003260C **v1;
    s32 i;

    m = data_020f44bc;
    for (i = 0; i < 4; i++) {
        u8 *q = (u8 *) m + i * 4;
        v1 = (Unk02003260C **) (q + 0x6f1c);
        if (*(Unk02003260C **) (q + 0x6f1c) != 0) {
            if ((*(Unk02003260C **) (q + 0x6f1c))->vfunc_34(c) != 0) {
                return *v1;
            }
        }
    }
    return 0;
}

s32 func_0200305c(UnkStruct_02003b30 *a, u32 b, Vec3 *c) {
    Unk02003260C *o;
    Unk02040018S s;
    u16 h;
    Unk02003260A *r;

    o = func_0200305c_inline(c);
    if (o != 0) {
        h = 0;
        if (b >= 0x4000) {
            h = (u16) b;
            b = func_0204ff5c(o, b);
        }
        if (b != 0) {
            s.mUnk_00 = b;
            s.mUnk_04 = 0;
            s.mUnk_08 = 0;
            s.mUnk_0c = *c;
            s.mUnk_18 = 0;
            s.mUnk_1c = 0;
            s.mUnk_20 = 1;
            s.mUnk_24 = 0;
            s.mUnk_26 = -1;
            s.mUnk_28 = 1;
            s.mUnk_2c = 0;
            s.mUnk_2a = 0;
            r = func_020038b0(data_020f1884);
            if (r != 0) {
                r = func_0202d20c(r, &s, (Unk02040018E *) o);
            }
            if (h != 0) {
                r->mUnk_478 = h;
            }
            return func_02003810(a, (s32) r);
        }
    }
    return -1;
}

static inline Unk02003260C *func_02002fa4_inline(Vec3 *c) {
    Unk02003260F *m;
    Unk02003260C **v1;
    s32 i;

    m = data_020f44bc;
    for (i = 0; i < 4; i++) {
        u8 *q = (u8 *) m + i * 4;
        v1 = (Unk02003260C **) (q + 0x6f1c);
        if (*(Unk02003260C **) (q + 0x6f1c) != 0) {
            if ((*(Unk02003260C **) (q + 0x6f1c))->vfunc_34(c) != 0) {
                return *v1;
            }
        }
    }
    return 0;
}

s32 func_02002fa4(UnkStruct_02003b30 *a, u32 b, Vec3 *c) {
    Unk02003260C *o;
    Unk02040018R s;
    u16 h;
    Unk02003260A *t;
    Unk02040018G *r;

    o = func_02002fa4_inline(c);
    if (o != 0) {
        h = 0;
        if (b >= 0x4000) {
            h = (u16) b;
            b = func_0204ff5c(o, b);
        }
        if (b != 0) {
            s.mUnk_00 = b;
            s.mUnk_04 = c->x;
            s.mUnk_08 = c->y;
            s.mUnk_0c = c->z;
            s.mUnk_10 = 0;
            s.mUnk_12 = -1;
            t = func_020038b0(data_020f1884);
            r = (Unk02040018G *) t;
            if (t != 0) {
                r = func_02094888(t, &s, (Unk02040018E *) o);
            }
            if (h != 0) {
                r->mUnk_478 = h;
            }
            return func_02003810(a, (s32) r);
        }
    }
    return -1;
}

s32 func_02002f4c(Unk02003260C *a, Vec3 *b) {
    Vec3 v = *b;
    v.x -= a->mUnk_19ec.x;
    v.z -= a->mUnk_19ec.z;
    if (v.x >= 0 && v.x <= a->mUnk_19f8.x && v.z >= 0 && v.z <= a->mUnk_19f8.z) {
        return 1;
    }
    return 0;
}

static inline Unk02003260C *func_02002e90_inline(Vec3 *c) {
    Unk02003260F *m;
    Unk02003260C **v1;
    s32 i;

    m = data_020f44bc;
    for (i = 0; i < 4; i++) {
        u8 *q = (u8 *) m + i * 4;
        v1 = (Unk02003260C **) (q + 0x6f1c);
        if (*(Unk02003260C **) (q + 0x6f1c) != 0) {
            if ((*(Unk02003260C **) (q + 0x6f1c))->vfunc_34(c) != 0) {
                return *v1;
            }
        }
    }
    return 0;
}

s32 func_02002e90(UnkStruct_02003b30 *a, u32 b, Vec3 *c) {
    Unk02003260C *o;
    Unk02040018R s;
    u16 h;
    Unk02003260A *r;

    o = func_02002e90_inline(c);
    if (o != 0) {
        h = 0;
        if (b >= 0x4000) {
            h = (u16) b;
            b = func_0204ff5c(o, b);
        }
        if (b != 0) {
            s.mUnk_00 = b;
            s.mUnk_04 = c->x;
            s.mUnk_08 = c->y;
            s.mUnk_0c = c->z;
            s.mUnk_10 = 0;
            s.mUnk_12 = -1;
            r = (Unk02003260A *) new (func_020038b0(data_020f1884)) UnkStruct_020b0264(&s, o, 0);
            if (h != 0) {
                r->mUnk_478 = h;
            }
            return func_02003810(a, (s32) r);
        }
    }
    return -1;
}
