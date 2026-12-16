#include "main/code_020310fc.h"
#include "main/code_0202d20c.h"
#include "main/code_02040018.h"
#include "main/code_02040d7c.h"
#include "main/code_02040fe0.h"
#include "main/code_02041028.h"
#include "main/code_02041078.h"
#include "main/code_02041324.h"
#include "main/code_02041584.h"
#include "main/code_020414fc.h"
#include "main/code_020415d8.h"
#include "main/code_02041724.h"
#include "main/code_020426a4.h"
#include "main/code_02042acc.h"
#include "main/code_02042b4c.h"
#include "main/code_02042d84.h"
#include "main/code_0203041c.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203ff9c.h"
#include "main/code_0203ffe0.h"
#include "main/code_0203a618.h"
#include "main/code_020375f0.h"
#include "main/code_020378d0.h"
#include "main/code_020441fc.h"
#include "main/code_020446f0.h"
#include "main/code_0204487c.h"
#include "main/code_020413cc.h"
#include "main/code_020438b4.h"
#include "code_020c1b28.h"
#include "main/code_02042d84.h"
#include "main/code_02044aa0.h"
#include "main/code_0203d000.h"
#include "main/code_02007818.h"
#include "main/code_02044844.h"
#include "main/code_0204487c.h"
#include "main/code_02044aa0.h"
#include "main/code_02044ab4.h"
#include "main/code_0205683c.h"
#include "main/code_020567c4.h"
#include "main/code_0205f738.h"
#include "main/code_0206be10.h"
#include "main/code_02044bd4.h"
#include "main/code_02041f44.h"
#include "main/code_02041714.h"
#include "main/code_02041210.h"
#include "main/code_02043d44.h"
#include "main/code_02003260.h"
#include "main/code_0204124c.h"
#include "main/code_02041624.h"
#include "main/code_02041000.h"
#include "main/code_02041028.h"
#include "main/code_020415d8.h"
#include "main/code_02099404.h"
#include "main/code_0203a91c.h"
#include "main/code_02007048.h"
#include "main/code_02041210.h"
#include "main/code_02043d44.h"
#include "main/code_0203ffe0.h"
#include "main/code_02041028.h"
#include "main/code_020415d8.h"
#include "main/code_0206a318.h"
#include "main/code_0203f27c.h"
#include "main/code_02044ab4.h"
#include "main/code_020446f0.h"
#include "main/code_020319dc.h"
#include "main/code_02042000.h"
#include "main/code_02043000.h"
#include "main/code_02044000.h"
#include "main/code_02042e7c.h"

#pragma thumb on

void func_020310fc(UnkStruct_020346f0 *a, Vec3 *b) {
    UnkStruct_020346f0 *p;
    s32 s;
    s32 k;
    Vec3 v;
    Vec3 u;
    Unk0206a318C o;
    func_02041490(a);
    k = a->mUnk_61a;
    if (k >= 10 && a->mUnk_61e > 0) {
        a->mUnk_61e = a->mUnk_61e - 1;
        if (a->mUnk_61e == 0) {
            p = a->func_02031034();
            if (p != 0) {
                func_02042ef4();
                func_020448d8(p->vfunc_13(), p);
            }
        }
    }
    switch (a->mUnk_61a) {
        case 0:
            a->mUnk_61c = 0;
            func_02041724(a, 0);
            func_020426a4(a);
            a->mUnk_61a = 1;
        case 1:
            s = func_02041210(a);
            if (s < func_02043d44(a)) {
                if (s < func_02043d84(a)) {
                    if (a->mUnk_61c == 0) {
                        if (a->mUnk_4dc != 0) {
                            func_02041724(a, 8);
                            a->mUnk_61a = 2;
                        } else {
                            func_02041724(a, 3);
                            a->mUnk_61a = 3;
                        }
                    }
                }
            } else {
                func_0203fd6c(a, 2);
            }
            break;
        case 2:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                func_02041724(a, 3);
                a->mUnk_61a = 3;
            }
            break;
        case 3:
            func_02042e7c(a);
            a->mUnk_61c = 240;
            v = func_02041028(a, func_020415d8(a));
            u = func_020447c0(a->mUnk_6bc);
            func_0203fffc(&o, a, 0x140, &v, &u, 0xffff);
            a->mUnk_61e = 30;
            a->mUnk_61a = 10;
            break;
        case 10:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                if (a->mUnk_4e0 != 0) {
                    func_02041724(a, 9);
                    a->mUnk_61a = 11;
                } else {
                    func_02041724(a, 0);
                    a->mUnk_61a = 1;
                }
            }
            break;
        case 11:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                func_02041724(a, 0);
                a->mUnk_61a = 1;
            }
            break;
    }
}

