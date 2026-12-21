#include "main/code_0203f838.h"
#include "main/code_0202c42c.h"
#include "main/code_0202cb30.h"
#include "main/code_02003260.h"
#include "main/code_02007818.h"
#include "main/code_02040018.h"
#include "main/code_02042acc.h"
#include "main/code_02042c94.h"
#include "main/code_02042d84.h"
#include "main/code_02044ab4.h"
#include "main/code_020446f0.h"
#include "main/code_0203e94c.h"
#include "main/code_0203f354.h"
#include "main/code_0203fd6c.h"
#include "main/code_0205683c.h"
#include "main/code_0206bcc0.h"
#include "main/code_02016f20.h"
#include "main/code_020935ec.h"
#include "main/code_02092d04.h"

#pragma thumb on

s32 Unk02092d04::func_02002394() {
    Unk02092d04I *p = mUnk_494;
    int r;
    if (p != 0) {
        r = p->mUnk_15;
    } else {
        r = 0;
    }
    if (r != 0) {
        return 1;
    }
    return 0;
}

void func_0203f858(UnkStruct_020346f0 *a, UnkStruct_020346f0 *b) {
    a->mUnk_632 = 1;
    func_02007830((Unk02003260G *) &a->mUnk_608, (Unk02003260A *) b);
    if (a->vfunc_7() == 0x83) {
        a->mUnk_630 = 0x1770;
    } else {
        a->mUnk_630 = 0x21c;
    }
    a->mUnk_65d = 1;
    func_02042e3c(a, 0);
    a->mUnk_8c |= 1;
    a->mUnk_520.mUnk_33 = 1;
    if ((b->mUnk_418 & 0x20000) != 0) {
        a->mUnk_418 |= 0x20000;
    } else {
        a->mUnk_418 &= 0xfffdffff;
    }
    func_0203fd6c(a, 0x34);
    a->mUnk_61a = 10;
}

UnkStruct_020346f0 *func_0203f908(UnkStruct_020346f0 *a) {
    UnkStruct_020346f0 *r7 = 0;
    s32 r6 = 0x7fffffff;
    UnkStruct_020346f0 *p = a->mUnk_48c->mUnk_00;
    while (p != 0) {
        if (p != a && (p->mUnk_418 & 0x10) != 0 && p->mUnk_4a0 == 1) {
            void *d = data_020f398c;
            if (func_0202c42c(d, p->vfunc_4()) == 0) {
                Vec3 *v1 = a->vfunc_76();
                Vec3 *v2 = p->vfunc_76();
                Vec3 *v3 = a->vfunc_76();
                Vec3 *v4 = p->vfunc_76();
                s32 r = func_020446f0(v1->x - v2->x, v3->z - v4->z);
                if (r < r6) {
                    r7 = p;
                    r6 = r;
                }
            }
        }
        p = p->mUnk_490;
    }
    if (r6 > func_02043d44(a)) {
        r7 = 0;
    }
    return r7;
}

int func_0203f9d0(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 != 0x4b) {
        UnkStruct_020346f0 *p = func_0203f908(a);
        if (p != 0) {
            func_02007830((Unk02003260G *) &a->mUnk_608, (Unk02003260A *) p);
            return 0x4b;
        }
    }
    return 0;
}

int func_0203fa00(UnkStruct_020346f0 *a) {
    Vec3 w;
    s32 i;
    s32 j;
    s32 r5;
    if (a->mUnk_4a0 == 2) {
        if (func_02040868(a, &w, &i, &j) != 0) {
            r5 = func_02044854(i);
            switch (r5) {
                case 0:
                    r5 = func_02044ab4(2) == 0 ? 2 : 1;
                    break;
                case 1:
                    r5 = func_02044ab4(2) == 0 ? 3 : 1;
                    break;
                case 2:
                    r5 = func_02044ab4(2) == 0 ? 3 : 0;
                    break;
                case 3:
                    r5 = func_02044ab4(2) == 0 ? 2 : 0;
                    break;
            }
        } else {
            r5 = func_02044ab4(4);
        }
    } else {
        r5 = func_02044ab4(4);
    }
    Vec3 v = func_0205683c(&a->mUnk_2f8);
    s32 r6 = 16 - a->mUnk_710;
    s32 k = 0x100 - r6;
    s32 r7 = 0xc0 - r6;
    switch (r5) {
        case 0:
            v.x += r6 << 9;
            v.z += func_02044ab4(r7) << 9;
            break;
        case 1:
            v.x += k << 9;
            v.z += func_02044ab4(r7) << 9;
            break;
        case 2:
            v.x += func_02044ab4(k) << 9;
            v.z += r6 << 9;
            break;
        default:
            v.x += func_02044ab4(k) << 9;
            v.z += r7 << 9;
            break;
    }
    if (a->mUnk_623 != 0) {
        v.z += func_02042c94(a);
    }
    a->mUnk_688 = v.x;
    a->mUnk_68c = v.y;
    a->mUnk_690 = v.z;
    a->mUnk_653 = 1;
    a->mUnk_652 = 1;
    if ((s32) a->mUnk_682 < 60) {
        a->mUnk_682 = 60;
    }
    func_0203fd6c(a, 0x53);
    return 1;
}

void func_0203fb9c(UnkStruct_020346f0 *a) {
    a->mUnk_62c = a->mUnk_4b8->mUnk_24->mUnk_09;
    a->mUnk_2b6 = 1;
    if (func_0203f354(a) == 0) {
        func_0203e94c(a);
        func_0203fd6c(a, 0x59);
    }
}

void func_0203fbd8(UnkStruct_020346f0 *a) {
    a->mUnk_636 = 1;
    func_02042e3c(a, 0);
    func_02042acc(a);
    func_0203e94c(a);
    func_0206bcc0(&a->mUnk_2f8->mUnk_19b0, a);
    func_0203fd6c(a, 0x5c);
}

int func_0203fc18(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 == 8) {
        return 0;
    }
    if (a->mUnk_618 == 9) {
        return 0;
    }
    switch (a->mUnk_4a4) {
        case 0x1b:
        case 0x1c:
            if (a->mUnk_65d != 0) {
                return 0;
            }
    }
    if (a->vfunc_7() == 0xcb && a->vfunc_76()->y > 0) {
        return 0;
    }
    return 8;
}

int func_0203fc7c(UnkStruct_020346f0 *a) {
    switch (a->mUnk_4a4) {
        case 15:
        case 17:
        case 18:
        case 19:
        case 20:
        case 23:
        case 24:
        case 0x25:
            return 7;
        case 2:
        case 16:
        case 21:
        case 22:
            if (a->vfunc_76()->y > 0) {
                return 7;
            }
            break;
    }
    return 6;
}
