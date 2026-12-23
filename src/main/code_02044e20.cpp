#include "main/code_02044e20.h"
#include "main/code_02045564.h"

#pragma thumb on

void SampleTrail(SegmentChain *chain, s32 *distance, Vec3 *outPosition, s32 *outOctant) {
    s32 behind = *distance - *(s32 *) ((u8 *) chain + 0x60);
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
        s64 product;
        product = (s64) span.x * fraction;
        outPosition->x += (s32) ((product + 0x800) >> 12) * 2;
        product = (s64) span.y * fraction;
        outPosition->y += (s32) ((product + 0x800) >> 12) * 2;
        product = (s64) span.z * fraction;
        outPosition->z += (s32) ((product + 0x800) >> 12) * 2;
    }
}
