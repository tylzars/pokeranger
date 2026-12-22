#include "main/code_02038a78.h"
#include "main/code_020411d0.h"
#include "main/code_0203a5a4.h"
#include "main/code_0203a91c.h"
#include "main/code_0203fcf4.h"
#include "main/code_020446f0.h"

u16 UnkStruct_020346f0::func_02038a78(Vec3 *b, int c) {
    u16 r = 0;
    int d = func_020411d0();
    if (func_0203a5a4()) {
        mUnk_6d0 = 0;
        if (mUnk_618 == 25) {
            mUnk_6d3 = 0;
        } else {
            func_02041724(1);
        }
        mUnk_6dc = func_020414fc();
        mUnk_6d6 = 60;
    }
    func_0203a91c(b, c, mUnk_6bc);
    if (d < c * 2) {
        r = func_0203fcf4();
    } else {
        int e = func_02044728(mUnk_6bc, mUnk_6dc, 0x3243);
        if (e < 0) {
            e = -e;
        }
        if (e >= 0xc91) {
            b->z = 0;
            b->x = b->z;
        }
    }
    if (r == 0 && mUnk_627 != 0) {
        r = func_0203fcf4();
    }
    return r;
}
