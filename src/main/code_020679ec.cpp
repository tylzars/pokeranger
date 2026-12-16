#include "main/code_020679ec.h"

#pragma thumb off

Unk02066ea4 *func_020679ec(Unk02066ea4 *p) {
    s32 i;
    for (i = 0; i < 12; i++) {
        if (p[i].mUnk_34 == 0) {
            return &p[i];
        }
    }
    return 0;
}
