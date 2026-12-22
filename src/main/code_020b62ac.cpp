#include "main/code_020b62ac.h"
#include "main/code_020b589c.h"
#include "main/code_020b6494.h"
#include "main/code_020b567c.h"
#include "main/code_02001184.h"

#pragma thumb off

u32 func_020b62ac(Unk020b62ac *a, u32 b, u32 c) {
    Unk020b5d48B *n;
    if ((a->mUnk_00 & 0x20) == 0) {
        if (c > 0x80) {
            c = 0x80;
        }
    }
    func_020b6468((Unk02007558 *) a);
    if (b != 0 && a->mUnk_04 == 0) {
        if ((a->mUnk_00 & 1) != 0) {
            n = func_020b5958((Unk020b56d0 *) data_020f5004, b);
        } else {
            n = func_020b589c((Unk020b56d0 *) data_020f5004, b);
        }
        if (n == 0) {
            return 0;
        }
        a->mUnk_04 = n;
        func_020b64cc((Unk020b6494 *) n);
    }
    if (c != 0 && a->mUnk_08 == 0) {
        if ((a->mUnk_00 & 1) != 0) {
            n = func_020b578c((Unk020b56d0 *) data_020f5004, c);
        } else {
            n = func_020b56d0((Unk020b56d0 *) data_020f5004, c);
        }
        if (n == 0) {
            return 0;
        }
        a->mUnk_08 = n;
        func_020b64cc((Unk020b6494 *) n);
    }
    a->mUnk_00 |= 2;
    return 1;
}
