#include "main/code_02047be0.h"
#include "main/code_02017b9c.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"

#pragma thumb off

void func_02047c34(void *a, s32 b, u32 c) {
    func_02017b9c(&data_020f18ac->mUnk_60dc[b], c);
}

void func_02047be0(void *a, s32 b) {
    u32 i;
    s32 o = b * 0x1340;
    for (i = 0; i < ((Unk02017a30 *) ((u8 *) data_020f18ac->mUnk_60dc + o))->mUnk_20; i++) {
        func_02047c34(a, b, i);
    }
}
