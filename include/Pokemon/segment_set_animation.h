#pragma once

#include "types.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Sprite/billboard_animator_reset.h"
#include "Pokemon/segment_trail_points.h"

void SetSegmentAnimation(SegmentChain *chain, s32 animSet, s32 index, BOOL advance);
