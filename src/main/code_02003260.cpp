#include "main/code_02005c60.h"
#include "main/code_02005dd4.h"
#include "main/code_02006e80.h"
#include "main/code_02003260.h"
#include "main/code_0200f410.h"
#include "main/code_02006e80.h"
#include "main/code_02002398.h"
#include "main/code_020058f0.h"
#include "main/code_020d93b4.h"
#include "main/code_020daa10.h"
#include "main/code_020075cc.h"
#include "main/code_0201c21c.h"
#include "main/code_020021e8.h"
#include "main/code_0200568c.h"
#include "main/code_02047210.h"
#include "main/code_02007818.h"
#include "main/code_020346f0.h"

u16 data_020f1880;
CharacterMgr *data_020f1884;

const Unk020dc6ac data_020dc6ac[5] = {
    {0x7fff, 0x001f, 60}, {0x7fff, 0x7fe0, 60}, {0x7fff, 0x027f, 30}, {0x7fff, 0x03e0, 60}, {0x280a, 0x7fff, 30},
};

s32 func_02003e48(Unk02003260A *a) {
    if (gMissionState != 0) {
        if (GetVariable(gMissionState, 0x1000d6) == 1) {
            return 0;
        }
    }
    if ((a->mUnk_418 & 0x200000) == 0) {
        return 1;
    }
    return 0;
}

s32 Character::func_02003d78() {
    u32 f;
    if (func_02003e48((Unk02003260A *) this) != 0) {
        if ((mCharacterFlags & 0x400000) != 0) {
            return 7;
        }
        if (func_0200240c() != 0) {
            f = mCharacterFlags;
            if ((f & 0x4000000) != 0) {
                return 2;
            }
            if ((f & 0x8000000) != 0) {
                return 4;
            }
            if ((f & 0x10000000) != 0) {
                return 3;
            }
            if ((f & 0x20000000) != 0) {
                return 5;
            }
            if (func_02002290() == 1) {
                return 1;
            }
            if (func_02002290() == 2) {
                return 2;
            }
            if (func_02002290() == 4) {
                return 4;
            }
            if (func_02002290() == 3) {
                return 3;
            }
            if (func_02002290() == 5) {
                return 5;
            }
        }
    }
    return 0;
}

void func_02003d4c(Unk02003260A *a, s32 b) {
    if (b != 0) {
        a->mUnk_418 &= ~0x400;
    } else {
        a->mUnk_418 |= 0x400;
    }
}

s32 func_02003d04(Unk02003260A *a, u32 b, s32 c) {
    if ((a->mUnk_418 & 0x800) != 0 || c != 0) {
        SetAnim(a->mUnk_2a8, a->mUnk_38, b);
        a->mUnk_3f4 = b;
        a->mUnk_3f0 = 1;
    }
    return 1;
}

s32 Control::func_v7() {
    return 0;
}

s32 func_02003ce0(Unk02003260A *a) {
    if (a->mUnk_468 != 0) {
        return a->mUnk_468->func_v7();
    }
    return 0;
}

Unk02003260A *func_02003ca8(Unk02003260A *a) {
    *(const void **) a = data_020e45c4;
    a->mUnk_08 = (u32) data_020e4768;
    a->mUnk_2b8 = (u32) data_020e4780;
    a->mUnk_344 = (u32) data_020e47a8;
    func_0200568c(a);
    return a;
}

void func_02003ca0(u32 *a) {
    *a = 0;
}

void func_02003c88(Unk02003260B *a) {
    *(const void **) a = data_020e4554;
    *(const void **) a = data_020e48a8;
    a->mUnk_04 = 0;
}

CharacterMgr::CharacterMgr(u32 b) {
    u32 i;
    u32 j;
    Unk02003260A *p;
    Unk02003260A *q;
    Unk02003260B *r;
    Unk02003260B *s;
    s32 k;
    Map *e;

    mUnk_04 = b;
    mUnk_1c = 0;
    mUnk_20 = 0;
    mUnk_24 = 0;
    mUnk_28 = -1;
    __cxa_vec_ctor((u8 *) mUnk_30, 5, 20, (void (*)(void *)) ConstructColorFade, func_02003a78);
    __cxa_vec_ctor((u8 *) mUnk_94, 5, 12, (void (*)(void *)) ConstructTextureVram,
                   (void (*)(void *)) DestructTextureVram);
    data_020f1884 = this;
    mUnk_08 = (Unk02003260A *) AllocBlock(mUnk_04 * 0x920);
    q = mUnk_08;
    e = 0;
    for (i = 0; i < mUnk_04; i++) {
        p = q + i;
        new (p) UnkStruct_02003ca8(e);
        if (p != 0) {
            p->vfunc_04();
        }
    }
    mUnk_10 = (CharacterHandle *) __cxa_vec_new(mUnk_04, 8, 0, (void (*)(void *)) func_02003ca0, 0);
    mUnk_14 = (CharacterHandle *) __cxa_vec_new(8, 8, 0, (void (*)(void *)) func_02003ca0, 0);
    mUnk_18 = 0;
    mUnk_0c = (Unk02003260B *) AllocBlock(mUnk_04 * 0x74);
    s = mUnk_0c;
    for (j = 0; j < mUnk_04; j++) {
        r = s + j;
        new (r) UnkStruct_02003c88;
        if (r != 0) {
            r->vfunc_04();
        }
    }
    for (k = 0; k < 5; k++) {
        SetColorFadeValue(&mUnk_30[k], data_020dc6ac[k].mUnk_00, 31);
    }
}