void func_020312d8(UnkStruct_020346f0 *a) {
    UnkStruct_020346f0 *p;
    UnkStruct_020346f0 *q;
    Vec3 *t;
    s32 x;
    s32 z;
    if (a->mUnk_4b8->mUnk_03 == 0) {
        return;
    }
    if (a->mUnk_65b != 0) {
        if (func_02044ab4(100) < 1) {
            a->mUnk_65b = 0;
        }
        return;
    }
    p = 0;
    for (q = a->mUnk_48c->mUnk_00; q != 0; q = q->mUnk_490) {
        if (q != a && (q->mUnk_418 & 0x10) != 0 && q->mUnk_65b != 0 && a->vfunc_4() == q->vfunc_4()) {
            t = q->vfunc_76();
            x = t->x;
            z = t->z;
            if (func_020446f0(a->vfunc_76()->x - x, a->vfunc_76()->z - z) < 0xc000) {
                p = q;
                break;
            }
        }
    }
    if (p != 0) {
        func_02043b6c(a, (Unk02003260A *) p);
        return;
    }
    a->mUnk_65b = 1;
    for (q = a->mUnk_48c->mUnk_00; q != 0; q = q->mUnk_490) {
        if (q != a && (q->mUnk_418 & 0x10) != 0 && (q->mUnk_4a0 == 0 || q->mUnk_4a0 == 2) &&
            a->vfunc_4() == q->vfunc_4()) {
            t = q->vfunc_76();
            x = t->x;
            z = t->z;
            if (func_020446f0(a->vfunc_76()->x - x, a->vfunc_76()->z - z) < 0xc000) {
                func_02043b6c(q, (Unk02003260A *) a);
            }
        }
    }
}

void func_02031444(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 d = a->mUnk_4b8->mUnk_03 << 9;
    Vec3 *t;
    switch (a->mUnk_61a) {
        case 0:
            func_0203a5d0(a);
            a->mUnk_61c = 0;
            a->mUnk_61a = 1;
        case 1:
            func_02041584(a);
            if (func_02007818(&a->mUnk_608) != 0 &&
                (func_02007818(&a->mUnk_608) != 0 ? a->mUnk_608 : 0)->mUnk_65b != 0) {
                if (a->mUnk_61c == 0) {
                    a->mUnk_61c = 120;
                    Vec3 v = *func_020077c8((Unk02003260G *) &a->mUnk_608);
                    v.x += func_02044aa0(d);
                    v.z += func_02044aa0(d);
                    a->mUnk_688 = v.x;
                    a->mUnk_68c = v.y;
                    a->mUnk_690 = v.z;
                }
                if (func_0203a618(a, b, func_02041324(a)) != 0) {
                    func_0203d5c4(a);
                    a->mUnk_61a = 2;
                }
            } else {
                func_02007830((Unk02003260G *) &a->mUnk_608, 0);
                func_0203fd6c(a, 3);
            }
            break;
        case 2:
            func_02041724(a, 0);
            if (func_02007818(&a->mUnk_608) != 0 &&
                (func_02007818(&a->mUnk_608) != 0 ? a->mUnk_608 : 0)->mUnk_65b != 0) {
                Vec3 w = *func_020077c8((Unk02003260G *) &a->mUnk_608);
                t = a->vfunc_76();
                if (func_020446f0(t->x - w.x, a->vfunc_76()->z - w.z) > d) {
                    w.x += func_02044aa0(d);
                    w.z += func_02044aa0(d);
                    a->mUnk_688 = w.x;
                    a->mUnk_68c = w.y;
                    a->mUnk_690 = w.z;
                    a->mUnk_61a = 1;
                    if (func_02042de0(a) == 9 && a->mUnk_680 == 0) {
                        if ((func_02007818(&a->mUnk_608) != 0 ? a->mUnk_608 : 0)->mUnk_680 != 0) {
                            func_0203fd6c(a, 35);
                        }
                    }
                }
            } else {
                func_02007830((Unk02003260G *) &a->mUnk_608, 0);
                func_0203fd6c(a, 4);
            }
            break;
    }
}

