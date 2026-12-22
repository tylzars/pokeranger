#pragma once

#include "types.h"
#include "sound_archive_load.h"
#include "main/code_020b44a0.h"

class ModeCommu;

extern char data_ov013_02107f94[];

void func_ov013_02101ff8(ModeCommu *a, u32 b, s32 c, s32 d, u32 e);
void func_ov013_02101ff8(ModeCommu *a, u32 b, s32 c, s32 d, u32 e);

extern char data_ov013_02107f48[];
extern char data_ov013_02107f64[];
extern char data_ov013_02107f7c[];

static inline u32 func_ov013_02101c6c_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void func_ov013_02101b54(ModeCommu *a);
void func_ov013_02101b94(ModeCommu *a);
void func_ov013_02101bc8(ModeCommu *a);
void func_ov013_02101c38(ModeCommu *a, s32 b, s32 c);
void func_ov013_02101c6c(ModeCommu *a);
void func_ov013_02101d70(ModeCommu *a);
