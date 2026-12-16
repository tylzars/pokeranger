#include "main/code_02039c4c.h"
#include "main/code_020411d0.h"
#include "main/code_0203a5a4.h"
#include "main/code_02041724.h"
#include "main/code_020414fc.h"
#include "main/code_02041584.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203a91c.h"
#include "main/code_0204487c.h"

u16 func_02039c4c(UnkStruct_020346f0 *a, Vec3 *b, int c) {
    u16 r = 0;
    int t = func_020411d0(a);
    if (func_0203a5a4(a)) {
        if (a->mUnk_6d0) {
            a->mUnk_6e4[1] = r;
            a->mUnk_6e4[0] = 0xc91;
        }
        a->mUnk_6d0 = 0;
        a->mUnk_6d3 = 0;
        func_02041724(a, 1);
        a->mUnk_6dc = func_020414fc(a);
        a->mUnk_6d6 = 60;
    }
    if (a->mUnk_6e4[1] > 0x4000) {
        if (a->mUnk_6d2) {
            r = func_0203fcf4(a);
        } else {
            a->mUnk_6e4[0] = -a->mUnk_6e4[0];
            a->mUnk_6e4[1] = 0;
        }
    }
    if (r == 0) {
        a->mUnk_6e4[1] += c;
        if (t < c * 25 && (a->mUnk_4a0 == 1 || a->mUnk_618 == 101)) {
            a->mUnk_6bc = a->mUnk_6dc;
            func_020415bc(a);
            func_0203a91c(a, b, c, a->mUnk_6bc);
            if (t < c * 4) {
                a->mUnk_6d2 = 1;
                r = func_0203fcf4(a);
            }
        } else {
            a->mUnk_6bc = func_0204487c(a->mUnk_6dc + a->mUnk_6e4[0]);
            func_020415bc(a);
            func_0203a91c(a, b, c, a->mUnk_6bc);
            if (t < c * 8) {
                a->mUnk_6d2 = 1;
            }
        }
        if (r == 0 && a->mUnk_627) {
            r = func_0203fcf4(a);
        }
    }
    return r;
}
