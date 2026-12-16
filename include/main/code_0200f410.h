#pragma once

#include "types.h"
#include "main/code_02007bc4.h"
#include "main/code_02003260.h"
#include "main/code_02004000.h"
#include "main/code_020054e0.h"
#include "main/code_02012000.h"
#include "main/code_020140ac.h"
#include "main/code_020b132c.h"
#include "main/code_02006dbc.h"
#include "main/code_02006e80.h"
#include "main/code_02005420.h"
#include "main/code_02005450.h"
#include "main/code_020070c8.h"
#include "main/code_020071f8.h"
#include "main/code_020079b0.h"
#include "main/code_02007960.h"
#include "main/code_02013948.h"
#include "main/code_02017000.h"
#include "main/code_02064440.h"
#include "main/code_02004058.h"
#include "main/code_0200405c.h"
#include "main/code_02040018.h"
#include "main/code_020346f0.h"
#include "fixed_vector_math_4.h"
#include "code_020c1b28.h"

struct Unk0200f410 {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ const void *mUnk_04;
    /* 0x08 */ u8 pad_08[0x4];
};

extern Unk0200f410 data_020dc748[];
extern u8 data_020dc784[];

// Declared here until the code that defines them is added.
void func_02012c44(UnkStruct_02007bc4 *a);
void func_02011f04(UnkStruct_02007bc4 *a, void *b);
s32 func_02058a94(void *a);
s32 func_02058af4(void *a, s32 b);

void func_0200f410(UnkStruct_02007bc4 *a);
void func_0200f4cc(UnkStruct_02007bc4 *a);
void func_0200f50c(UnkStruct_02007bc4 *a);
void func_0200f54c(UnkStruct_02007bc4 *a);
void func_0200f594(UnkStruct_02007bc4 *a);
void func_0200f5d4(UnkStruct_02007bc4 *a);
void func_0200f628(UnkStruct_02007bc4 *a, Vec3 *b);
void func_0200f6fc(UnkStruct_02007bc4 *a, Vec3 *b);
void func_0200f7e0(UnkStruct_02007bc4 *a, Vec3 *b);
void func_0200f8b8(UnkStruct_02007bc4 *a);
void func_0200f8f8(UnkStruct_02007bc4 *a, Vec3 *b, s32 c);
void func_0200f984(UnkStruct_02007bc4 *a);
void func_0200f9dc(UnkStruct_02007bc4 *a, Vec3 *b, s32 c);
void func_0200fa74(UnkStruct_02007bc4 *a);
void func_0200facc(UnkStruct_02007bc4 *a, u32 b);
void func_0200fb18(UnkStruct_02007bc4 *a, u32 b);
void func_0200fb60(UnkStruct_02007bc4 *a);
void func_0200fba8(UnkStruct_02007bc4 *a);
void func_0200fbd8(UnkStruct_02007bc4 *a);
void func_0200fc10(UnkStruct_02007bc4 *a);
void func_0200fc48(UnkStruct_02007bc4 *a);
void func_0200fc80(UnkStruct_02007bc4 *a);
void func_0200fcb8(UnkStruct_02007bc4 *a);
void func_0200fcf8(UnkStruct_02007bc4 *a);
void func_0200fd50(UnkStruct_02007bc4 *a);
void func_0200fda4(UnkStruct_02007bc4 *a);
void func_0200fe80(UnkStruct_02007bc4 *a);
void func_0200ff9c(UnkStruct_02007bc4 *a);
void func_0200ffd8(UnkStruct_02007bc4 *a);
void func_0201001c(UnkStruct_02007bc4 *a);
void func_02010060(UnkStruct_02007bc4 *a);
void func_0201009c(UnkStruct_02007bc4 *a);
void func_020100d8(UnkStruct_02007bc4 *a);
void func_02010114(UnkStruct_02007bc4 *a);
void func_0201014c(UnkStruct_02007bc4 *a);
void func_02010184(UnkStruct_02007bc4 *a);
void func_020102b4(UnkStruct_02007bc4 *a);
void func_020102f4(UnkStruct_02007bc4 *a, s32 b, s32 c);
void func_0201044c(UnkStruct_02007bc4 *a);
void func_020104e4(Unk02003260I *a);
void func_02010514(Unk02003260I *a);
void func_02010534(Unk02003260I *a);
void func_02010554(UnkStruct_02007bc4 *a);
s32 func_02010558(UnkStruct_02007bc4 *a);
void func_02010564(UnkStruct_02007bc4 *a);
s32 func_020105f4(UnkStruct_02007bc4 *a, s32 b);
s32 func_02010700();
void func_02010718(UnkStruct_02007bc4 *a, s32 b);
void func_020107b0(UnkStruct_02007bc4 *a);
Vec3 func_020107c0(UnkStruct_02007bc4 *a);
void func_02010828();
