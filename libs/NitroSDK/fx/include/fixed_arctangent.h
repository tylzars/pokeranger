#pragma once

#include "types.h"
#include "fixed_divide_and_square_root.h"

#ifdef __cplusplus
extern "C" {
#endif

s16 FX_Atan2(s32 y, s32 x);
u16 FX_Atan2Idx(fx32 y, fx32 x);

#ifdef __cplusplus
}
#endif
