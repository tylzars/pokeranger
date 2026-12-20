#include "main/code_02047acc.h"
#include "main/code_02003260.h"
#include "main/code_020b132c.h"
#include "main/code_0201a654.h"
#include "main/code_02012ef4.h"
#include "main/code_0201c424.h"
#include "main/code_02003e88.h"

#pragma thumb off

Vec3 func_02047acc(int a, u32 b) {
    Vec3 v;
    func_020b1468(&v, 0, 0, 0);
    Unk020f18b4B *p = data_020f18b4->mUnk_134;
    Unk020f18b4C *t = p ? p->mUnk_14 : 0;
    if (t) {
        Unk02003260C *c;
        Unk02003260F *g = data_020f44bc;
        s32 k = t[b].mUnk_00;
        int i;
        for (i = 0; i < 4; i++) {
            c = g->mUnk_6f1c[i];
            if (c && k == c->mUnk_08) {
                goto found;
            }
        }
        c = 0;
    found:
        if (c) {
            Vec3 u;
            Vec3 w = c->mUnk_19ec;
            u.x = w.x;
            u.y = w.y;
            u.z = w.z;
            func_020b144c(&v, &u);
            v.x += t[b].mUnk_04 << 9;
            v.z += t[b].mUnk_08 << 9;
        }
    }
    return v;
}
