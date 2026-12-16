#include "main/code_02039dac.h"
#include "main/code_020411d0.h"
#include "main/code_0203a5a4.h"
#include "main/code_0203a91c.h"
#include "main/code_0203fcf4.h"
#include "main/code_0204487c.h"

u16 func_02039dac(UnkStruct_020346f0 *a, Vec3 *b, int c) {
    u16 r = 0;
    s32 d = func_020411d0(a);
    s32 v;
    s32 e;
    s32 k;
    if (func_0203a5a4(a)) {
        a->mUnk_6d0 = r;
        func_02041724(a, 1);
        a->mUnk_6dc = func_020414fc(a);
        a->mUnk_6d6 = 60;
        a->mUnk_6e4[0] = r;
    }
    v = a->mUnk_6bc;
    if (d < c * 20) {
        func_0203a91c(a, b, c, v);
        if (d < c * 2) {
            r = func_0203fcf4(a);
        }
    } else {
        e = 0;
        if (a->mUnk_6d6 >= 15 && a->mUnk_6d6 < 45) {
            e = 1;
        }
        a->mUnk_6e4[0] += e ? 107 : -107;
        e = a->mUnk_6e4[0];
        if (e >= 0) {
            k = data_020df688[(((e << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            k = -data_020df688[(((-e << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        func_0203a91c(a, b, c, func_0204487c(v + k));
        if (d < c * 16) {
            r = func_0203fcf4(a);
        }
    }
    if (r == 0 && a->mUnk_627 != 0) {
        r = func_0203fcf4(a);
    }
    return r;
}
