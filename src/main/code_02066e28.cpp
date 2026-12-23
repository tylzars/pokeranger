#pragma thumb off

#include "main/code_02066e28.h"
#include "main/code_020679ec.h"
#include "main/code_02065328.h"
#include "main/code_0206549c.h"
#include "main/code_02007818.h"
#include "main/code_02067e08.h"
#include "main/code_02067cf4.h"
#include "main/code_0206a318.h"
#include "main/code_020b5bec.h"
#include "main/code_020b46d8.h"
#include "main/code_020b2bb8.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b2bfc.h"
#include "main/code_0206fd84.h"
#include "main/code_02068fa4.h"
#include "main/code_020687d0.h"
#include "main/code_02003260.h"
#include "main/code_02048acc.h"
#include "fixed_arctangent.h"
#include "code_020c1504.h"
#include "cpu_copy_fill.h"
#include "fixed_vector_math_4.h"
#include "registers.h"
#include "main/code_020698d4.h"
#include "main/code_020346f0.h"
#include "main/code_020b44a0.h"
#include "main/code_02067d10.h"
#include "main/code_02047210.h"

static char data_020e8288[] = "anivy_p.dat";
static char data_020e82c4[] = "ls_water_t.dat";
static char data_020e8324[] = "ls_rainbow_p.dat";
static char data_020e834c[] = "ls_rainbow_t.dat";
static char data_020e82b4[] = "ls_green_p.dat";
static char data_020e83a4[] = "ls_thunder_yellow_p.dat";
static char data_020e82a4[] = "ls_fire_p.dat";
static char data_020e8304[] = "ls_purple_t.dat";
static char data_020e82d4[] = "ls_green_t.dat";
static char data_020e838c[] = "ls_thunder_pink_t.dat";
static char data_020e827c[] = "anivy_t.dat";
static char data_020e8374[] = "ls_thunder_pink_p.dat";
static char data_020e8294[] = "ls_fire_t.dat";
static char data_020e82f4[] = "ls_purple_p.dat";
static char data_020e8338[] = "ls_thunder_p.dat";
static char data_020e82e4[] = "ls_water_p.dat";
static char data_020e83bc[] = "ls_thunder_yellow_t.dat";
s32 data_020e826c = 1;
static char data_020e8360[] = "ls_thunder_t.dat";
static const char *data_020e83ec[9] = {
    data_020e827c, data_020e82c4, data_020e8294, data_020e82d4, data_020e834c,
    data_020e8360, data_020e838c, data_020e83bc, data_020e8304,
};
static const char *data_020e8410[9] = {
    data_020e8288, data_020e82e4, data_020e82a4, data_020e82b4, data_020e8324,
    data_020e8338, data_020e8374, data_020e83a4, data_020e82f4,
};

static inline void func_02067214_inline(Unk0206a318C *e, Unk0206a318B *x) {
    e->mUnk_00 = x;
    if (x != 0) {
        e->mUnk_04 = x->mUnk_4c;
    } else {
        e->mUnk_04 = 0;
    }
}

void func_0206763c(PolygonEffectRef *a, Unk020f46b0 *b, Unk02003260A *c, s32 d) {
    PolygonEffect *p;

    p = FindFreePolygonEffect(b->mUnk_0000);
    if (p != 0) {
        data_020e826c++;
        if (data_020e826c == 0) {
            data_020e826c = 1;
        }
        p->mId = data_020e826c;
        p->mPresent = 1;
        p->mKind = 4;
        p->mDepthLayer = 1;
        p->mLifeTimer = d;
        func_02067214_inline(&p->mUnk_130, 0);
        SetCharacterHandle(&p->mUnk_138, 0);
        SetCharacterHandle(&p->mUnk_138, c);
        ((Unk02066ea4C *) &p->mUnk_3c)->mUnk_00 = 0;
    }
    SetPolygonEffectRef(a, p);
}

