#include "ov015/code_0210a338.h"
#include "code_020c7d94.h"
#include "registers.h"

u32 func_ov015_0210a338() {
    u16 a = reg_GX_VCOUNT;
    u32 t = OS_GetTick();
    return ((t + a) & ~1) + 1;
}
