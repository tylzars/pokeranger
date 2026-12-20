#include "ov015/code_0210a1c0.h"
#include "main/code_020b3b5c.h"

s32 func_ov015_0210a1c0(u8 *p) {
    if (*(u16 *) (p + 10) == GetCRC16(0, p + p[12], *(u32 *) (p + 12) >> 8)) {
        return 1;
    }
    return 0;
}
