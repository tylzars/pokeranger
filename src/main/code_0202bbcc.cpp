#include "main/code_0202bbcc.h"
#include "main/code_020878ac.h"
#include "main/code_020b6508.h"

#pragma thumb off

void func_0202bbcc(Unk0202ba08 *a, u32 b, void *c, u32 d) {
    DC_FlushRange(c, d);
    if ((a->mUnk_14 & 2) || b >= 4) {
        func_020b6674(data_020f5008, 103, (s32) c, (*a->mUnk_0c)->mUnk_00, d);
    } else {
        func_020b6674(data_020f5008, 54, (s32) c, (*a->mUnk_0c)->mUnk_00, d);
    }
}
