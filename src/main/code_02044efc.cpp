#include "main/code_02044efc.h"
#include "main/code_020450c4.h"
#include "main/code_020452c4.h"
#include "main/code_02045564.h"

#pragma thumb on

// The first trail zigzags in from +x to the start point, so the chain begins laid out on that side.
void LayOutStartTrail(SegmentChain *chain, Vec3 *start) {
    Vec3 point = *start;
    u32 i;
    int j;
    point.z += 0x100;
    point.x += 0x18000;
    ExtendTrailTo(chain, &point);
    point.x -= 0x11000;
    point.z += 0x1000;
    ExtendTrailTo(chain, &point);
    point.x -= 0x3000;
    point.z -= 0x2000;
    ExtendTrailTo(chain, &point);
    point.x -= 0x4000;
    point.z += 0x1000;
    ExtendTrailTo(chain, &point);
    j = 0;
    for (i = 0; i < 2; i++) {
        PlaceSegmentsAlongTrail(chain);
        AnimateSegmentChain(chain, j);
    }
}
