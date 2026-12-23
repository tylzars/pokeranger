#include "main/code_02045748.h"
#include "main/code_02005400.h"
#include "main/code_02006e80.h"
#include "main/code_020070c8.h"
#include "main/code_0200783c.h"
#include "main/code_02007960.h"
#include "main/code_020079b0.h"
#include "main/code_0200f410.h"
#include "main/code_02045960.h"
#include "main/code_02045984.h"
#include "main/code_020459a4.h"
#include "main/code_020459c4.h"
#include "main/code_020b132c.h"
#include "main/code_020dab14.h"
#include "main/code_0200a0d8.h"

#pragma thumb on

static inline void func_02045748_inline(Billboard *a, Vec3 *b) {
    a->mUnk_70 = b->x;
    a->mUnk_74 = b->y;
    a->mUnk_78 = b->z;
}

static inline void func_02045748_inline2(Billboard *a, s32 b) {
    a->mUnk_70 = b;
    a->mUnk_74 = b;
    a->mUnk_78 = 0x1000;
}

static inline void func_02045748_inline3(Unk02045748B *a, Billboard *b, u8 **c) {
    ResetBillboardAnimator((BillboardAnimator *) a);
    a->mUnk_00 = b;
    a->mUnk_04 = c;
}

static inline void func_02045748_inline4(Unk02045748B *a) {
    if (a->mUnk_00 != 0 && *a->mUnk_04 != 0) {
        SetBillboardDataAndRestart(a->mUnk_00, (Unk02007048B *) *a->mUnk_04);
        a->mUnk_0a = 0;
        a->mUnk_10 = -1;
        a->mUnk_0e = 0;
        a->mUnk_18 = 0;
        UpdateBillboardDirection((BillboardAnimator *) a);
    }
}

Unk02045748::Unk02045748(UnkStruct_020346f0 *b, s32 c)
    : mUnk_04(b), mUnk_50(0), mUnk_52(0), mUnk_64(0), mUnk_65(0), mUnk_66(0), mUnk_67(1), mUnk_68(0) {
    unsigned long i;
    u32 j;
    Vec3 v;
    if (c == 0) {
        c = b->vfunc_4();
    }
    mUnk_00 = GetSegmentChainData(c);
    mUnk_65 = mUnk_00->mUnk_02;
    mUnk_65 |= 0x40;
    if (mUnk_00 == 0) {
        mUnk_65 &= ~1;
        return;
    }
    mUnk_65 |= 0x10;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            mUnk_30[i][j] = b->func_02005400(BuildSegmentDescName(i, j));
        }
    }
    func_020b1468(&v, 0x10000, 0x10000, 0x1000);
    for (i = 0; i < mUnk_00->mUnk_00; i++) {
        u32 n;
        u32 k;
        mUnk_08[i] = AllocBillboard(data_020f1888);
        func_02045748_inline(mUnk_08[i], &v);
        func_02045748_inline3(&mUnk_214[i], mUnk_08[i], &mUnk_30[mUnk_66][mUnk_00->mUnk_08[i].mUnk_00]);
        func_02045748_inline2(mUnk_214[i].mUnk_00, mUnk_00->mUnk_08[i].mUnk_08);
        func_02045748_inline4(&mUnk_214[i]);
        n = func_020459a4();
        UpdateBillboardDirection((BillboardAnimator *) &mUnk_214[i]);
        for (k = 0; k < n; k++) {
            AdvanceBillboardAnimator((BillboardAnimator *) &mUnk_214[i]);
        }
    }
    for (i = 0; i < 32; i++) {
        mUnk_6c[i] = 0;
    }
    {
        Vec3 *p = b->vfunc_76();
        mUnk_54.x = p->x;
        mUnk_54.y = p->y;
        mUnk_54.z = p->z;
    }
}
