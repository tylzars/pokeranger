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
#include "main/code_02066ef0.h"

#pragma thumb off

// non-matching: frame, regs, order: sub sp, sp, #44 vs sub sp, sp, #52; movs r9, r0 vs movs r8, r0 at +0x1c; no ldr
// r9, [sp, #96] vs ldr r9, [sp, #96] at +0x18; ldrh r0, [sp, #92] vs ldr r0, [sp, #100] at +0x60; str r0, [r9, #308]
// vs strne and streq at +0x78; add r1, r9, r7, lsl #2 with offset 180 vs add r1, r7, r6, lsl #2 with offset 120 at
// +0x228; ldr r1, [sp, #88] at +0x1ac vs register r9 at +0x1bc; 153 words differ (first +0x4)
void func_020676ec(Unk02067cf4 *a, Unk020f46b0 *b, Vec3 *c, Vec3 *d, UnkStruct_020346f0 *e, s32 f, s32 g, u16 h,
                   s32 i) {
    Unk02066ea4 *p;
    Unk0206a318B *x;
    Unk0206a318C t;
    Unk0206549c *q;
    Unk0206549cB *r;
    Vec3 *z = 0;
    Vec3 v;
    s32 k;
    s32 m;
    u8 n;

    p = func_020679ec(b->mUnk_0000);
    if (p != 0) {
        data_020e826c++;
        if (data_020e826c == 0) {
            data_020e826c = 1;
        }
        p->mUnk_30 = data_020e826c;
        p->mUnk_34 = 1;
        p->mUnk_35 = 2;
        p->mUnk_36 = 1;
        p->mUnk_38 = h;
        x = 0;
        p->mUnk_130.mUnk_00 = x;
        p->mUnk_130.mUnk_04 = x != 0 ? x->mUnk_4c : 0;
        func_02007830(&p->mUnk_138, 0);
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
        n = g;
        p->mUnk_b0 = n;
        if (g != 0 && data_020f44bc->mUnk_6f2c != 0) {
            for (k = 0; k < 4; k++) {
                r = &data_020f44bc->mUnk_6f2c->mUnk_798;
                p->mUnk_b4[k] = func_02065328(r, e, z, z, 0x1000, 0x1000, i);
                if (p->mUnk_b4[k] != 0) {
                    q = func_0206549c(r, p->mUnk_b4[k]);
                    if (q != 0) {
                        q->mUnk_48 = f;
                        q->mUnk_45 = n;
                    }
                }
            }
        }
        func_0206f048(&t, func_0206a390(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x105, e, &p->mUnk_80, 0, 0, 0, g, 0, 1));
        p->mUnk_130.mUnk_00 = t.mUnk_00;
        p->mUnk_130.mUnk_04 = t.mUnk_04;
        func_02068f28(p);
    }
    func_02067cf4(a, p);
}
