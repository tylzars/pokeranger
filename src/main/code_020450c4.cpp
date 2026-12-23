#include "main/code_020450c4.h"
#include "main/code_02044bd4.h"
#include "code_020c1504.h"
#include "fixed_vector_math_4.h"

#pragma thumb on

// Adds the position once it is over half a unit from the newest point; returns the distance, less half a unit if added.
s32 RecordTrailPoint(SegmentChain *chain, Vec3 *position) {
    if (chain->mFlags & SEGMENT_CHAIN_FILL_TRAIL) {
        chain->mFlags &= ~SEGMENT_CHAIN_FILL_TRAIL;
        FillTrail(chain, position);
        return 0;
    }
    Vec3 delta;
    VEC_Subtract(position, GetTrailPoint(chain, 0), &delta);
    s32 length = FX_Sqrt(MUL_FIXED12_ROUNDED(delta.z, delta.z) +
                         (MUL_FIXED12_ROUNDED(delta.x, delta.x) + MUL_FIXED12_ROUNDED(delta.y, delta.y)));
    if (length > 0x800) {
        PushTrailPoint(chain, position);
        length -= 0x800;
        chain->mFlags &= ~SEGMENT_CHAIN_OLD_END_EXTENDED;
    }
    return length;
}

void ExtendTrailTo(SegmentChain *chain, Vec3 *goal) {
    if (chain->mFlags & SEGMENT_CHAIN_FILL_TRAIL) {
        chain->mFlags &= ~SEGMENT_CHAIN_FILL_TRAIL;
        FillTrail(chain, goal);
        return;
    }
    Vec3 step;
    Vec3 point = *GetTrailPoint(chain, 0);
    VEC_Subtract(goal, &point, &step);
    s32 length = FX_Sqrt(MUL_FIXED12_ROUNDED(step.z, step.z) +
                         (MUL_FIXED12_ROUNDED(step.x, step.x) + MUL_FIXED12_ROUNDED(step.y, step.y)));
    if (length != 0 && length != 0) {
        u32 stepCount = length / 0x800;
        u32 i;
        VEC_Normalize(&step, &step);
        step.x >>= 1;
        step.y >>= 1;
        step.z >>= 1;
        for (i = 0; i < stepCount; i++) {
            point.x += step.x;
            point.y += step.y;
            point.z += step.z;
            PushTrailPoint(chain, &point);
        }
    }
}
