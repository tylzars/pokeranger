#include "ov002/code_020ff694.h"
#include "ov002/code_0210a5c8.h"
#include "ov002/code_020fa3a0_ov002.h"
#include "ov002/code_0210b2c0.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02092d04.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0207018c.h"
#include "main/code_02007bc4.h"
#include "main/code_02049e1c.h"
#include "main/code_020a2fb4.h"
#include "main/code_02001afc.h"
#include "main/code_02017b34.h"

// non-matching: regs, order: the zero for the first halfword store in r1 vs r0, and the byte test that follows in r0 vs
// r1; 4 words differ (first +0x4)
s32 Unk020fb90c::func_ov002_020ff694() {
    mUnk_34e = 0;
    if (mUnk_219 != 0) {
        Vec3 *p;
        s32 n = mUnk_1d8C->vfunc_80(&p);
        s32 i;
        for (i = 0; i < n; i++) {
            s32 v = p[i].z;
            u32 t = data_020f398c->mUnk_00[v].mUnk_00->mUnk_22;
            if (func_02019218(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[mUnk_0c]], t) == 0) {
                func_02019288(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[mUnk_0c]], t);
                mUnk_350[mUnk_34e++] = v;
            }
        }
        if (mUnk_34e != 0) {
            return 1;
        }
    }
    return 0;
}

void func_ov002_020ff76c(s32 a) {
    s32 r7 = data_020f18ac->mUnk_60dc[a].mUnk_20;
    if (r7 == 24) {
        UnkStruct_02007bc4 *r6 = 0;
        s32 r5;
        for (r5 = 0; r5 < r7; r5++) {
            r6 = func_02017b74(&data_020f18ac->mUnk_60dc[a], r5);
            if (r6 != 0 && r6->vfunc_08() == 4 && func_ov002_0210a7d4(r6) != 0) {
                break;
            }
        }
        func_020172b4(&data_020f18ac->mUnk_60dc[a], r5);
        if (r6 != 0) {
            r6->vfunc_04();
        }
    }
}

// non-matching: regs, order: first loop multiply by 20 after the loads of data_020f398c and its first member vs before;
// 6 words differ (first +0xc)
void Unk020fb90c::func_ov002_020ff7ec() {
    s32 i;
    for (i = 0; i < mUnk_1f2; i++) {
        s32 v = mUnk_21c[i].mUnk_00;
        Unk020f398cC *c = data_020f398c->mUnk_00[v].mUnk_00;
        if (c != 0) {
            Unk020f18ac *d = data_020f18ac;
            func_020192c0(&d->mUnk_56ec[d->mUnk_56e6[mUnk_0c]], c->mUnk_22);
        }
    }
    mUnk_34c = 0;
    mUnk_1d4 = 0;
    func_02070798(mUnk_00->mUnk_bfa8, data_020f18ac->mUnk_0001);
    func_020707e8((Unk020707e8 *) mUnk_00->mUnk_bfa8);
    mUnk_00->mUnk_bfa8->mUnk_1e4 = 3;
    if (mUnk_00->mUnk_bfa8->mUnk_268 != -1) {
        mUnk_00->mUnk_bfa8->mUnk_269 = 1;
    }
    mUnk_00->func_v42(mUnk_0c);
    mUnk_1d8C->vfunc_26(1);
    mUnk_1d8C->vfunc_33();
    s32 r4 = mUnk_20c;
    if (r4 != mUnk_00->func_v86()) {
        func_0201e6f0(&data_020f18c8->mUnk_08);
        func_0201e584(&data_020f18c8->mUnk_08, 10);
        data_020f18c8->vfunc_85(0);
        mUnk_00->func_v84(r4, 0);
    }
}

// non-matching: size: 0x78 vs 0x74; zero stored to member 0x1e8 in r1 vs r0; movs r4, #0 after the branch vs
// reused r4 for the loop start; 23 words differ
void Unk020fb90c::func_ov002_020ff938() {
    UnkStruct_020fae10 *r4 = mUnk_1e8;
    if (r4 != 0) {
        r4->func_ov002_020fad98();
        func_020b20cc(r4);
        r4 = 0;
        mUnk_1e8 = r4;
    }
    s32 i = 0;
    Unk02003260A *z = 0;
    for (; i < mUnk_1f2; i++) {
        Unk02003260A *o;
        if (func_02007818(&mUnk_21c[i].mUnk_0c) != 0) {
            o = mUnk_21c[i].mUnk_0c.mUnk_00;
        } else {
            o = z;
        }
        if (o != 0) {
            o->mUnk_418 &= 0xffefffff;
        }
    }
}

void Unk020fb90c::func_ov002_020ff9ac() {
    mUnk_1e8->func_ov002_020faa4c();
    mUnk_1e8->func_ov002_020fad88();
}
