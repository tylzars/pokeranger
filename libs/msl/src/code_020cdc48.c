#include "code_020cdc48.h"

s32 PXI_SendWordByFifo(s32 fifotag, u32 data, s32 err);

// non-matching: size: ldmfd sp!, {pc} vs ldmfd sp!, {lr} then bx lr; 4 bytes smaller
s32 func_020cdc48(u32 a) {
    return PXI_SendWordByFifo(9, a | 0x03004000, 0) >= 0 ? 1 : 0;
}
