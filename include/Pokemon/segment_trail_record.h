#pragma once

#include "types.h"
#include "Pokemon/segment_trail_points.h"

void ExtendTrailTo(SegmentChain *chain, Vec3 *goal);
s32 RecordTrailPoint(SegmentChain *chain, Vec3 *position);
