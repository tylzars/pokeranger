#include "main/code_02039c4c.h"
#include "main/code_020411d0.h"
#include "main/code_0203a5a4.h"
#include "main/code_02041724.h"
#include "main/code_020414fc.h"
#include "main/code_02041584.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203a91c.h"
#include "main/code_0204487c.h"

u16 UnkStruct_020346f0::func_02039c4c(Vec3 *b, int c) {
    u16 r = 0;
    int t = func_020411d0();
    if (func_0203a5a4()) {
        if (mUnk_6d0) {
            mUnk_6e4[1] = r;
            mUnk_6e4[0] = 0xc91;
        }
        mUnk_6d0 = 0;
        mUnk_6d3 = 0;
        func_02041724(1);
        mUnk_6dc = func_020414fc();
        mUnk_6d6 = 60;
    }
    if (mUnk_6e4[1] > 0x4000) {
        if (mUnk_6d2) {
            r = func_0203fcf4();
        } else {
            mUnk_6e4[0] = -mUnk_6e4[0];
            mUnk_6e4[1] = 0;
        }
    }
    if (r == 0) {
        mUnk_6e4[1] += c;
        if (t < c * 25 && (mUnk_4a0 == 1 || mUnk_618 == 101)) {
            mUnk_6bc = mUnk_6dc;
            func_020415bc();
            func_0203a91c(b, c, mUnk_6bc);
            if (t < c * 4) {
                mUnk_6d2 = 1;
                r = func_0203fcf4();
            }
        } else {
            mUnk_6bc = func_0204487c(mUnk_6dc + mUnk_6e4[0]);
            func_020415bc();
            func_0203a91c(b, c, mUnk_6bc);
            if (t < c * 8) {
                mUnk_6d2 = 1;
            }
        }
        if (r == 0 && mUnk_627) {
            r = func_0203fcf4();
        }
    }
    return r;
}
