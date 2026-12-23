#include "main/code_02002e90.h"
#include "main/code_02092d04.h"
#include "main/code_0202cb30.h"
#include "main/code_0202c42c.h"
#include "main/code_02047210.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_02007bc4.h"
#include "main/code_020af688.h"
#include "main/code_02006e80.h"
#include "main/code_02058828.h"

#pragma thumb on

s32 func_02003128(CharacterMgr *a, u32 b) {
    CharacterHandle *p;
    u32 i;
    Unk02003260A *q;
    u32 j;
    u32 c;
    Unk02003260A *r;

    if (b >= 0x4000) {
        c = (u16) b;
        p = a->mUnk_10;
        for (i = 0; i < a->mUnk_04; i++, p++) {
            if (IsCharacterHandleValid(p) != 0) {
                if (GetCharacterHandleKind(p) == 3 || GetCharacterHandleKind(p) == 4) {
                    if (c == GetCharacterHandleCharacterId(p)) {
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
                    if (c == r->mUnk_478) {
                        return FindOrAddCharacterHandle(a, r);
                    }
                }
            }
        }
    } else {
        p = a->mUnk_10;
        for (i = 0; i < a->mUnk_04; i++, p++) {
            if (IsCharacterHandleValid(p) != 0) {
                if (GetCharacterHandleKind(p) == 3 || GetCharacterHandleKind(p) == 4) {
                    if (b == GetCharacterHandleTypeId(p)) {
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
                        return FindOrAddCharacterHandle(a, r);
                    }
                }
            }
        }
    }
    return -1;
}

static inline Map *func_0200305c_inline(Vec3 *c) {
    MapMgr *m;
    s32 i;

    m = gMapMgr;
    for (i = 0; i < 4; i++) {
        if (m->mUnk_6f1c[i] != 0) {
            if (m->mUnk_6f1c[i]->vfunc_13(c) != 0) {
                return m->mUnk_6f1c[i];
            }
        }
    }
    return 0;
}

s32 func_0200305c(CharacterMgr *a, u32 b, Vec3 *c) {
    Map *o;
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
            r = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&s, o);
            if (h != 0) {
                r->mUnk_478 = h;
            }
            return FindOrAddCharacterHandle(a, r);
        }
    }
    return -1;
}

static inline Map *func_02002fa4_inline(Vec3 *c) {
    MapMgr *m;
    s32 i;

    m = gMapMgr;
    for (i = 0; i < 4; i++) {
        if (m->mUnk_6f1c[i] != 0) {
            if (m->mUnk_6f1c[i]->vfunc_13(c) != 0) {
                return m->mUnk_6f1c[i];
            }
        }
    }
    return 0;
}

s32 func_02002fa4(CharacterMgr *a, u32 b, Vec3 *c) {
    Map *o;
    Unk02040018R s;
    u16 h;
    Unk02003260A *t;
    Unk02003260A *r;

    o = func_02002fa4_inline(c);
    if (o != 0) {
        h = 0;
        if (b >= 0x4000) {
            h = (u16) b;
            b = func_0204ff5c(o, b);
        }
        if (b != 0) {
            s.mUnk_00 = b;
            s.mUnk_04.x = c->x;
            s.mUnk_04.y = c->y;
            s.mUnk_04.z = c->z;
            s.mUnk_10 = 0;
            s.mUnk_12 = -1;
            r = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Yakumono(&s, o);
            if (h != 0) {
                r->mUnk_478 = h;
            }
            return FindOrAddCharacterHandle(a, r);
        }
    }
    return -1;
}

s32 Map::vfunc_13(const Vec3 *a) {
    Vec3 v = *a;
    v.x -= mUnk_19ec.x;
    v.z -= mUnk_19ec.z;
    if (v.x >= 0 && v.x <= mUnk_19f8.x && v.z >= 0 && v.z <= mUnk_19f8.z) {
        return 1;
    }
    return 0;
}

static inline Map *func_02002e90_inline(Vec3 *c) {
    MapMgr *m;
    s32 i;

    m = gMapMgr;
    for (i = 0; i < 4; i++) {
        if (m->mUnk_6f1c[i] != 0) {
            if (m->mUnk_6f1c[i]->vfunc_13(c) != 0) {
                return m->mUnk_6f1c[i];
            }
        }
    }
    return 0;
}

s32 func_02002e90(CharacterMgr *a, u32 b, Vec3 *c) {
    Map *o;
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
            s.mUnk_04.x = c->x;
            s.mUnk_04.y = c->y;
            s.mUnk_04.z = c->z;
            s.mUnk_10 = 0;
            s.mUnk_12 = -1;
            r = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Item(&s, o, 0);
            if (h != 0) {
                r->mUnk_478 = h;
            }
            return FindOrAddCharacterHandle(a, r);
        }
    }
    return -1;
}
