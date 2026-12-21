#include "main/code_020b5d48.h"
#include "main/code_020b589c.h"
#include "main/code_020b641c.h"
#include "main/code_020b567c.h"
#include "main/code_020b60f8.h"
#include "main/code_02001184.h"

#pragma thumb off
#pragma optimize_for_size off

static inline Unk020b5d48B *func_020b5d48_inline(Unk020b567c *const *l, s32 b) {
    Unk020b5d48B *n = (Unk020b5d48B *) (*l)->mUnk_00;
    if (n != 0) {
        do {
            if (n->mUnk_10 == b) {
                break;
            }
            n = n->mUnk_08;
        } while (n != 0);
    }
    return n;
}

u32 func_020b5d48(Unk020b60f8 *a, s32 b, s32 c, u32 d, Unk020b60f8B *e, s32 f) {
    Unk020b5d48B *n;
    func_020b641c((Unk020b63d0 *) a);
    n = func_020b5d48_inline(&data_020f5004, c);
    if (n == 0) {
        n = (Unk020b5d48B *) func_020b589c((Unk020b56d0 *) data_020f5004, d);
        if (n == 0) {
            return 0;
        }
        func_020b60f8(a, (Unk020b60f8C *) n, b, c, d, e, f);
    }
    n->mUnk_10 = c;
    func_020b64cc((Unk020b6494 *) n);
    a->mUnk_04 = (Unk020b60f8C *) n;
    return n->mUnk_04->mUnk_00;
}
