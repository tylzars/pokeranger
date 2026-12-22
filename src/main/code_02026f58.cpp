#include "main/code_02026f58.h"
#include "main/code_020441fc.h"
#include "main/code_02026ff0.h"
#include "main/code_02007818.h"

void func_02026f78(CaptureLine *a) {
    s32 i;
    s32 j;
    UnkStruct_020346f0 *t = 0;
    Unk02003260A *u = 0;
    Unk02003260A *v = 0;
    Unk02026ff0B *p;
    Unk02026ff0B *q;
    for (i = 0; i < 10; i++) {
        p = &a->mUnk_4cb8[i];
        if (func_02007818(p) != 0) {
            UnkStruct_020346f0 *x;
            if (func_02007818(p) != 0) {
                x = (UnkStruct_020346f0 *) p->mUnk_00.mUnk_00;
            } else {
                x = t;
            }
            x->func_020441fc();
            func_02007830(&p->mUnk_00, u);
        }
    }
    for (j = 0; j < 10; j++) {
        q = &a->mUnk_4d30[j];
        if (func_02007818(q) != 0) {
            func_02007830(&q->mUnk_00, v);
        }
    }
}

s32 func_02026f58(CaptureLine *a) {
    if (a->mUnk_e1f8 == 16) {
        return a->mUnk_1010 << 1;
    }
    return a->mUnk_1010;
}
