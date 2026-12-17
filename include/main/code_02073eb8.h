#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_02074ad4.h"

struct Unk020ea6d4 {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u8 pad_04[0xc];
};

extern Unk020ea6d4 data_020ea6d4[];
extern Unk020ea6d4 data_020ea6d8[];
extern Unk020ea6d4 data_020ea6dc[];
extern Unk020ea6d4 data_020ea6e0[];

extern u8 data_020eaf30[];
extern u8 data_020eaf4c[];
extern u8 data_020eaf64[];
extern u8 data_020eaf7c[];

void func_02073eb8(UnkStruct_02074ad4 *a, int b, signed char c);
void func_02074308(UnkStruct_02074ad4 *a);
void func_02074480(UnkStruct_02074ad4 *a);
void func_020745ec(UnkStruct_02074ad4 *a);
void func_020746f8(UnkStruct_02074ad4 *a);
void func_02074948();
void func_020749a4(UnkStruct_02074ad4 *a);
