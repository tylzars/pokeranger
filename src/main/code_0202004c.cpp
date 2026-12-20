#include "main/code_0202004c.h"
#include "main/code_0201f8d4.h"

void func_0202004c() {
    s32 i;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    Unk0202004c *p;

    a = 0;
    b = 0;
    for (i = 0; i < 2; i++) {
        p = &((Unk0202004c *) &data_020f194c)[i];
        if (p->mUnk_04 == 1) {
            c = a;
        } else if (p->mUnk_04 == 2) {
            c = 0x1000;
        } else {
            continue;
        }
        if (p->mUnk_14 > 0) {
            p->mUnk_14--;
        } else {
            p->mUnk_10++;
        }
        d = p->mUnk_12;
        if (p->mUnk_10 < d) {
            e = p->mUnk_08;
            d = e + p->mUnk_10 * ((c - e) / d);
            if (d < 0) {
                d = b;
            } else if (d > 0x1000) {
                d = 0x1000;
            }
            p->mUnk_0c = d;
        } else {
            p->mUnk_10 = d;
            p->mUnk_0c = c;
        }
    }
}
