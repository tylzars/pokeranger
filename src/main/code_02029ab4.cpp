#include "main/code_02029ab4.h"
#include "main/code_020878ac.h"
#include "code_020c5034.h"
#include "code_020c4fd4.h"
#include "main/code_020b6508.h"

#pragma thumb off

void func_02029be8(Unk02029ab4 *a, void *b, u32 c) {
    if (a->mUnk_20 != 0 && (a->mUnk_28 & 0x40) == 0) {
        DC_FlushRange(b, c);
        func_020b6618(data_020f5008, 0x96, (s32) GX_LoadOBJ, (s32) b, a->mUnk_20->mUnk_00->mUnk_00, c);
    }
}

void func_02029b74(Unk02029ab4 *a, void *b, u32 c) {
    if (a->mUnk_20 != 0 && (a->mUnk_28 & 0x40) == 0) {
        DC_FlushRange(b, c);
        func_020b6618(data_020f5008, 0x96, (s32) GXS_LoadOBJ, (s32) b, a->mUnk_20->mUnk_00->mUnk_00, c);
    }
}

void func_02029b14(Unk02029ab4 *a, void *b, u32 c) {
    if (a->mUnk_24 != 0) {
        DC_FlushRange(b, c);
        func_020b6674(data_020f5008, 0x37, (s32) b, a->mUnk_24->mUnk_04->mUnk_00->mUnk_00, c);
    }
}

void func_02029ab4(Unk02029ab4 *a, void *b, u32 c) {
    if (a->mUnk_24 != 0) {
        DC_FlushRange(b, c);
        func_020b6674(data_020f5008, 0x68, (s32) b, a->mUnk_24->mUnk_04->mUnk_00->mUnk_00, c);
    }
}
