#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_02003260.h"
#include "main/code_020027b8.h"

extern u8 data_020e4a10[];
extern u8 data_020e4a40[];
extern u8 data_020e4aa0[];
extern u8 data_020e4ad0[];

// Declared here until the code that defines them is added.
void *func_020062f8(void *a, s32 b, s32 c, s32 d, s32 e);
void *func_02006430(void *a, s32 b, s32 c, s32 d);

void func_020029a8(UnkStruct_02003b30 *a, Unk02003260A *b, s32 c, s32 d, s32 e);
void func_02002a0c(UnkStruct_02003b30 *a, Unk02003260A *b, s32 c, s32 d);
void func_02002a50(UnkStruct_02003b30 *a, Unk02003260A *b, Vec3 *c, s32 d);
void func_02002af4(UnkStruct_02003b30 *a, Unk02003260A *b, Vec3 *c);
void func_02002b94(UnkStruct_02003b30 *a, Unk02003260A *b, s32 c, s32 d);
void func_02002bcc(UnkStruct_02003b30 *a, Unk02003260A *b, Vec3 *c);
void func_02002c68(UnkStruct_02003b30 *a, Unk02003260A *b, Unk02003260A *c, s32 d);
void func_02002cd8(UnkStruct_02003b30 *a, Unk02003260A *b, Unk02003260A *c, s32 d);
void func_02002d48(UnkStruct_02003b30 *a, Unk02003260A *b, s32 c, s32 d);
void func_02002d98(UnkStruct_02003b30 *a, u32 b);