CharacterMgr::~CharacterMgr() {
    data_020f1884 = 0;
    FreeBlock(mUnk_08);
    FreeBlock(mUnk_14);
    FreeBlock(mUnk_10);
    FreeBlock(mUnk_0c);
    __cxa_vec_cleanup((u8 *) mUnk_94, 5, 12, (void (*)(void *)) DestructTextureVram);
    __cxa_vec_cleanup((u8 *) mUnk_30, 5, 20, func_02003a78);
}

void func_02003a78(void *a) {}

void func_02003a4c(CharacterMgr *a, Unk02003260A *b) {
    b->mUnk_380 = 0;
    if (a->mUnk_1c == 0) {
        b->mUnk_37c = 0;
    } else {
        b->mUnk_37c = a->mUnk_1c;
        a->mUnk_1c->mUnk_380 = b;
    }
    a->mUnk_1c = b;
}

void func_02003a20(CharacterMgr *a, Unk02003260A *b) {
    b->mUnk_380 = 0;
    if (a->mUnk_20 == 0) {
        b->mUnk_37c = 0;
    } else {
        b->mUnk_37c = a->mUnk_20;
        a->mUnk_20->mUnk_380 = b;
    }
    a->mUnk_20 = b;
}

void func_020039e0(CharacterMgr *a, Unk02003260A *b) {
    if (a->mUnk_1c == b) {
        a->mUnk_1c = b->mUnk_37c;
    }
    if (a->mUnk_20 == b) {
        a->mUnk_20 = b->mUnk_37c;
    }
    if (b->mUnk_380 != 0) {
        b->mUnk_380->mUnk_37c = b->mUnk_37c;
    }
    if (b->mUnk_37c != 0) {
        b->mUnk_37c->mUnk_380 = b->mUnk_380;
    }
}

static inline s32 func_020038c8_inline(Unk02003260A *a, UnkStruct_02053f40 *b) {
    Vec3 v;
    Vec3 w;
    Vec3 *p;

    p = a->vfunc_130();
    v = *p;
    if (b->mUnk_60 == 0) {
        return 0;
    }
    v.y = 0;
    const Vec3 &u = func_02053e88(b);
    w = u;
    SubtractFromVec(&v, &w);
    if ((v.x < 0 ? -v.x : v.x) < 0x1f400 && (v.z < 0 ? -v.z : v.z) < 0x1f400) {
        return 1;
    }
    return 0;
}

void func_020038c8(CharacterMgr *a, UnkStruct_02053f40 *b, s32 c) {
    Unk02003260A *p;
    Unk02003260A *q;
    s32 i;
    s32 f;

    data_020f1880++;
    if (data_020f1880 > 0x9b) {
        data_020f1880 = 0;
    }
    UpdateOutlinePalettes(a);
    p = a->mUnk_1c;
    while (p != 0) {
        Unk02003260A *n = p->mUnk_37c;
        if ((p->mUnk_418 & 4) != 0 && p != 0) {
            p->vfunc_04();
        }
        p = n;
    }
    q = a->mUnk_1c;
    while (q != 0) {
        Unk02003260A *n = q->mUnk_37c;
        f = 0;
        for (i = 0; i < c; i++) {
            if (b[i].mUnk_60 != 0) {
                if (func_020038c8_inline(q, &b[i]) != 0) {
                    f = 1;
                    break;
                }
            }
        }
        if (f != 0) {
            q->mUnk_418 |= 1;
        } else {
            q->mUnk_418 &= ~1;
        }
        q = n;
    }
}

Unk02003260A *func_020038b0(CharacterMgr *a) {
    Unk02003260A *p;

    p = a->mUnk_20;
    if (p != 0) {
        func_020039e0(a, p);
        return p;
    }
    return 0;
}

u8 Control::func_v6() {
    return mUnk_04;
}

