#include "main/code_0206a318.h"

#pragma thumb off

static s32 data_020e846c = 1;

Unk0206a318B *func_0206a318(Unk0206a318 *p) {
    u32 i;
    u32 n = p->mUnk_1a;
    for (i = 0; i < n; i++) {
        if (p->mUnk_04[i].mUnk_00 == 0) {
            s32 v = data_020e846c++;
            if (data_020e846c == 0) {
                data_020e846c++;
            }
            p->mUnk_04[i].mUnk_4c = v;
            return &p->mUnk_04[i];
        }
    }
    return 0;
}