void func_02067418(PolygonEffectRef *a, Unk020f46b0 *b, Unk02003260A *c, s32 d) {
    PolygonEffect *p;
    s32 n;
    Unk02066ea4D *s;
    Unk020b2bfc *r = &data_020f44bc->mUnk_04;
    p = FindFreePolygonEffect(b->mUnk_0000);
    if (p != 0) {
        data_020e826c++;
        if (data_020e826c == 0) {
            data_020e826c = 1;
        }
        p->mId = data_020e826c;
        p->mPresent = 1;
        p->mKind = 3;
        p->mDepthLayer = 1;
        p->mLifeTimer = d;
        func_02067214_inline(&p->mUnk_130, 0);
        SetCharacterHandle(&p->mUnk_138, 0);
        s = (Unk02066ea4D *) p;
        for (n = 0; n < 16; n++) {
            s->mUnk_50[n].mUnk_00 = func_020b2bb8(r, 64) << 6;
            s->mUnk_50[n].mUnk_02 = (func_020b2bb8(r, 64) << 4) + 3584;
            s->mUnk_50[n].mUnk_04 = func_020b2bb8(r, 16);
            s->mUnk_50[n].mUnk_06 = func_020b2bb8(r, 24) + 16;
            s->mUnk_50[n].mUnk_0a = func_020b2bd4(r, 0x1000) + 2048;
            switch (func_020b2bd4(r, 6)) {
                case 0:
                    s->mUnk_50[n].mUnk_08 = 31;
                    break;

                case 1:
                    s->mUnk_50[n].mUnk_08 = 992;
                    break;

                case 2:
                    s->mUnk_50[n].mUnk_08 = 31744;
                    break;

                case 3:
                    s->mUnk_50[n].mUnk_08 = 0x3ff;
                    break;

                case 4:
                    s->mUnk_50[n].mUnk_08 = 0x7fe0;
                    break;

                case 5:
                    s->mUnk_50[n].mUnk_08 = 0x7c1f;
                    break;

                default:
                    s->mUnk_50[n].mUnk_08 = 0x7fff;
                    break;
            }

            s->mUnk_50[n].mUnk_0c = 0;
        }

        s->mUnk_48[0] = func_020b2bfc(r);
        s->mUnk_48[1] = func_020b2bfc(r);
        s->mUnk_48[2] = func_020b2bfc(r);
        s->mUnk_48[3] = func_020b2bfc(r);
        SetCharacterHandle(&p->mUnk_138, c);
    }
    SetPolygonEffectRef(a, p);
}

void func_02067214(PolygonEffectRef *a, Unk020f46b0 *b, Vec3 *c, Vec3 *d, u8 e, s16 f, Unk02003260A *g, s32 h, u16 i,
                   s32 j, s32 k, s32 l, s32 m) {
    PolygonEffect *p;
    Unk02066ea4B *s;
    Vec3 *z = 0;
    s32 n;
    u32 t;
    p = FindFreePolygonEffect(b->mUnk_0000);
    if (p != 0) {
        data_020e826c++;
        if (data_020e826c == 0) {
            data_020e826c = 1;
        }
        p->mId = data_020e826c;
        p->mPresent = 1;
        p->mKind = 5;
        p->mDepthLayer = 1;
        p->mLifeTimer = l;
        func_02067214_inline(&p->mUnk_130, 0);
        SetCharacterHandle(&p->mUnk_138, 0);
        SetCharacterHandle(&p->mUnk_138, g);
        s = (Unk02066ea4B *) &p->mUnk_3c;
        p->mDepthLayer = j;
        s->mUnk_0c_0 = e;
        s->mUnk_0d = 0;
        s->mUnk_1b = i;
        s->mUnk_1c = 0;
        s->mUnk_12 = FX_Atan2Idx(d->z, d->x);
        s->mUnk_14 = FX_Sqrt(MUL_FIXED12_ROUNDED(d->x, d->x) + MUL_FIXED12_ROUNDED(d->z, d->z));
        s->mUnk_00 = c->x;
        s->mUnk_04 = c->y;
        s->mUnk_08 = c->z;
        s->mUnk_18 = f;
        s->mUnk_0e = 0;
        if (i != 0 && data_020f44bc->mUnk_6f2c != 0) {
            t = i;
            for (n = 0; n < 4; n++) {
                HitAreaList *q = &data_020f44bc->mUnk_6f2c->mUnk_798;
                s->mUnk_20[n] = AddHitArea(q, (UnkStruct_020346f0 *) g, z, z, k, 0x1000, m);
                HitArea *r = FindHitArea(q, s->mUnk_20[n]);
                if (r != 0) {
                    r->mKindBits = h;
                    r->mTargetMask = t;
                }
            }
        }
    }
    SetPolygonEffectRef(a, p);
}