Unk02003260B *func_02003878(CharacterMgr *a) {
    Unk02003260B *p;
    u32 i;
    Unk02003260B *q;

    p = a->mUnk_0c;
    for (i = 0; i < a->mUnk_04; i++) {
        q = p + i;
        if (q->vfunc_18() == 0) {
            return q;
        }
    }
    return 0;
}

s32 func_02003810(CharacterMgr *a, Unk02003260A *b) {
    CharacterHandle *p;
    u32 i;
    s32 r;
    Unk02003260A *t;
    s32 u;

    p = a->mUnk_10;
    i = 0;
    r = -1;
    t = 0;
    u = 0;
    for (; i < a->mUnk_04; i++, p++) {
        if (IsCharacterHandleValid(p) != 0) {
            Unk02003260A *v;
            if (IsCharacterHandleValid(p) != 0) {
                v = p->mCharacter;
            } else {
                v = t;
            }
            if (v == b) {
                return i;
            }
        } else if (r == ~u) {
            r = i;
        }
    }
    if (r != -1) {
        SetCharacterHandle(a->mUnk_10 + r, b);
        return r;
    }
    return -1;
}

Unk02003260A *func_02003758(CharacterMgr *a, s32 b) {
    CharacterHandle *p;
    s32 i;
    Unk02003260A *q;

    if (b == -1) {
        return 0;
    }
    if ((u32) b >= 0x4000) {
        p = a->mUnk_14;
        for (i = 0; i < 8; i++) {
            if (IsCharacterHandleValid(p) != 0 && (u32) b == GetCharacterHandleCharacterId(p)) {
                if (IsCharacterHandleValid(p) != 0) {
                    return p->mCharacter;
                }
                return 0;
            }
        }
        for (q = a->mUnk_1c; q != 0; q = q->mUnk_37c) {
            if ((u32) b == q->mUnk_478) {
                break;
            }
        }
        if (q != 0) {
            SetCharacterHandle(a->mUnk_14 + a->mUnk_18, q);
            a->mUnk_18++;
            if (a->mUnk_18 >= 8) {
                a->mUnk_18 = 0;
            }
        }
        return q;
    }
    if (IsCharacterHandleValid(&a->mUnk_10[b]) != 0) {
        p = &a->mUnk_10[b];
        if (IsCharacterHandleValid(p) != 0) {
            return p->mCharacter;
        }
        return 0;
    }
    return 0;
}

static inline Map *func_02003674_inline(Vec3 *c) {
    MapMgr *m;
    s32 i;

    m = data_020f44bc;
    for (i = 0; i < 4; i++) {
        if (m->mUnk_6f1c[i] != 0) {
            if (m->mUnk_6f1c[i]->vfunc_13(c) != 0) {
                return m->mUnk_6f1c[i];
            }
        }
    }
    return 0;
}

s32 func_02003674(CharacterMgr *a, u32 b, Vec3 *c) {
    Map *o;
    Unk02003260D s;
    u16 h;
    Unk02003260A *r;

    o = func_02003674_inline(c);
    if (o != 0) {
        h = 0;
        if (b >= 0x4000) {
            h = (u16) b;
            b = func_0204ff5c(o, b);
        }
        if (b != 0) {
            s.mUnk_04 = 2;
            s.mUnk_08 = 0;
            __clear(&s.mUnk_30, 12);
            s.mUnk_0c = s.mUnk_30;
            s.mUnk_00 = -1;
            s.mUnk_28 = b;
            s.mUnk_2a = -1;
            s.mUnk_2c = -1;
            s.mUnk_18 = *c;
            s.mUnk_24 = 0;
            r = (Unk02003260A *) new (func_020038b0(data_020f1884)) Player(&s, o);
            if (h != 0) {
                r->mUnk_478 = h;
            }
            return func_02003810(a, r);
        }
    }
    return -1;
}

s32 func_02003568(CharacterMgr *a, u32 b) {
    CharacterHandle *p;
    u32 i;
    Unk02003260A *q;
    u32 j;
    Unk02003260A *v1;

    if (b >= 0x4000) {
        u32 v2 = (u16) b;
        p = a->mUnk_10;
        for (i = 0; i < a->mUnk_04; i++, p++) {
            if (IsCharacterHandleValid(p) != 0 && GetCharacterHandleKind(p) == 2 &&
                v2 == GetCharacterHandleCharacterId(p)) {
                return i;
            }
        }
        v1 = a->mUnk_08;
        for (j = 0; j < a->mUnk_04; j++) {
            q = &v1[j];
            if (q->mUnk_04 != 0 && q->vfunc_08() == 2 && v2 == q->mUnk_478) {
                return func_02003810(a, q);
            }
        }
    } else {
        p = a->mUnk_10;
        for (i = 0; i < a->mUnk_04; i++, p++) {
            if (IsCharacterHandleValid(p) != 0 && GetCharacterHandleKind(p) == 2 && b == GetCharacterHandleTypeId(p)) {
                return i;
            }
        }
        v1 = a->mUnk_08;
        for (j = 0; j < a->mUnk_04; j++) {
            q = &v1[j];
            if (q->mUnk_04 != 0 && q->vfunc_08() == 2 && b == (u32) q->vfunc_10()) {
                return func_02003810(a, q);
            }
        }
    }
    return -1;
}

