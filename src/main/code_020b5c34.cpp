#include "main/code_020b5c34.h"
#include "main/code_020b5504.h"

#pragma optimize_for_size off
#pragma thumb off

u32 func_020b5c34(Unk020b60f8 *a, s32 b, s32 c, u32 d, Unk020b60f8B *e, s32 f) {
    Unk020b5504B *g = a->mUnk_04;
    if (g == 0) {
        return 0;
    }
    func_020b60f8(a, g, b, c, d, e, f);
    return g->mUnk_04->mUnk_00;
}
