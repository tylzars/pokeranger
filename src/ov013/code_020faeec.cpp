#include "ov013/code_020faeec.h"
#include "registers.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_020fa3a0_ov013.h"

#pragma thumb on
void func_ov013_020faeec(UnkStruct_021033d4 *a) {
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
    a->func_ov013_020fafb4(0);
    a->func_ov013_020fa420(0x001d101a, 20);
    a->mUnk_b678.func_ov013_02106840(1);
}
