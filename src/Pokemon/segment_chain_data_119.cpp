#include "Pokemon/segment_chain_data_119.h"
#include "types.h"
#include "Sprite/billboard_anim_restart.h"
#include "Sprite/billboard_animator_reset.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Pokemon/segment_chain_alloc.h"
#include "Pokemon/segment_trail_points.h"

static const SegmentDef gHaganeilSegmentDefs[8] = {
    {0, {0}, 0x1b28, 0x10000}, {3, {0}, 0x1f40, 0xee48}, {0, {0}, 0x1f40, 0xdac0}, {3, {0}, 0x1f40, 0xc000},
    {0, {0}, 0x1c20, 0xafc8},  {3, {0}, 0x15e0, 0x9858}, {0, {0}, 0x1730, 0x7d00}, {2, {0}, 0x0bd0, 0x10000},
};
static SegmentHitAreaDef gHaganeilHitAreaDefs[7] = {
    {0x1600, 0x2328}, {0x1400, 0x2710}, {0x1400, 0x2710}, {0x1400, 0x2328}, {0x0c00, 0x1f40}, {0x0c00, 0x1770}, {0, 0},
};
static const SegmentChainData gHaganeilChainData = {8, 0, {0}, gHaganeilSegmentDefs, gHaganeilHitAreaDefs};

const SegmentChainData *GetHaganeilChainData() {
    return &gHaganeilChainData;
}
