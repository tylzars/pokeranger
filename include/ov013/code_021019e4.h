#pragma once

#include "types.h"

#include "sound_archive_load.h"
#include "main/code_020b44a0.h"

extern char data_ov013_02107f94[];

extern char data_ov013_02107f48[];
extern char data_ov013_02107f64[];
extern char data_ov013_02107f7c[];

static inline u32 func_ov013_02101c6c_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

extern char data_ov013_02107fb4[];
extern char data_ov013_02107fd4[];
extern char data_ov013_02107ff4[];
extern char data_ov013_02108014[];
extern char data_ov013_02108030[];
extern char data_ov013_0210734c[];
extern char data_ov013_02107368[];
extern char data_ov013_02108068[];

struct Unk021074ac {
    /* 00 */ const char *mUnk_00;
    /* 04 */ const char *mUnk_04;
};

extern Unk021074ac data_ov013_021074ac[];
