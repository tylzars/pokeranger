#include "main/code_02044cc0.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_0204307c.h"
#include "main/code_02065328.h"
#include "main/code_0206549c.h"
#include "main/code_02047210.h"

#pragma thumb on

void func_02044cc0(SegmentChain *a) {
    if (a->mOwner->vfunc_2() == 5) {
        return;
    }
    SegmentHitAreaDef *r6 = a->mData->mHitAreaDefs;
    s32 i = 0;
    s32 v1 = 0;
    s32 v2 = a->mOwner->func_020444cc();
    s32 r7;
    if (a->mOwner->mUnk_2be == 2) {
        r7 = ~0;
    } else {
        r7 = 0;
    }
    for (; r6 != 0 && r6->mExtent != 0; r6++, i++) {
        HitArea *p;
        v1 += r6->mSpacing;
        SegmentChain *v3 = (SegmentChain *) ((u8 *) a + i * 4);
        p = FindHitArea(&data_020f44bc->mUnk_6f2c->mUnk_798, v3->mHitAreaIds[0]);
        if (p == 0) {
            v3->mHitAreaIds[0] =
                AddHitArea(&data_020f44bc->mUnk_6f2c->mUnk_798, a->mOwner, 0, 0, r6->mExtent, 0x1000, r7);
            p = FindHitArea(&data_020f44bc->mUnk_6f2c->mUnk_798, v3->mHitAreaIds[0]);
        }
        if (p != 0) {
            if ((a->mFlags & 0x10) != 0 && v2 != 0) {
                Vec3 v = *GetTrailPoint(a, (v1 - a->mHeadDistance) >> 11);
                if (r7 == ~0) {
                    if (a->mOwner->vfunc_2() != 3) {
                        r7 = a->mOwner->mUnk_6a0;
                    } else {
                        r7 = 0;
                    }
                }
                p->mStrength = r7;
                p->mPosX = v.x;
                p->mPosY = v.y;
                p->mPosZ = v.z;
                p->mFlags |= 1;
                p->mKindBits = a->mHitTypeBits;
                p->mTargetMask = a->mHitTargetMask;
            } else {
                p->mFlags &= ~1;
            }
        }
    }
}
