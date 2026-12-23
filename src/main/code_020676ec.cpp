#include "main/code_020676ec.h"
#include "main/code_020679ec.h"
#include "main/code_02065328.h"
#include "main/code_0206549c.h"
#include "main/code_0206a390.h"
#include "main/code_02007818.h"
#include "main/code_020687d0.h"
#include "main/code_02067a20.h"
#include "main/code_02003260.h"
#include "fixed_vector_math_4.h"
#include "main/code_02066e28.h"
#include "main/code_02047210.h"

#pragma thumb off

void func_020676ec(PolygonEffectRef *a, Unk020f46b0 *b, Vec3 *c, Vec3 *d, Pokemon *e, s32 f, u16 g, s32 h, s32 i) {
    PolygonEffect *p;
    EffectEmitter *x;
    Vec3 v;
    Unk0206a318C t;
    HitArea *q;
    HitAreaList *r;
    s32 *y;
    s32 k;
    s32 m;

    p = FindFreePolygonEffect(b->mUnk_0000);
    if (p != 0) {
        data_020e826c++;
        if (data_020e826c == 0) {
            data_020e826c = 1;
        }
        p->mId = data_020e826c;
        p->mPresent = 1;
        p->mKind = 2;
        p->mDepthLayer = 1;
        p->mLifeTimer = h;
        x = 0;
        p->mUnk_130.mUnk_00 = x;
        if (x != 0) {
            p->mUnk_130.mUnk_04 = x->mSerial;
        } else {
            p->mUnk_130.mUnk_04 = 0;
        }
        SetCharacterHandle(&p->mUnk_138, 0);
        p->mUnk_50.x = c->x;
        p->mUnk_50.y = c->y;
        p->mUnk_50.z = c->z;
        p->mUnk_68.x = d->x;
        p->mUnk_68.y = d->y;
        p->mUnk_68.z = d->z;
        p->mUnk_5c.x = c->x + ((d->x - c->x) >> 1);
        p->mUnk_5c.y = c->y + ((d->y - c->y) >> 1);
        p->mUnk_5c.z = c->z + ((d->z - c->z) >> 1);
        p->mUnk_3c = 0;
        p->mUnk_74.x = c->x;
        p->mUnk_74.y = c->y;
        p->mUnk_74.z = c->z;
        p->mUnk_8c.x = p->mUnk_74.x;
        p->mUnk_8c.y = p->mUnk_74.y;
        p->mUnk_8c.z = p->mUnk_74.z;
        p->mUnk_80.x = p->mUnk_74.x;
        p->mUnk_80.y = p->mUnk_74.y;
        p->mUnk_80.z = p->mUnk_74.z;
        VEC_Subtract(c, d, &v);
        VEC_Normalize(&v, &v);
        p->mUnk_44 = v.x << 1;
        p->mUnk_48 = 0;
        p->mUnk_4c = MUL_FIXED12_ROUNDED(v.z << 1, v.x < 0 ? -v.x : v.x);
        m = v.x / 6;
        p->mUnk_40 = m < 0 ? -m : m;
        y = (s32 *) &p->mUnk_3c;
        p->mUnk_b0 = g;
        if (g != 0 && data_020f44bc->mUnk_6f2c != 0) {
            for (k = 0; k < 4; k++) {
                r = &data_020f44bc->mUnk_6f2c->mUnk_0798.mActiveList;
                (y + 30)[k] = AddHitArea(r, e, 0, 0, 0x1000, 0x1000, i);
                if ((y + 30)[k] != 0) {
                    q = FindHitArea(r, (y + 30)[k]);
                    if (q != 0) {
                        q->mKindBits = f;
                        q->mTargetMask = g;
                    }
                }
            }
        }
        SetEffectHandle(&t, SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x105, e, &p->mUnk_80, 0, 0, 0, g, 0,
                                        EFFECT_END_ANIM_LOOPS));
        p->mUnk_130.mUnk_00 = t.mUnk_00;
        p->mUnk_130.mUnk_04 = t.mUnk_04;
        UpdatePolygonEffect(p);
    }
    SetPolygonEffectRef(a, p);
}
