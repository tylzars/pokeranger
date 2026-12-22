#include "main/code_020450c4.h"
#include "main/code_02044bd4.h"
#include "code_020c1504.h"
#include "fixed_vector_math_4.h"

#pragma thumb on

// Adds the position once it is over half a unit from the newest point; returns the distance, less half a unit if added.
s32 RecordTrailPoint(Unk02044bd4 *chain, Vec3 *position) {
    if (chain->mUnk_65 & 0x40) {
        chain->mUnk_65 &= ~0x40;
        FillTrail(chain, position);
        return 0;
    }
    Vec3 delta;
    VEC_Subtract(position, func_02044bf0(chain, 0), &delta);
    s32 length = FX_Sqrt(
        ((s32) (((s64) delta.z * delta.z + 0x800) >> 12)) +
        (((s32) (((s64) delta.x * delta.x + 0x800) >> 12)) + ((s32) (((s64) delta.y * delta.y + 0x800) >> 12))));
    if (length > 0x800) {
        PushTrailPoint(chain, position);
        length -= 0x800;
        chain->mUnk_65 &= ~0x80;
    }
    return length;
}

void func_020450c4(Unk02044bd4 *chain, Vec3 *goal) {
    if (chain->mUnk_65 & 0x40) {
        chain->mUnk_65 &= ~0x40;
        FillTrail(chain, goal);
        return;
    }
    Vec3 step;
    Vec3 point = *func_02044bf0(chain, 0);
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
        for (i = 0; i < stepCount; i++) {
            point.x += step.x;
            point.y += step.y;
            point.z += step.z;
            PushTrailPoint(chain, &point);
        }
    }
}
