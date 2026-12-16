#pragma once

#include "types.h"
#include "main/code_02007bc4.h"

struct Unk020dc87c {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ u8 pad_04[0x24];
};

struct Unk020dc890 {
    /* 0x00 */ u16 mUnk_00[20];
};

extern Unk020dc87c data_020dc87c[];
extern Unk020dc87c data_020dc880[];
extern Unk020dc87c data_020dc888[];
extern Unk020dc87c data_020dc88c[];
extern Unk020dc890 data_020dc890[];
extern Unk020dc87c data_020dc89c[];
extern Unk020dc890 data_020dc8a0[];

extern UnkStruct_T data_020dcd58[];
extern UnkStruct_T data_020dcd59[];
extern UnkStruct_T data_020dcd67[];

void func_02013eb4(UnkStruct_02007bc4 *a);
void func_02013edc(UnkStruct_02007bc4 *a);
s32 func_02013ef0(UnkStruct_02007bc4 *a);
s32 func_02013f54(UnkStruct_02007bc4 *a, s32 b);
s32 func_02013f6c(UnkStruct_02007bc4 *a);
s32 func_02013f80(UnkStruct_02007bc4 *a);
s32 func_02013fdc(UnkStruct_02007bc4 *a);
s32 func_02014038(UnkStruct_02007bc4 *a);
void func_02014094(UnkStruct_02007bc4 *a, s32 b);
