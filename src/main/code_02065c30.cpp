#include "main/code_02065c30.h"
#include "main/code_0206672c.h"
#include "main/code_0201dba4.h"

#pragma thumb off

// non-matching: regs: the mla result is in r3 and the add #12 result in r0, not r0 and r3; the later loads use r0
void func_02065c30(Unk020f458c *a, u32 b) {
    u32 i;
    s32 *c;
    for (i = 0; i < 8; i++, b >>= 1) {
        if (b & 1) {
            if (func_0206672c(i) == 2) {
                if (func_0206675c(i) == 2) {
                    func_02066744(i, 4);
                } else if (func_0206675c(i) == 1) {
                    c = &data_020f4590[i].mUnk_0c;
                    *c = c[4] - *c;
                    func_02066744(i, 4);
                }
            }
        }
    }
}

// non-matching: regs: the mla result is in r3 and the add #12 result in r0, not r0 and r3; the later loads use r0
void func_02065ccc(Unk020f458c *a, u32 b) {
    u32 i;
    s32 *c;
    for (i = 0; i < 8; i++, b >>= 1) {
        if (b & 1) {
            if (func_0206672c(i) == 2) {
                if (func_0206675c(i) == 0) {
                    func_02066744(i, 1);
                } else if (func_0206675c(i) == 4) {
                    c = &data_020f4590[i].mUnk_0c;
                    *c = c[4] - *c;
                    func_02066744(i, 1);
                }
            }
        }
    }
}
