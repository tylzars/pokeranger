#include "main/code_020b5c8c.h"
#include "main/code_020b603c.h"
#include "main/code_020b56d0.h"
#include "main/code_020b567c.h"
#include "main/code_020b5d48.h"
#include "main/code_020b63d0.h"
#include "main/code_02001184.h"

#pragma optimize_for_size off
#pragma thumb off

// non-matching: size: the pool word for data_020f5004 is loaded a second time before the call at +0x68, which here
// reuses r0; the compare at +0x44 loads into r0, not r1; 8 bytes smaller
u32 func_020b5c8c(Unk020b60f8 *a, s32 b, u32 c) {
    Unk020b5d48B *n;
    if ((a->mUnk_00 & 0x20) == 0) {
        if (c > 0x80) {
            c = 0x80;
        }
    }
    func_020b63d0((Unk020b63d0 *) a);
    n = (Unk020b5d48B *) data_020f5004->mUnk_04;
    if (n != 0) {
        do {
            if (n->mUnk_10 == b) {
                break;
            }
            n = n->mUnk_08;
        } while (n != 0);
    }
    if (n == 0) {
        n = (Unk020b5d48B *) func_020b56d0((Unk020b56d0 *) data_020f5004, c);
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
