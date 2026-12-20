#include "ov009/code_020fa3a0_ov009.h"
#include "main/code_020346f0.h"
#include "registers.h"

void func_ov009_020fa4fc() {
    reg_G3_POLYGON_ATTR = 0x1f00c0;
    reg_G3_COLOR = 0;
    reg_G3_BEGIN_VTXS = 1;
    reg_G3_VTX_16 = 0xf000f000;
    reg_G3_VTX_16 = 0;
    reg_G3_VTX_XY = 0xf0001000;
    reg_G3_VTX_XY = 0x10001000;
    reg_G3_VTX_XY = 0x1000f000;
    reg_G3_END_VTXS = 0;
}

UnkStruct_020fb614::~UnkStruct_020fb614() {
    data_020f18c8->vfunc_85(0);
}

UnkStruct_020fb628::~UnkStruct_020fb628() {}
