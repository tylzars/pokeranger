#include "main/code_0203a368.h"
#include "main/code_020411d0.h"
#include "main/code_0203a5a4.h"
#include "main/code_0203a54c.h"
#include "main/code_0203a4dc.h"
#include "main/code_0203a91c.h"
#include "main/code_0203fcf4.h"
#include "main/code_02041714.h"
#include "main/code_02041724.h"
#include "main/code_020414fc.h"
#include "main/code_020446f0.h"

#pragma thumb on

u16 UnkStruct_020346f0::func_0203a368(Vec3 *b, s32 c) {
    u16 r = 0;
    s32 d = func_020411d0();
    if (func_0203a5a4()) {
        if (mUnk_6d0) {
            mUnk_6da = 0;
        }
        mUnk_6d0 = 0;
        switch (mUnk_618) {
            case 11:
                func_0203a54c();
                break;
            case 22:
            case 24:
            case 25:
            case 29:
            case 56:
                break;
            default:
                switch (mUnk_4a4) {
                    case 26:
                        func_02041724(5);
                        break;
                    case 36:
                        if (mUnk_4a0 == 2) {
                            func_02041724(13);
                        }
                        break;
                    default:
                        func_02041724(1);
                        break;
                }
                break;
        }
        mUnk_6dc = func_020414fc();
        mUnk_6d6 = 60;
    }
    if (func_020020d4(&mUnk_2a8, mUnk_38)) {
        if (mUnk_618 == 11) {
            func_0203a54c();
            mUnk_6da = 0;
        }
    }
    func_0203a4dc();
    func_0203a91c(b, c, mUnk_6bc);
    if (d < c * 2) {
        r = func_0203fcf4();
    } else if (d < c * 60) {
        s32 e = func_02044728(mUnk_6bc, mUnk_6dc, 0x3243);
        if (e < 0) {
            e = -e;
        }
        if (e >= 0xc91) {
            b->z = 0;
            b->x = b->z;
        }
    }
    if (r == 0 && mUnk_627) {
        r = func_0203fcf4();
    }
    return r;
}
