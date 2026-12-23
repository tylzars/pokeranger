#include "main/code_02026f58.h"
#include "main/code_0204307c.h"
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
        if (IsCharacterHandleValid(p) != 0) {
            UnkStruct_020346f0 *x;
            if (IsCharacterHandleValid(p) != 0) {
                x = (UnkStruct_020346f0 *) p->mUnk_00.mUnk_00;
            } else {
                x = t;
            }
            x->ResetCaptureCount();
            SetCharacterHandle(&p->mUnk_00, u);
        }
    }
    for (j = 0; j < 10; j++) {
        q = &a->mUnk_4d30[j];
        if (IsCharacterHandleValid(q) != 0) {
            SetCharacterHandle(&q->mUnk_00, v);
        }
    }
}

s32 func_02026f58(CaptureLine *a) {
    if (a->mUnk_e1f8 == 16) {
        return a->mUnk_1010 << 1;
    }
    return a->mUnk_1010;
}
