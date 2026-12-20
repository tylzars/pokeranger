#include "main/code_020b2760.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"

#pragma thumb off

inline UnkStruct_02000dc8::UnkStruct_02000dc8() {}

inline UnkStruct_0200103c::UnkStruct_0200103c() {
    mUnk_04 = 0;
    mUnk_08 = 0;
    mUnk_0c = 0;
}

UnkStruct_02000d88::UnkStruct_02000d88(u32 *a, s32 b) : mUnk_14(0), mUnk_18(0), mUnk_1c(0) {
    UnkStruct_020b2690 *d = func_020b26b0(data_020f1864, (u32) a, b, &data_020f1864->mUnk_04);
    func_v5((Unk02001378B *) ((u8 *) d + 16));
}
