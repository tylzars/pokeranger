#include "main/code_0203e81c.h"
#include "main/code_02003260.h"
#include "main/code_02007818.h"
#include "main/code_02040018.h"
#include "main/code_0204307c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0204487c.h"

#pragma thumb on

void UnkStruct_020346f0::func_0203e924() {
    mUnk_418 &= ~0x10;
    SetState(0x73);
    mUnk_418 |= 4;
}

int UnkStruct_020346f0::PickOtherInSightState() {
    UnkStruct_020346f0 *best = NULL;
    s32 bestDistance = 0x7fffffff;
    for (UnkStruct_020346f0 *other = mUnk_48c->mFirst; other != NULL; other = other->mUnk_490) {
        if (other != this && (other->mUnk_418 & 0x10) && other->mKind == 2 && other->mUnk_632 == 0 &&
            other->mUnk_633 == 0) {
            if (vfunc_4() != other->vfunc_4()) {
                Vec3 *e = vfunc_76();
                Vec3 *f = other->vfunc_76();
                s32 g = e->x - f->x;
                e = vfunc_76();
                f = other->vfunc_76();
                s32 h = e->z - f->z;
                s32 distance = ComputeLength2D(g, h);
                if (distance < GetFarDistance() && distance < bestDistance) {
                    if (IsHeadingInView(WrapRadians(FX_Atan2(g, h))) != 0) {
                        best = other;
                        bestDistance = distance;
                    }
                }
            }
        }
    }
    if (best != NULL) {
        SetCharacterHandle((Unk02003260G *) &mOtherObject, (Unk02003260A *) best);
        return 55;
    }
    return 0;
}
