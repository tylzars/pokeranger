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

// non-matching: frame, regs, order: the object pointer in r9 vs r8 and the copy of g in r5 vs r9; lsl and lsr
// of the sixth argument at +0x270 vs str r9; no add r7, r8, #60 before the loop vs add r7, r8, #60 at +0x1cc and the
// loop store at [r1, #180] vs [r1, #120]; 114 words differ (first +0x10)
void func_020676ec(Unk02067cf4 *a, Unk020f46b0 *b, Vec3 *c, Vec3 *d, UnkStruct_020346f0 *e, s32 f, s32 g, s32 h,
                   s32 i) {
    Unk02066ea4 *p;
    Unk0206a318B *x;
    Unk020676ecA w;
    Unk0206549c *q;
    Unk0206549cB *r;
    s32 k;
    s32 m;
    u8 n;
    s32 l;

    l = *(s32 *) &g;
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
        if (x != 0) {
            p->mUnk_130.mUnk_04 = x->mUnk_4c;
        } else {
            p->mUnk_130.mUnk_04 = 0;
        }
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
        VEC_Subtract(c, d, &w.v);
        VEC_Normalize(&w.v, &w.v);
        p->mUnk_44 = w.v.x << 1;
        p->mUnk_48 = 0;
        p->mUnk_4c = MUL_FIXED12_ROUNDED(w.v.z << 1, w.v.x < 0 ? -w.v.x : w.v.x);
        m = w.v.x / 6;
        p->mUnk_40 = m < 0 ? -m : m;
        n = l;
        p->mUnk_b0 = n;
        if (l != 0 && data_020f44bc->mUnk_6f2c != 0) {
            w.z = 0;
            for (k = 0; k < 4; k++) {
                r = &data_020f44bc->mUnk_6f2c->mUnk_798;
                p->mUnk_b4[k] = func_02065328(r, e, w.z, w.z, 0x1000, 0x1000, i);
                if (p->mUnk_b4[k] != 0) {
                    q = func_0206549c(r, p->mUnk_b4[k]);
                    if (q != 0) {
                        q->mUnk_48 = f;
                        q->mUnk_45 = n;
                    }
                }
            }
        }
        func_0206f048(&w.t,
                      func_0206a390(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x105, e, &p->mUnk_80, 0, 0, 0, l, 0, 1));
        p->mUnk_130.mUnk_00 = w.t.mUnk_00;
        p->mUnk_130.mUnk_04 = w.t.mUnk_04;
        func_02068f28(p);
    }
    func_02067cf4(a, p);
}
