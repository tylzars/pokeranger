#include "main/code_02017b34.h"
#include "main/code_02003260.h"
#include "main/code_02007bc4.h"
#include "main/code_0206549c.h"

#pragma thumb on

UnkStruct_02007bc4 *func_02017b74(Unk02017a30 *a, u32 b) {
    if (func_02007818((u8 *) &a->mUnk_24[b] + 4)) {
        return a->mUnk_24[b].mUnk_04.mUnk_00;
    }
    return 0;
}

UnkStruct_02007bc4 *func_02017b34(Unk02017a30 *a) {
    u32 i = 0;
    u32 n = a->mUnk_20;
    for (; i < n; i++) {
        if (a->mUnk_24[i].mUnk_00 == 2) {
            if (func_02007818((u8 *) &a->mUnk_24[i] + 4)) {
                return a->mUnk_24[i].mUnk_04.mUnk_00;
            }
            return 0;
        }
    }
    return 0;
}