Vec3 *PolygonEffect::vfunc_08() {
    switch (mKind) {
        case 2:
            return &mUnk_74;
        case 5:
            return (Vec3 *) &mUnk_3c;
        default:
            return (Vec3 *) &mUnk_3c;
    }
}

void func_020671b0(Unk020f46b0 *a) {
    for (u32 i = 0; i < 12; i++) {
        if (a->mUnk_0000[i].mPresent != 0) {
            UpdatePolygonEffect(&a->mUnk_0000[i]);
        }
    }
}

void func_02067164(Unk020f46b0 *a) {
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
    for (u32 i = 0; i < 12; i++) {
        if (a->mUnk_0000[i].mPresent != 0) {
            AddPolygonEffectToZSort(&a->mUnk_0000[i]);
        }
    }
}

void func_02067118(Unk020f46b0 *a) {
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
    for (u32 i = 0; i < 12; i++) {
        if (a->mUnk_0000[i].mPresent != 0) {
            DrawPolygonEffectIfParticles(&a->mUnk_0000[i]);
        }
    }
}

static inline s32 func_02066f78_inline(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void func_02066f78(Unk020f46b0 *a, s32 b, u32 *c, u32 *d) {
    s32 r = 2;
    s32 i = 0;
    for (; i < 3; i++) {
        s32 t = a->mUnk_0f00[i].mUnk_1c;
        if (b == t) {
            *c = a->mUnk_0f00[i].mUnk_08;
            *d = a->mUnk_0f00[i].mUnk_0c;
            return;
        }
        if (t == -1) {
            r = i;
        }
    }
    CompressibleFile f;
    CompressibleFile g;
    char s[0x28];
    a->mUnk_0f00[r].mUnk_1c = b;
    InitAndOpenFile(&f, func_02069788(s, data_020e83ec[b]));
    ReadFileData(&f, a->mUnk_0f00[r].mUnk_00, 0);
    DC_FlushRange(a->mUnk_0f00[r].mUnk_00, GetFileDataSize(&f));
    Unk020b60f8 *q = (Unk020b60f8 *) a->mUnk_0f00[r].mUnk_10;
    a->mUnk_0f00[r].mUnk_08 = func_020b5fcc(q, 3, a->mUnk_0f00[r].mUnk_00, 0x400, 0, 0);
    *c = a->mUnk_0f00[r].mUnk_08;
    if (func_02066f78_inline(&f)) {
        FS_CloseFile(&f);
    }
    InitAndOpenFile(&g, func_02069788(s, data_020e8410[b]));
    ReadFileData(&g, a->mUnk_0f00[r].mUnk_04, 0);
    DC_FlushRange(a->mUnk_0f00[r].mUnk_04, 32);
    a->mUnk_0f00[r].mUnk_0c = func_020b5f7c(q, a->mUnk_0f00[r].mUnk_04, 32);
    *d = a->mUnk_0f00[r].mUnk_0c;
    if (func_02066f78_inline(&g)) {
        FS_CloseFile(&g);
    }
}

void func_02066efc(Unk020f46b0 *a) {
    vu32 m = 0x7fff7fff;
    MIi_CpuClearFast(m, a->mUnk_0f60, 32);
    a->mUnk_0f68 = func_020b5f7c((TextureVram *) a->mUnk_0f70, a->mUnk_0f60, 32);
    vu32 n = 0x00570057;
    MIi_CpuClearFast(n, a->mUnk_0f64, 32);
    a->mUnk_0f6c = func_020b5f7c((TextureVram *) (a->mUnk_0f70 + 0xc), a->mUnk_0f64, 32);
}

u32 func_02066ef0(Unk020f46b0 *a, s32 b) {
    return (&a->mUnk_0f68)[b];
}

PolygonEffect *func_02066ea4(PolygonEffect *p, s32 q) {
    u32 i;
    for (i = 0; i < 12; i++) {
        if (q == p[i].mId && p[i].mPresent != 0) {
            return &p[i];
        }
    }
    return 0;
}

void func_02066e70(Unk020f46b0 *a) {
    for (u32 i = 0; i < 12; i++) {
        if (a->mUnk_0000[i].mPresent != 0) {
            func_02067d10((Unk02068fa4 *) &a->mUnk_0000[i]);
        }
    }
}
