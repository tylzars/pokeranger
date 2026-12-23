#include "main/code_02044fa8.h"
#include "main/code_02044bd4.h"
#include "code_020c1504.h"
#include "fixed_vector_math_4.h"

#pragma thumb on

// Extends the oldest end of the trail toward the point; the owner is then moved along the trail.
void ExtendTrailOldEndTo(SegmentChain *chain, Vec3 *goal) {
    if (chain->mFlags & 0x40) {
        chain->mFlags &= ~0x40;
        FillTrail(chain, goal);
    }
    Vec3 step;
    Vec3 point = *GetOldestTrailPoint(chain);
    VEC_Subtract(goal, &point, &step);
    s32 length =
        FX_Sqrt(((s32) (((s64) step.z * step.z + 0x800) >> 12)) +
                (((s32) (((s64) step.x * step.x + 0x800) >> 12)) + ((s32) (((s64) step.y * step.y + 0x800) >> 12))));
    if (length != 0 && length != 0) {
        u32 stepCount = length / 0x800;
        u32 i;
        VEC_Normalize(&step, &step);
        step.x >>= 1;
        step.y >>= 1;
        step.z >>= 1;
        chain->mFlags |= 0x80;
        for (i = 0; i < stepCount; i++) {
            point.x += step.x;
            point.y += step.y;
            point.z += step.z;
            PushOldestTrailPoint(chain, &point);
        }
    }
}
