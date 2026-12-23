#include "main/code_02044e20.h"
#include "main/code_02045564.h"

#pragma thumb on

// Interpolates the trail at a distance, half a unit per point, and gives the octant toward the older one.
void SampleTrail(SegmentChain *chain, s32 *distance, Vec3 *outPosition, s32 *outOctant) {
    s32 behind = *distance - chain->mHeadDistance;
    s32 index = behind >> 11;
    s32 fraction = behind & 0x7ff;
    Vec3 *newer = GetTrailPoint(chain, index);
    *outPosition = *newer;
    Vec3 span = *GetTrailPoint(chain, index + 1);
    span.x -= outPosition->x;
    span.y -= outPosition->y;
    span.z -= outPosition->z;
    *outOctant = ComputeOctant(span.x, span.z);
    if (fraction != 0) {
        outPosition->x += MUL_FIXED12_ROUNDED(span.x, fraction) * 2;
        outPosition->y += MUL_FIXED12_ROUNDED(span.y, fraction) * 2;
        outPosition->z += MUL_FIXED12_ROUNDED(span.z, fraction) * 2;
    }
}
