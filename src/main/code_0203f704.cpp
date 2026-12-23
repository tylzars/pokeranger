#include "main/code_0203f704.h"
#include "main/code_02040018.h"
#include "main/code_0204124c.h"
#include "main/code_0204307c.h"
#include "main/code_02047210.h"

#pragma thumb on

u16 UnkStruct_020346f0::PickOtherAsTarget() {
    UnkStruct_020346f0 *candidates[10];
    s32 count;
    s32 maxDistance;
    s32 distance;
    u32 infoKind;
    UnkStruct_020346f0 *info;
    UnkStruct_020346f0 *other;
    Vec3 *r;
    Vec3 *s;

    if (MapRandomBelow(100) < 50) {
        maxDistance = 9999;
        if (mKind == 0) {
            maxDistance = GetHomeAreaExtent();
        }
        count = 0;
        other = (UnkStruct_020346f0 *) mUnk_2f8->mUnk_19a0.mUnk_0000;
        for (; other != NULL; other = other->mUnk_488) {
            info = other->mUnk_494;
            if (info != NULL) {
                infoKind = info->mUnk_15;
            } else {
                infoKind = 0;
            }
            if (infoKind == 2) {
                r = other->vfunc_76();
                s = other->vfunc_76();
                distance = ComputeLength2D(r->x - mHomePosition.x, s->z - mHomePosition.z);
                if (distance > GetNearDistance() && distance < maxDistance) {
                    candidates[count++] = other;
                    if (count >= 10) {
                        break;
                    }
                }
            }
        }
        if (count > 0) {
            other = candidates[MapRandomBelow(count)];
            if (other->vfunc_41()) {
                const Vec3 &target = other->vfunc_42();
                mTarget.x = target.x;
                mTarget.y = target.y;
                mTarget.z = target.z;
            } else {
                r = other->vfunc_76();
                mTarget.x = r->x;
                mTarget.y = r->y;
                mTarget.z = r->z;
            }
            mTargetSet = TRUE;
            return 3;
        }
    }
    return 36;
}
