#include "main/code_0208e938.h"
#include "main/code_0208f6ec.h"
#include "main/code_0208f7d4.h"
#include "main/code_0208eac8.h"

#pragma thumb on

void func_0208e938(UnkStruct_0208eebc *a, s32 b, s32 c, s32 d, signed char e, signed char f, signed char g) {
    s32 h;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    UnkStruct_0208802cD *p;
    if (b != 0) {
        h = func_0208eac8(a, b);
    } else {
        h = -1;
    }
    j = 0;
    k = 0;
    for (i = 0; i < 9; i++) {
        p = a->mUnk_48[i];
        if (p != 0) {
            if (i == h) {
                if (a->mUnk_44 != 0) {
                    l = a->mUnk_44->mUnk_04->mUnk_00->mUnk_00 / (((u8 *) a->mUnk_44->mUnk_04)[5] * 2);
                } else {
                    l = j;
                }
                func_0208f6ec((Unk0208f6ec *) p, *OFFSET_PTR(s8, &e, 0), (signed char) l, *OFFSET_PTR(s8, &f, 0),
                              *OFFSET_PTR(s8, &g, 0));
                if (a->mUnk_48[i]->mUnk_cc1 == 1) {
                    a->mUnk_48[i]->mUnk_ca0 = c;
                }
                if (c == 3) {
                    func_0208f7d4(a->mUnk_48[i], 30, 8);
                } else if (c == 7) {
                    func_0208f7d4(a->mUnk_48[i], 9, k);
                } else {
                    func_0208f7d4(a->mUnk_48[i], 8, 8);
                }
            } else {
                if (p->mUnk_cc1 == 1) {
                    p->mUnk_ca0 = d;
                }
                func_0208f7d4(a->mUnk_48[i], 8, 1);
            }
        }
    }
}
