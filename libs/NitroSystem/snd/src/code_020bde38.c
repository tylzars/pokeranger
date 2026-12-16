#include "code_020bde38.h"
#include "main/unk_c_types.h"

u32 func_020bde38(u32 a) {
    Unk020f5a6cB *p = sCurrent->mUnk_80;

    if (a >= p->mUnk_08) {
        return 0;
    }
    return p->mUnk_0c[a].mUnk_00;
}
