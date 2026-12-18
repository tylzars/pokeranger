#include "code_020c0380.h"
#include "code_020bc154.h"
#include "code_020bd920.h"
#include "code_020bdf8c.h"
#include "code_020bf9e8.h"
#include "code_020c071c.h"
#include "code_020c09a4.h"
#include "code_020c0930.h"
#include "code_020c63a4.h"
#include "code_020c6e34.h"
#include "code_020c6ea4.h"
#include "cpu_copy_fill_2.h"
#include "main/unk_c_types.h"

extern NNSFndList data_020f630c;
extern Unk020f5ab0 data_020f5e60;
extern Unk020c6f30 data_020f62f8;

void func_020c0380(NNSSndStrmPlayer *a) {
    u32 b[2];
    u32 c[2];
    s32 *r;
    u32 d;
    u32 e;

    b[0] = a->mUnk_144;
    b[1] = a->mUnk_140;
    c[0] = a->mUnk_140;
    c[1] = 0;
    if (a->mUnk_138(0, b, c, a->mUnk_13c) == 0) {
        return;
    }
    r = func_020bdf8c(c[0]);
    if (r == 0) {
        return;
    }
    d = a->mUnk_bc;
    e = a->mUnk_c0;
    a->mUnk_160(a);
    func_020bfa68(a, *r);
    if (a->mUnk_15c(a, *r) == 0) {
        return;
    }
    if (e != a->mUnk_c0) {
        return;
    }
    if (d == 0) {
        if (a->mUnk_bc != 0) {
            return;
        }
    }
    if (d != 0) {
        if (a->mUnk_bc == 0) {
            return;
        }
    }
    a->mUnk_140 = c[0];
    a->mUnk_158 = a->mUnk_c0 * c[1] / 1000;
    if (a->mUnk_158 != 0 && a->mUnk_bc == 2) {
        a->mUnk_10c_4 = 1;
    } else {
        a->mUnk_10c_4 = 0;
    }
    a->mUnk_10c_5 = 0;
}

void func_020c04e4(s32 a, s32 b, void **c, s32 d, s32 g1, NNSSndStrmPlayer *e) {
    LoadCommand *f;
    LoadCommand *g;
    s32 i;
    Unk020f5ab0 *h;

    if (e->mCommandCount >= 2) {
        for (f = NNS_FndGetNextListObject(&data_020f630c, 0); f != 0; f = NNS_FndGetNextListObject(&data_020f630c, f)) {
            if (f->mPlayer == e) {
                break;
            }
        }
        for (i = 0; i < f->mUnk_10; i++) {
            MI_CpuFill8(f->mUnk_14[i], 0, f->mUnk_2c);
        }
        NNS_FndRemoveListObject(&data_020f630c, f);
        e->mCommandCount--;
        FreeCommandBuffer(f);
    }
    g = func_020c071c();
    g->mPlayer = e;
    g->mUnk_0c = a;
    g->mUnk_10 = b;
    for (i = 0; i < b; i++) {
        g->mUnk_14[i] = c[i];
    }
    g->mUnk_2c = d;
    h = &data_020f5e60;
    if (a == 0) {
        if (data_020f5ab0 != 0) {
            h = data_020f5ab0;
        }
    }
    e->mCommandCount++;
    NNS_FndAppendListObject(&h->mUnk_4ac, g);
    func_020c63a4(&h->mUnk_494);
}

void func_020c0638(s32 a, s32 b, NNSSndStrmPlayer *c) {
    if (a != (s32) c->mUnk_128) {
        return;
    }
    func_020c6ea4(&data_020f62f8);
    if (data_020f5ab0 != 0) {
        func_020c6ea4(&data_020f5ab0->mUnk_498);
    }
    func_020c09a4(c);
    c->mUnk_128 = 0;
    c->mUnk_12c = 0;
    c->mUnk_120 = 0;
    if (c->mAllocChannelCount > 0) {
        NNS_SndStrmFreeChannel(&c->mStream);
        c->mAllocChannelCount = 0;
    }
    func_020c6e34(&data_020f62f8);
    if (data_020f5ab0 != 0) {
        func_020c6e34(&data_020f5ab0->mUnk_498);
    }
}