void func_0203163c(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 c = func_02041324(a);
    s32 k;
    s32 r;
    s32 e;
    s32 f;
    Vec3 *g;
    switch (a->mUnk_61a) {
        case 0:
            func_02042794(a);
            r = func_02041540(a);
            e = a->vfunc_76()->z - a->mUnk_5f8.z;
            f = a->vfunc_76()->x - a->mUnk_5f8.x;
            r = func_02044728(r, func_0204487c(func_020c1b28(f, e)), 0x3243);
            if (r < 0) {
                r = -r;
            }
            if (r > 0xc7b) {
                g = &a->mUnk_5f8;
                a->mUnk_688 = g->x;
                a->mUnk_68c = g->y;
                a->mUnk_690 = g->z;
                a->mUnk_6c0 = func_020414fc(a);
                func_02041584(a);
                a->mUnk_2b6 = 2;
                func_0203a5d0(a);
                a->mUnk_61a = 1;
            } else {
                func_0203fd6c(a, 25);
            }
            break;
        case 1:
            if (a->mUnk_674 != 0) {
                func_02041424(a, a->mUnk_6c0);
            } else {
                a->mUnk_6bc = a->mUnk_6c0;
                func_020415bc(a);
            }
            r = func_02044728(a->mUnk_6bc, a->mUnk_6c0, 0x3243);
            if (r < 0) {
                r = -r;
            }
            if (r < 0x648) {
                a->mUnk_61a = 2;
            }
            break;
        case 2:
            r = func_0203a618(a, b, c);
            if (func_0204115c(a) < 0x4000) {
                func_02042e3c(a, 0);
                a->mUnk_6c8 = 0x1000;
                a->mUnk_61a = 10;
            } else if (r != 0) {
                a->mUnk_6c0 = func_0204487c(a->mUnk_6c0 + 0x3244);
                a->mUnk_61a = 3;
            }
            break;
        case 3:
            if (a->mUnk_674 != 0) {
                func_02041424(a, a->mUnk_6c0);
            } else {
                a->mUnk_6bc = a->mUnk_6c0;
                func_020415bc(a);
            }
            r = func_02044728(a->mUnk_6bc, a->mUnk_6c0, 0x3243);
            if (r < 0) {
                r = -r;
            }
            if (r < 0x648) {
                a->mUnk_674 = 60;
                func_0203fd6c(a, 2);
            }
            break;
        case 10:
            r = func_020413cc(a, 0x400);
            if (func_0204115c(a) > r * 2) {
                func_0203a618(a, b, r);
            }
            a->mUnk_6c8 += func_020413e4(a, 0x1000);
            b->y = a->mUnk_6c8;
            if (b->y + a->vfunc_76()->y < 0) {
                b->y = -a->vfunc_76()->y;
                func_0204204c(a);
                k = a->mUnk_682;
                if (k < 240) {
                    a->mUnk_682 = 240;
                }
                func_020417f0(a);
                if (a->mUnk_6f4 != 0) {
                    func_020438b4(a, a->mUnk_5f4);
                } else {
                    func_020438e0(a);
                }
            }
            break;
    }
    k = a->mUnk_61a;
    if (k < 10 && (a->mUnk_620 & 31) == 0) {
        func_020425e0(a);
    }
}
