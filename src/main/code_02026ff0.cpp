#include "main/code_02026ff0.h"
#include "main/code_02022808.h"
#include "main/code_02007818.h"

void func_02026ff0(CaptureLine *a, void *b) {
    s32 i;
    s32 j;
    s32 t = 0;
    Unk02003260A *u = 0;
    s32 v = 0;
    Unk02003260A *w = 0;
    Unk02026ff0B *p;
    Unk02026ff0B *q;

    for (i = 0; i < 10; i++) {
        p = &a->mUnk_4cb8[i];
        if (IsCharacterHandleValid(p) != 0) {
            s32 x;
            if (IsCharacterHandleValid(p) != 0) {
                x = (s32) p->mUnk_00.mUnk_00;
            } else {
                x = t;
            }
            if ((s32) b == x) {
                SetCharacterHandle(&p->mUnk_00, u);
            }
        }
    }
    for (j = 0; j < 10; j++) {
        q = &a->mUnk_4d30[j];
        if (IsCharacterHandleValid(q) != 0) {
            s32 x;
            if (IsCharacterHandleValid(q) != 0) {
                x = (s32) q->mUnk_00.mUnk_00;
            } else {
                x = v;
            }
            if ((s32) b == x) {
                SetCharacterHandle(&q->mUnk_00, w);
            }
        }
    }
}