s32 func_0200345c(CharacterMgr *a, u32 b) {
    CharacterHandle *p;
    u32 i;
    Unk02003260A *q;
    u32 j;
    Unk02003260A *v1;

    if (b >= 0x4000) {
        u32 v2 = (u16) b;
        p = a->mUnk_10;
        for (i = 0; i < a->mUnk_04; i++, p++) {
            if (IsCharacterHandleValid(p) != 0 && GetCharacterHandleKind(p) == 5 &&
                v2 == GetCharacterHandleCharacterId(p)) {
                return i;
            }
        }
        v1 = a->mUnk_08;
        for (j = 0; j < a->mUnk_04; j++) {
            q = &v1[j];
            if (q->mUnk_04 != 0 && q->vfunc_08() == 5 && v2 == q->mUnk_478) {
                return func_02003810(a, q);
            }
        }
    } else {
        p = a->mUnk_10;
        for (i = 0; i < a->mUnk_04; i++, p++) {
            if (IsCharacterHandleValid(p) != 0 && GetCharacterHandleKind(p) == 5 && b == GetCharacterHandleTypeId(p)) {
                return i;
            }
        }
        v1 = a->mUnk_08;
        for (j = 0; j < a->mUnk_04; j++) {
            q = &v1[j];
            if (q->mUnk_04 != 0 && q->vfunc_08() == 5 && b == (u32) q->vfunc_10()) {
                return func_02003810(a, q);
            }
        }
    }
    return -1;
}

s32 func_02003260(CharacterMgr *a, u32 b, Vec3 *c, s32 d) {
    if (b >= 0x4000) {
        u32 v1 = (u16) b;
        s32 v2 = d << 9;
        CharacterHandle *p = a->mUnk_10;
        u32 i;
        Unk02003260A *v3;
        u32 j;
        Unk02003260A *q;

        for (i = 0; i < a->mUnk_04; i++, p++) {
            if (IsCharacterHandleValid(p) != 0 && GetCharacterHandleKind(p) == 5 &&
                v1 == GetCharacterHandleCharacterId(p)) {
                Vec3 v;
                Vec3 w;
                v = *GetCharacterHandlePosition(p);
                w = *c;
                SubtractFromVec(&v, &w);
                if (VEC_Mag(&v) < v2) {
                    return i;
                }
            }
        }
        v3 = a->mUnk_08;
        for (j = 0; j < a->mUnk_04; j++) {
            q = &v3[j];
            if (q->mUnk_04 != 0 && q->vfunc_08() == 5 && v1 == q->mUnk_478) {
                Vec3 v;
                Vec3 w;
                v = *q->vfunc_130();
                w = *c;
                SubtractFromVec(&v, &w);
                if (VEC_Mag(&v) < v2) {
                    return func_02003810(a, q);
                }
            }
        }
    } else {
        s32 v2 = d << 9;
        CharacterHandle *p = a->mUnk_10;
        u32 i;
        Unk02003260A *v3;
        u32 j;
        Unk02003260A *q;

        for (i = 0; i < a->mUnk_04; i++, p++) {
            if (IsCharacterHandleValid(p) != 0 && GetCharacterHandleKind(p) == 5 && b == GetCharacterHandleTypeId(p)) {
                Vec3 v;
                Vec3 w;
                v = *GetCharacterHandlePosition(p);
                w = *c;
                SubtractFromVec(&v, &w);
                if (VEC_Mag(&v) < v2) {
                    return i;
                }
            }
        }
        v3 = a->mUnk_08;
        for (j = 0; j < a->mUnk_04; j++) {
            q = &v3[j];
            if (q->mUnk_04 != 0 && q->vfunc_08() == 5 && b == (u32) q->vfunc_10()) {
                Vec3 v;
                Vec3 w;
                v = *q->vfunc_130();
                w = *c;
                SubtractFromVec(&v, &w);
                if (VEC_Mag(&v) < v2) {
                    return func_02003810(a, q);
                }
            }
        }
    }
    return -1;
}
