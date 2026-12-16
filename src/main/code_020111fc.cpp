#include "main/code_020111fc.h"
#include "main/code_0200f410.h"
#include "main/code_0200f000.h"
#include "main/code_02005000.h"
#include "main/code_02012000.h"

#pragma thumb off

s32 func_020111fc(UnkStruct_02007bc4 *a) {
    s32 b;
    s32 c;
    if (a->mUnk_600 != 0 && a->mUnk_5f0 != 0x26 && a->mUnk_5f0 != 0x28) {
        c = a->mUnk_604;
        if (c & 0x100) {
            b = 0x3244 - a->vfunc_138();
            if (b > 0x3244) {
                b = b - ((b + 0x3244) / 0x6488) * 0x6488;
            } else if (b < -0x3244) {
                b = b + (((b < 0) ? -b : b) + 0x3244) / 0x6488 * 0x6488;
            }
            if (b < 0) {
                b = -b;
            }
            if (b < a->mUnk_62c->mUnk_64 * 7 && func_020051fc(a) < -0x2aa && func_020120f8(a, 0, 1, 0) != 0) {
                a->vfunc_134(0x3244);
                func_0200fcb8(a);
                return 1;
            }
        } else if (c & 0x400) {
            b = -0x1922 - a->vfunc_138();
            if (b > 0x3244) {
                b = b - ((b + 0x3244) / 0x6488) * 0x6488;
            } else if (b < -0x3244) {
                b = b + (((b < 0) ? -b : b) + 0x3244) / 0x6488 * 0x6488;
            }
            if (b < 0) {
                b = -b;
            }
            if (b < a->mUnk_62c->mUnk_64 * 7 && func_02005208(a) > 0x2aa && func_020120f8(a, 1, 0, 0) != 0) {
                a->vfunc_134(-0x1922);
                func_0200fcb8(a);
                return 1;
            }
        } else if (c & 0x200) {
            b = 0x1922 - a->vfunc_138();
            if (b > 0x3244) {
                b = b - ((b + 0x3244) / 0x6488) * 0x6488;
            } else if (b < -0x3244) {
                b = b + (((b < 0) ? -b : b) + 0x3244) / 0x6488 * 0x6488;
            }
            if (b < 0) {
                b = -b;
            }
            if (b < a->mUnk_62c->mUnk_64 * 7 && func_02005208(a) < -0x2aa && func_020120f8(a, -1, 0, 0) != 0) {
                a->vfunc_134(0x1922);
                func_0200fcb8(a);
                return 1;
            }
        } else if (c & 0x800) {
            b = 0x3244 - a->vfunc_138();
            if (b > 0x3244) {
                b = b - ((b + 0x3244) / 0x6488) * 0x6488;
            } else if (b < -0x3244) {
                b = b + (((b < 0) ? -b : b) + 0x3244) / 0x6488 * 0x6488;
            }
            if (b < 0) {
                b = -b;
            }
            if (b < a->mUnk_62c->mUnk_70 * 7 && func_020051fc(a) < -0x2aa && func_020120f8(a, 0, 1, 1) != 0) {
                a->vfunc_134(0x3244);
                func_0200fcb8(a);
                return 1;
            }
        } else if (c & 0x2000) {
            b = -0x1922 - a->vfunc_138();
            if (b > 0x3244) {
                b = b - ((b + 0x3244) / 0x6488) * 0x6488;
            } else if (b < -0x3244) {
                b = b + (((b < 0) ? -b : b) + 0x3244) / 0x6488 * 0x6488;
            }
            if (b < 0) {
                b = -b;
            }
            if (b < a->mUnk_62c->mUnk_70 * 7 && func_02005208(a) > 0x2aa && func_020120f8(a, 1, 0, 1) != 0) {
                a->vfunc_134(-0x1922);
                func_0200fcb8(a);
                return 1;
            }
        } else if (c & 0x1000) {
            b = 0x1922 - a->vfunc_138();
            if (b > 0x3244) {
                b = b - ((b + 0x3244) / 0x6488) * 0x6488;
            } else if (b < -0x3244) {
                b = b + (((b < 0) ? -b : b) + 0x3244) / 0x6488 * 0x6488;
            }
            if (b < 0) {
                b = -b;
            }
            if (b < a->mUnk_62c->mUnk_70 * 7 && func_02005208(a) < -0x2aa && func_020120f8(a, -1, 0, 1) != 0) {
                a->vfunc_134(0x1922);
                func_0200fcb8(a);
                return 1;
            }
        }
    }
    return 0;
}
