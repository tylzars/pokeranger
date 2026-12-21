#pragma once

#include "types.h"
#include "sound_archive_load.h"
#include "main/code_020b44a0.h"

class UnkStruct_021033d4;

extern u8 data_ov013_02107f94[];

void func_ov013_02101ff8(UnkStruct_021033d4 *a, u32 b, s32 c, s32 d, u32 e);
void func_ov013_02101ff8(UnkStruct_021033d4 *a, u32 b, s32 c, s32 d, u32 e);

extern u8 data_ov013_02107f48[];
extern u8 data_ov013_02107f64[];
extern u8 data_ov013_02107f7c[];

static inline u32 func_ov013_02101c6c_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void func_ov013_0210214c(UnkStruct_021033d4 *a);
void func_ov013_02101b54(UnkStruct_021033d4 *a);
void func_ov013_02101b94(UnkStruct_021033d4 *a);
void func_ov013_02101bc8(UnkStruct_021033d4 *a);
void func_ov013_02101c38(UnkStruct_021033d4 *a, s32 b, s32 c);
void func_ov013_02101c6c(UnkStruct_021033d4 *a);
void func_ov013_02101d70(UnkStruct_021033d4 *a);
