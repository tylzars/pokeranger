#include "main/code_020b5e04.h"
#include "main/code_020b603c.h"
#include "main/code_020b56d0.h"
#include "main/code_020b567c.h"
#include "main/code_020b5d48.h"
#include "main/code_020b63d0.h"
#include "main/code_02001184.h"

#pragma optimize_for_size off
#pragma thumb off

static inline Unk020b5d48B *func_020b5e04_inline(Unk020b567c *const *l, s32 b) {
    Unk020b5d48B *n = (Unk020b5d48B *) (*l)->mUnk_04;
    if (n != 0) {
        do {
            if (n->mUnk_10 == b) {
                break;
            }
            n = n->mUnk_0c;
        } while (n != 0);
    }
    return n;
}

u32 func_020b5e04(Unk020b60f8 *a, s32 b, u32 c) {
    Unk020b5d48B *n;
    if ((a->mUnk_00 & 0x20) == 0) {
        if (c > 0x80) {
            c = 0x80;
        }
    }
    func_020b63d0((Unk020b63d0 *) a);
    n = func_020b5e04_inline(&data_020f5004, b);
    if (n == 0) {
        n = (Unk020b5d48B *) func_020b578c((Unk020b56d0 *) data_020f5004, c);
        if (n == 0) {
            return 0;
        }
        func_020b603c((Unk020b603c *) a, (Unk020b60f8C *) n, b, c);
    }
    n->mUnk_10 = b;
    func_020b64cc((Unk020b6494 *) n);
    a->mUnk_08 = (Unk020b60f8C *) n;
    return n->mUnk_04->mUnk_00;
}
