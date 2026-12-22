#include "main/code_0203a618.h"
#include "main/code_020411d0.h"
#include "main/code_02041324.h"
#include "main/code_02042b68.h"
#include "main/code_020446f0.h"
#include "main/code_0204487c.h"
#include "main/code_02044844.h"
#include "main/code_020414fc.h"
#include "main/code_02041584.h"
#include "main/code_020415d8.h"
#include "main/code_02041714.h"
#include "main/code_02042acc.h"
#include "main/code_02038a78.h"
#include "main/code_02038b44.h"
#include "main/code_02038fcc.h"
#include "main/code_020399c8.h"
#include "main/code_02039c4c.h"
#include "main/code_02039dac.h"
#include "main/code_02039ed8.h"
#include "main/code_02039f10.h"
#include "main/code_0203a368.h"

#pragma thumb on

s32 UnkStruct_020346f0::func_0203a618(Vec3 *b, s32 c) {
    s32 r;
    s32 f = 0;
    s32 d = func_020411d0();
    if (mUnk_618 == 11) {
        c = func_02041324();
    }
    s32 e = func_02042b68();
    if (func_020043d8() == 0 && mUnk_4a4 == 36) {
        e = e << 2;
        c = c << 2;
    }
    s32 g = mUnk_4a4;
    if (mUnk_4a0 == 1 && g == 12) {
        g = 0;
    }
    switch (g) {
        case 6:
        case 7:
        case 8:
            r = func_0203a1e0(b, c);
            break;
        case 5:
            r = func_0203a0b8(b, c);
            break;
        case 14:
            r = func_02039f10(b, c);
            break;
        case 10:
            r = func_02039ed8(b, c);
            break;
        case 12:
            r = func_02039dac(b, c);
            break;
        case 13:
            r = func_02039c4c(b, c);
            break;
        case 21:
        case 24:
            f = 1;
            r = func_020399c8(b, c);
            break;
        case 22:
            f = 1;
            r = func_020396d0(b, c);
            break;
        case 16:
            f = 1;
            r = func_020394c4(b, c);
            break;
        case 20:
            f = 1;
            r = func_020392cc(b, c);
            break;
        case 15:
        case 17:
        case 18:
        case 19:
        case 23:
        case 37:
            f = 1;
            r = func_02038fcc(b, c);
            break;
        case 2:
            f = 1;
            r = func_02038b44(b, c);
            break;
        case 4:
            r = func_02038a78(b, c);
            break;
        default:
            f = 1;
            r = func_0203a368(b, c);
            break;
    }
    if (mUnk_6d3 != 0 && mUnk_6d2 == 0) {
        mUnk_6dc = func_020414fc();
        s32 h = func_02044728(mUnk_6bc, mUnk_6dc, e);
        h = func_0204487c(h + mUnk_6bc);
        mUnk_6bc = h;
        if (mUnk_6e0 == 0) {
            func_020415bc();
            mUnk_6e0 = 3;
        }
        s32 i = func_020415d8();
        if (i != func_02044854(h)) {
            if (mUnk_6e0 != 0) {
                mUnk_6e0 = mUnk_6e0 - 1;
            }
        } else {
            mUnk_6e0 = 3;
        }
        if (mUnk_6dc == mUnk_6bc) {
            mUnk_6d1 = 1;
        } else {
            mUnk_6d1 = 0;
            if (f == 0 || mUnk_6d8 != 0) {
                b->z = 0;
                b->x = b->z;
            }
        }
    }
    if (mUnk_6d8 != 0) {
        mUnk_6d8 = mUnk_6d8 - 1;
    }
    if (r != 0 && mUnk_618 == 83 && d < 0x1000) {
        u16 t = mUnk_6c4 > 0 ? 86 : 85;
        r = t;
    } else if (r != 0 && mUnk_4a0 == 2 && vfunc_7() == 203 && mUnk_682 == 0 && mUnk_6f3 != 0 && mUnk_623 != 0) {
        mUnk_623 = 0;
        r = 88;
    }
    if (mUnk_618 == 11) {
        if (mUnk_4a4 != 36 && func_02041714() == 8) {
            b->z = 0;
            b->x = b->z;
        }
        if (r != 0) {
            func_02042acc();
        }
    }
    return r;
}
