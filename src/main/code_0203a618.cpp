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

s32 func_0203a618(UnkStruct_020346f0 *a, Vec3 *b, s32 c) {
    s32 r;
    s32 f = 0;
    s32 d = func_020411d0(a);
    if (a->mUnk_618 == 11) {
        c = func_02041324(a);
    }
    s32 e = func_02042b68(a);
    if (func_020043d8(a) == 0 && a->mUnk_4a4 == 36) {
        e = e << 2;
        c = c << 2;
    }
    s32 g = a->mUnk_4a4;
    if (a->mUnk_4a0 == 1 && g == 12) {
        g = 0;
    }
    switch (g) {
        case 6:
        case 7:
        case 8:
            r = func_0203a1e0(a, b, c);
            break;
        case 5:
            r = func_0203a0b8(a, b, c);
            break;
        case 14:
            r = func_02039f10(a, b, c);
            break;
        case 10:
            r = func_02039ed8(a, b, c);
            break;
        case 12:
            r = func_02039dac(a, b, c);
            break;
        case 13:
            r = func_02039c4c(a, b, c);
            break;
        case 21:
        case 24:
            f = 1;
            r = func_020399c8(a, b, c);
            break;
        case 22:
            f = 1;
            r = func_020396d0(a, b, c);
            break;
        case 16:
            f = 1;
            r = func_020394c4(a, b, c);
            break;
        case 20:
            f = 1;
            r = func_020392cc(a, b, c);
            break;
        case 15:
        case 17:
        case 18:
        case 19:
        case 23:
        case 37:
            f = 1;
            r = func_02038fcc(a, b, c);
            break;
        case 2:
            f = 1;
            r = func_02038b44(a, b, c);
            break;
        case 4:
            r = func_02038a78(a, b, c);
            break;
        default:
            f = 1;
            r = func_0203a368(a, b, c);
            break;
    }
    if (a->mUnk_6d3 != 0 && a->mUnk_6d2 == 0) {
        a->mUnk_6dc = func_020414fc(a);
        s32 h = func_02044728(a->mUnk_6bc, a->mUnk_6dc, e);
        h = func_0204487c(h + a->mUnk_6bc);
        a->mUnk_6bc = h;
        if (a->mUnk_6e0 == 0) {
            func_020415bc(a);
            a->mUnk_6e0 = 3;
        }
        s32 i = func_020415d8(a);
        if (i != func_02044854(h)) {
            if (a->mUnk_6e0 != 0) {
                a->mUnk_6e0 = a->mUnk_6e0 - 1;
            }
        } else {
            a->mUnk_6e0 = 3;
        }
        if (a->mUnk_6dc == a->mUnk_6bc) {
            a->mUnk_6d1 = 1;
        } else {
            a->mUnk_6d1 = 0;
            if (f == 0 || a->mUnk_6d8 != 0) {
                b->z = 0;
                b->x = b->z;
            }
        }
    }
    if (a->mUnk_6d8 != 0) {
        a->mUnk_6d8 = a->mUnk_6d8 - 1;
    }
    if (r != 0 && a->mUnk_618 == 83 && d < 0x1000) {
        u16 t = a->mUnk_6c4 > 0 ? 86 : 85;
        r = t;
    } else if (r != 0 && a->mUnk_4a0 == 2 && a->vfunc_7() == 203 && a->mUnk_682 == 0 && a->mUnk_6f3 != 0 &&
               a->mUnk_623 != 0) {
        a->mUnk_623 = 0;
        r = 88;
    }
    if (a->mUnk_618 == 11) {
        if (a->mUnk_4a4 != 36 && func_02041714(a) == 8) {
            b->z = 0;
            b->x = b->z;
        }
        if (r != 0) {
            func_02042acc(a);
        }
    }
    return r;
}
