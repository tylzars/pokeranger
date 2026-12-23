#pragma once

#include "types.h"
#include "Pokemon/segment_set_animation.h"

s32 ComputeOctant(s32 vecX, s32 vecZ);
void AnimateSegmentChain(SegmentChain *chain, s32 animKind);
