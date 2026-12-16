#include "main/code_020b5fcc.h"
#include "main/code_020b5c34.h"
#include "main/code_020b5d48.h"
#include "main/code_020b5ec0.h"

#pragma optimize_for_size off
#pragma thumb off

u32 func_020b5fcc(Unk020b60f8 *a, s32 b, s32 c, u32 d, Unk020b60f8B *e, s32 f) {
    if ((a->mUnk_00 & 2) != 0) {
        return func_020b5c34(a, b, c, d, e, f);
    } else if ((a->mUnk_00 & 1) != 0) {
        return func_020b5ec0(a, b, c, d, e, f);
    } else {
        return func_020b5d48(a, b, c, d, e, f);
    }
}
