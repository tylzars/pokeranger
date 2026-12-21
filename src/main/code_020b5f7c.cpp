#include "main/code_020b5f7c.h"
#include "main/code_020b5bec.h"
#include "main/code_020b5e04.h"
#include "main/code_020b5c8c.h"

#pragma thumb off
#pragma optimize_for_size off

u32 func_020b5f7c(Unk020b60f8 *a, s32 b, u32 c) {
    u32 d = a->mUnk_00;

    if ((d & 0x20) == 0) {
        if (c > 0x80) {
            c = 0x80;
        }
    }
    if ((d & 2) != 0) {
        return func_020b5bec(a, b, c);
    }
    if ((d & 1) != 0) {
        return func_020b5e04(a, b, c);
    }
    return func_020b5c8c(a, b, c);
}
