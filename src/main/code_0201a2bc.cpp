#include "main/code_0201a2bc.h"

u64 func_0201a2bc(Unk0201a2bc *a, u32 b) {
    u32 t = b & 0xfffff;
    if ((b & 0xf0000000) == 0x10000000) {
        return *(u64 *) &a->mUnk_7c[t];
    }
    return 0;
}
