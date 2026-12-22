#include "main/code_020459f0.h"
#include "main/code_02045748.h"

static const Unk02045748C data_020dd8fc[8] = {
    {0, {0}, 0x1b28, 0x10000}, {3, {0}, 0x1f40, 0xee48}, {0, {0}, 0x1f40, 0xdac0}, {3, {0}, 0x1f40, 0xc000},
    {0, {0}, 0x1c20, 0xafc8},  {3, {0}, 0x15e0, 0x9858}, {0, {0}, 0x1730, 0x7d00}, {2, {0}, 0x0bd0, 0x10000},
};
static Unk02045748E data_020e6a3c[7] = {
    {0x1600, 0x2328}, {0x1400, 0x2710}, {0x1400, 0x2710}, {0x1400, 0x2328}, {0x0c00, 0x1f40}, {0x0c00, 0x1770}, {0, 0},
};
static const Unk02045748D data_020dd8ec = {8, 0, {0}, data_020dd8fc, data_020e6a3c};

const Unk02045748D *func_020459f0() {
    return &data_020dd8ec;
}
