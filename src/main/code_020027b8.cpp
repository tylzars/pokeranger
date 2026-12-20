#include "main/code_020027b8.h"
#include "main/code_02006e80.h"
#include "main/code_0200298c.h"
#include "main/code_020028f4.h"
#include "main/code_02007818.h"

#pragma thumb on

// non-matching: pool, order: the constructor call at +0xe6 is preceded by cmp r4, #0 / beq.n; 4 bytes larger
Unk020027b8 *func_020027b8(void *a, s32 b) {
    Unk020027b8 *p;
    UnkStruct_020028f4 *q;
    Unk0200298c c;
    if (b == 0x8000) {
        p = (Unk020027b8 *) func_02003878(data_020f1884);
        if (p != 0) {
            p->mUnk_00 = data_020e48a8;
            p->mUnk_04 = 1;
            p->mUnk_00 = data_020e480c;
        }
        return p;
    } else if (b == 0x8001) {
        p = (Unk020027b8 *) func_02003878(data_020f1884);
        if (p != 0) {
            p->mUnk_00 = data_020e48a8;
            p->mUnk_04 = 1;
            p->mUnk_00 = data_020e4b00;
            p->mUnk_08 = 0;
            p->mUnk_0c = 0;
            p->mUnk_14 = 0;
            p->mUnk_18 = 0x3244;
            p->mUnk_1c = 1;
            p->mUnk_1d = 0;
            p->mUnk_1e = 0;
            p->mUnk_10 = 0x3244;
            p->mUnk_00 = data_020ef120;
            p->mUnk_20[0] = 1;
            *(s32 *) &p->mUnk_20[4] = 0;
        }
        return p;
    } else if (b == 0x8002) {
        p = (Unk020027b8 *) func_02003878(data_020f1884);
        if (p != 0) {
            p->mUnk_00 = data_020e48a8;
            p->mUnk_04 = 1;
            p->mUnk_00 = data_020e4b00;
            p->mUnk_08 = 0;
            p->mUnk_0c = 0;
            p->mUnk_14 = 0;
            p->mUnk_18 = 0x3244;
            p->mUnk_1c = 1;
            p->mUnk_1d = 0;
            p->mUnk_1e = 0;
            p->mUnk_10 = 0;
            p->mUnk_00 = data_020e4b60;
            *(s32 *) &p->mUnk_20[0] = 0;
            p->mUnk_28 = 0;
            func_02007830((Unk02003260G *) p->mUnk_20, 0);
            p->mUnk_00 = data_020ef180;
            p->mUnk_29 = 0;
            p->mUnk_2a = 0;
        }
        return p;
    } else if (b == 0x8003) {
        q = (UnkStruct_020028f4 *) func_02003878(data_020f1884);
        if (q != 0) {
            func_0200298c(&c);
            new (q) UnkStruct_020028f4((Unk020067acB *) &c, 1);
            *(const void **) q = data_020ef150;
            *((u8 *) q + 0x5c) = 1;
            *((u8 *) q + 0x50) = 1;
        }
        return (Unk020027b8 *) q;
    }
    return 0;
}
