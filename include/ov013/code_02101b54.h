#pragma once

#include "types.h"
#include "ov013/unk_types.h"
#include "ov013/code_02100398.h"
#include "main/code_020295fc.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_0202a088.h"
#include "main/code_02074ad4.h"
#include "main/code_0208de18.h"
#include "main/code_0208e160.h"
#include "main/code_0208e140.h"
#include "main/code_0208fcd0.h"
#include "main/code_020b4f84.h"
#include "main/code_020b5148.h"
#include "code_020cbe2c.h"

#include "main/code_02097f74.h"
#include "main/code_020147d4.h"
extern u8 data_ov013_02107f94[];
void func_ov013_02101ff8(UnkStruct_021033d4 *a, u32 b, s32 c, s32 d, u8 e);
extern u8 data_ov013_02107f48[];
extern u8 data_ov013_02107f64[];
extern u8 data_ov013_02107f7c[];

static inline u32 func_ov013_02101c6c_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}
