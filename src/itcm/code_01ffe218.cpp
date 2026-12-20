#include "itcm/code_01ffe218.h"

#pragma thumb off

extern "C" s32 func_01ffe218(Unk02058450E *a, s32 *b, s32 *c, s32 *d) {
    s32 m = func_01ffe2dc(a, b, c, d, a->mUnk_08);
    if (m != 0) {
        s32 k = 0;
        s32 e = a->mUnk_08;
        do {
            if (m & 1) {
                if (m & 16) {
                    m &= ~17;
                }
            }
            if (m & 4) {
                if (m & 64) {
                    m &= ~68;
                }
            }
            k = 0;
            if (m & 2) {
                k++;
            }
            if (m & 128) {
                k++;
            }
            if (m & 8) {
                k++;
            }
            if (m & 32) {
                k++;
            }
            if (k > 1) {
                m &= ~170;
            }
            if (m != 0) {
                return m;
            }
            e -= 0x400;
            if (e <= 0) {
                break;
            }
            m = func_01ffe2dc(a, b, c, d, e);
        } while (m != 0);
        return 0x1000;
    }
    return m;
}
