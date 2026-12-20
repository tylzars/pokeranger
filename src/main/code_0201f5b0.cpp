#include "main/code_0201f150.h"
#include "main/code_020b6714.h"
#include "main/code_02062280.h"

#pragma thumb on

void UnkStruct_0201ee4c::func_v3(s32 a, s32 b) {
    func_020b6674(data_020f5008, 102, a, 0, b);
}

void UnkStruct_0201ee4c::func_v2(s32 a, s32 b) {
    ((u8 *) &reg_G2S_DB_MOSAIC)[1] = a | (b << 4);
}
