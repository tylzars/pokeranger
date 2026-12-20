#include "main/code_020448bc.h"
#include "main/code_02003260.h"
#include "main/code_02016f20.h"
#include "main/code_02065784.h"
#include "main/code_02017a30.h"
#include "main/code_020147d4.h"
#include "main/code_02007bc4.h"
#include "main/code_02001afc.h"

#pragma thumb on

s32 func_020448bc(s32 a) {
    return *(s32 *) ((u8 *) data_020f18ac + a * 0x1340 + 0x60fc);
}

void func_020448d8(s32 a, UnkStruct_020346f0 *b) {
    func_02017244((Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + a * 0x1340), (Unk02003260A *) b);
}

void func_020448fc(s32 a) {
    func_02065784((Unk02065784 *) ((u8 *) data_020f44bc->mUnk_6f2c + 0x1948), a);
}

s32 func_02044920() {
    return *(s32 *) ((u8 *) data_020f18ac + 0x6ac4);
}
