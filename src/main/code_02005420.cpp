#include "main/code_02005420.h"

#pragma thumb on

s32 func_02005420(CachedDataFileRef *a, Billboard *b, const void *c, const Unk020054e0B *d, s32 e, Unk02007048B **f,
                  u8 g) {
    if (func_020054e0(a, c, d, e, f) != 0) {
        func_02005450(b, f, e, g);
        return 1;
    }
    return 0;
}
