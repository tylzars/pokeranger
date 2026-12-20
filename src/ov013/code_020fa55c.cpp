#include "ov013/code_020fa55c.h"
#include "main/code_020d579c.h"
#include "main/code_020d59ac.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_020fa3a0_ov013.h"

s32 UnkStruct_021033d4::func_ov013_020fa55c(u8 *a) {
    char b[16];
    s32 r;
    u32 i;
    func_020d59ac((u8 *) b, func_020d579c(a, 48));
    i = r = 0;
    for (; i < 10; i++) {
        s32 c = b[i];
        if (c < 48 || c > 57) {
            break;
        }
        r = r * 10 + (c - 48);
    }
    return r - 1;
}
