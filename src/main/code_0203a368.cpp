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

u16 func_0203a368(UnkStruct_020346f0 *a, Vec3 *b, s32 c) {
    u16 r = 0;
    s32 d = func_020411d0(a);
    if (func_0203a5a4(a)) {
        if (a->mUnk_6d0) {
            a->mUnk_6da = 0;
        }
        a->mUnk_6d0 = 0;
        switch (a->mUnk_618) {
            case 11:
                func_0203a54c(a);
                break;
            case 22:
            case 24:
            case 25:
            case 29:
            case 56:
                break;
            default:
                switch (a->mUnk_4a4) {
                    case 26:
                        func_02041724(a, 5);
                        break;
                    case 36:
                        if (a->mUnk_4a0 == 2) {
                            func_02041724(a, 13);
                        }
                        break;
                    default:
                        func_02041724(a, 1);
                        break;
                }
                break;
        }
        a->mUnk_6dc = func_020414fc(a);
        a->mUnk_6d6 = 60;
    }
    if (func_020020d4(&a->mUnk_2a8, a->mUnk_38)) {
        if (a->mUnk_618 == 11) {
            func_0203a54c(a);
            a->mUnk_6da = 0;
        }
    }
    func_0203a4dc(a);
    func_0203a91c(a, b, c, a->mUnk_6bc);
    if (d < c * 2) {
        r = func_0203fcf4(a);
    } else if (d < c * 60) {
        s32 e = func_02044728(a->mUnk_6bc, a->mUnk_6dc, 0x3243);
        if (e < 0) {
            e = -e;
        }
        if (e >= 0xc91) {
            b->z = 0;
            b->x = b->z;
        }
    }
    if (r == 0 && a->mUnk_627) {
        r = func_0203fcf4(a);
    }
    return r;
}
