#include "main/code_020459f0.h"
#include "main/code_02045748.h"

static const Unk02045748C gKind119SegmentDefs[8] = {
    {0, {0}, 0x1b28, 0x10000}, {3, {0}, 0x1f40, 0xee48}, {0, {0}, 0x1f40, 0xdac0}, {3, {0}, 0x1f40, 0xc000},
    {0, {0}, 0x1c20, 0xafc8},  {3, {0}, 0x15e0, 0x9858}, {0, {0}, 0x1730, 0x7d00}, {2, {0}, 0x0bd0, 0x10000},
};
static Unk02045748E gKind119HitAreaDefs[7] = {
    {0x1600, 0x2328}, {0x1400, 0x2710}, {0x1400, 0x2710}, {0x1400, 0x2328}, {0x0c00, 0x1f40}, {0x0c00, 0x1770}, {0, 0},
};
static const Unk02045748D gKind119ChainData = {8, 0, {0}, gKind119SegmentDefs, gKind119HitAreaDefs};

const Unk02045748D *GetKind119ChainData() {
    return &gKind119ChainData;
}
