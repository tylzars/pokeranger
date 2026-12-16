#include "main/code_0202e1d0.h"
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
#include "main/code_02044844.h"
#include "main/code_0204487c.h"
#include "main/code_02044aa0.h"
#include "main/code_02044ab4.h"
#include "main/code_0205683c.h"
#include "main/code_020567c4.h"
#include "main/code_0205f738.h"
#include "main/code_0206be10.h"
#include "main/code_020a5d28.h"
#include "main/code_020020d4.h"
#include "main/code_02004058.h"
#include "main/code_020378d0.h"
#include "main/code_02042e7c.h"

#pragma thumb on

// non-matching: regs: the pointer parameter is in r5 and the first local in r4, not r4 and r5; the three byte-loaded
// locals at +0x52..+0x5a use r4, r6, r7 where the order is r5, r7, r6; same size
void func_0202e1d0(UnkStruct_020346f0 *a) {
    s32 x;
    Vec3 v;
    Vec3 w;
    s32 y;
    s32 z;
    s32 t;
    if (a->mUnk_2f8 == 0) {
        return;
    }
    if (a->mUnk_626 != 0 && a->mUnk_65d != 0) {
        x = 0;
        y = 0;
        z = 0;
        if (func_02042e0c(a) != 0) {
            t = 24;
        } else if (func_02042e24(a) != 0) {
            t = 10;
        } else {
            t = 16;
        }
        a->mUnk_354 = 0;
        a->mUnk_368 = t;
    } else {
        s32 p = a->mUnk_4b8->mUnk_09;
        s32 q = a->mUnk_4b8->mUnk_0a;
        s32 k = a->mUnk_4b8->mUnk_0b;
        if ((u32) func_020415d8(a) >= 2) {
            p = -p;
        }
        x = (p + (a->mUnk_2b2 >> 8)) << 9;
        y = (q - (a->mUnk_2b4 >> 8)) << 9;
        z = k << 9;
        t = a->mUnk_4b8->mUnk_08;
        a->mUnk_354 = 0;
        a->mUnk_368 = t;
    }
    func_020b1468(&v, x, y, z);
    w = *a->vfunc_76();
    func_020b1434(&v, &w);
    Unk02040018F r = func_020567c4(&a->mUnk_2f8, &v);
    a->mUnk_35c = r.mUnk_00;
    a->mUnk_360 = r.mUnk_04;
    a->mUnk_364 = v.z;
}

// non-matching: regs: the load of the member at +0x4a0 and the compare with 2 use r3, not r0
int func_0202e2e4(UnkStruct_020346f0 *a) {
    if (a->mUnk_4a0 == 2) {
        return 0;
    }
    if (func_02004058() != 0) {
        return 1;
    }
    switch (a->mUnk_618) {
        case 21:
        case 79:
        case 80:
        case 81:
        case 82:
            return 0;
    }
    return 1;
}

void func_0202e338(UnkStruct_020346f0 *a, Vec3 *b) {
    Vec3 v;
    Unk0206a318C r;
    u32 t;
    switch (a->mUnk_61a) {
        case 0:
            func_02041724(a, 5);
            func_02042e7c(a);
            func_020426a4(a);
            v = func_020447c0(a->mUnk_6bc);
            Vec3 w = func_02041028(a, func_020415d8(a));
            if (a->vfunc_4() == 141) {
                switch (func_02044ab4(3)) {
                    case 0:
                        t = 403;
                        break;
                    case 1:
                        t = 404;
                        break;
                    default:
                        t = 405;
                        break;
                }
                func_0206be10(&a->mUnk_2f8->mUnk_19b0, (s32) a);
            } else {
                switch (func_02044ab4(3)) {
                    case 0:
                        t = 406;
                        break;
                    case 1:
                        t = 407;
                        break;
                    default:
                        t = 408;
                        break;
                }
            }
            func_0203fffc(&r, a, t, &w, &v, 0xffff);
            a->mUnk_564.mUnk_00 = (Unk020655e0B *) r.mUnk_00;
            a->mUnk_564.mUnk_04 = r.mUnk_04;
            a->mUnk_61a = 1;
            break;
        case 1:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                if (a->vfunc_4() == 141) {
                    a->mUnk_6f0 = 420;
                } else {
                    a->mUnk_6f0 = 480;
                }
                func_0203fd6c(a, 2);
            }
            break;
    }
}

// non-matching: regs: the locals set from the Vec3 at +0x18 (sp) and the byte at +8 swap r4 and r6 (the first in r6,
// the byte-derived one in r4)
void func_0202e480(UnkStruct_020346f0 *a, Vec3 *b) {
    Vec3 v;
    Vec3 w;
    Vec3 u;
    UnkStruct_020346f0 *p;
    func_02040d7c(&u, a);
    s32 x = u.x;
    s32 z = u.z;
    s32 c = a->mUnk_4b8->mUnk_08;
    c = (c + c / 2 + 128) << 9;
    switch (a->mUnk_61a) {
        case 0:
            func_02042e7c(a);
            func_02041724(a, 5);
            a->mUnk_61a = 1;
            break;
        case 1:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                func_020b1468(&v, x - c, 0, z);
                p = func_02040140(a, 82, &v, func_0204487c(func_020414c8(a, &v) + 12868));
                if (p != 0) {
                    func_02042e7c(p);
                    if ((a->mUnk_418 & 0x20000) != 0) {
                        p->mUnk_418 |= 0x20000;
                    } else {
                        p->mUnk_418 &= ~0x20000;
                    }
                }
                func_02041724(a, 0);
                a->mUnk_61c = 30;
                a->mUnk_61a = 2;
            }
            break;
        case 2:
            if (a->mUnk_61c == 0) {
                func_020b1468(&w, x + c, 0, z);
                p = func_02040140(a, 82, &w, func_0204487c(func_020414c8(a, &w) + 12868));
                if (p != 0) {
                    func_02042e7c(p);
                    if ((a->mUnk_418 & 0x20000) != 0) {
                        p->mUnk_418 |= 0x20000;
                    } else {
                        p->mUnk_418 &= ~0x20000;
                    }
                }
                func_0203fd6c(a, 2);
            }
            break;
    }
}

void func_0202e5cc(UnkStruct_020346f0 *a, Vec3 *b) {
    switch (a->mUnk_61a) {
        case 0:
            func_02041724(a, 5);
            func_02042e7c(a);
            a->mUnk_61a = 1;
            break;
        case 1:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                a->mUnk_704 = 75;
                a->mUnk_706 = 1;
                func_02041724(a, 0);
                func_0203fd6c(a, 2);
            }
            break;
    }
}

void func_0202e630(UnkStruct_020346f0 *a, Vec3 *b) {
    Unk020655e0C c;
    Unk0206a318C r;
    Vec3 w;
    u32 t;
    switch (a->mUnk_61a) {
        case 0:
            func_020441fc(a);
            func_020415bc(a);
            if (a->vfunc_76()->y > 0) {
                a->mUnk_61a = 1;
            } else {
                a->mUnk_61a = 2;
            }
            break;
        case 1:
            if (a->vfunc_76()->y > 0) {
                func_0203a99c(a, b);
            } else {
                func_020a5d28(data_020f4fb8, 0x203f);
                func_020448fc(1);
                a->mUnk_61a = 2;
            }
            break;
        case 2:
            func_02042e7c(a);
            func_020426a4(a);
            func_02041724(a, 3);
            a->mUnk_61c = a->mUnk_4b8->mUnk_28->mUnk_02;
            a->mUnk_61a = 3;
            break;
        case 3:
            if (a->mUnk_61c == 0) {
                c.mUnk_00 = 0;
                c.mUnk_04 = 0;
                func_020375f0(a, &c, func_020415d8(a), 0, 0);
                a->mUnk_61a = 10;
            }
            break;
        case 10:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                a->mUnk_6f3 = 0;
                t = func_02044ab4(3);
                if (t == a->mUnk_6f2) {
                    t++;
                    if ((s32) t >= 3) {
                        t = 0;
                    }
                }
                a->mUnk_6f2 = t;
                if (a->vfunc_4() == 7) {
                    a->mUnk_6f0 = func_02044ab4(60) + 600;
                    switch (t) {
                        case 0:
                            t = 422;
                            break;
                        case 1:
                            t = 423;
                            break;
                        default:
                            t = 424;
                            break;
                    }
                } else {
                    if (a->vfunc_4() == 8) {
                        a->mUnk_6f0 = func_02044ab4(60) + 3600;
                    } else {
                        a->mUnk_6f0 = func_02044ab4(120) + 840;
                    }
                    switch (t) {
                        case 0:
                            t = 419;
                            break;
                        case 1:
                            t = 420;
                            break;
                        default:
                            t = 421;
                            break;
                    }
                }
                w = *a->vfunc_76();
                func_0203fffc(&r, a, t, &w, 0, 0xffff);
                func_02041724(a, 0);
                func_0203fd6c(a, 2);
            }
            break;
    }
}

void func_0202e838(UnkStruct_020346f0 *a, Vec3 *b) {
    Vec3 w;
    Vec3 v;
    Unk0206a318C r;
    s32 t;
    switch (a->mUnk_61a) {
        case 0:
            func_020441fc(a);
            a->mUnk_61a = 1;
            break;
        case 1:
            w = *a->vfunc_80();
            func_020b1468(&v, 0, 0, 1);
            func_0203ff9c(&r, a, 301, &w, 0, &v, 0xffff);
            a->mUnk_61c = 60;
            a->mUnk_61a = 2;
            break;
        case 2:
            if (a->mUnk_61c == 0) {
                func_02041584(a);
                t = a->vfunc_4();
                if (a->mUnk_710 == 0) {
                    switch (t) {
                        case 229:
                            switch (func_02044ab4(3)) {
                                case 1:
                                    t = 230;
                                    break;
                                case 2:
                                    t = 232;
                                    break;
                                default:
                                    t = 234;
                                    break;
                            }
                            break;
                        case 230:
                            if (func_02044ab4(2) == 1) {
                                t = 232;
                            } else {
                                t = 234;
                            }
                            break;
                        case 232:
                            if (func_02044ab4(2) == 1) {
                                t = 230;
                            } else {
                                t = 234;
                            }
                            break;
                        case 234:
                            if (func_02044ab4(2) == 1) {
                                t = 230;
                            } else {
                                t = 232;
                            }
                            break;
                    }
                } else {
                    t = 229;
                }
                func_0202cd68(a, t);
                func_020415bc(a);
                a->mUnk_61c = 120;
                a->mUnk_61a = 3;
            }
            break;
        case 3:
            if (a->mUnk_61c == 0) {
                a->mUnk_6f3 = 0;
                if (a->vfunc_4() == 229) {
                    a->mUnk_6f0 = func_02044ab4(60) + 600;
                } else {
                    a->mUnk_6f0 = func_02044ab4(120) + 1320;
                }
                func_0203fd6c(a, 2);
            }
            break;
    }
}

void func_0202e9c4(UnkStruct_020346f0 *a, Vec3 *b) {
    Unk0206a318C r;
    Vec3 v;
    u32 t;
    switch (a->mUnk_61a) {
        case 0:
            func_02041724(a, 5);
            a->mUnk_61c = 0;
            a->mUnk_61e = 1;
            a->mUnk_61a = 1;
            return;
        case 1:
            if (a->mUnk_61c == 0) {
                func_02042e7c(a);
                t = func_020415d8(a);
                v = func_020447c0(a->mUnk_6bc);
                Vec3 w = func_02041028(a, t);
                func_0203fffc(&r, a, 371, &w, &v, 0xffff);
                t++;
                if (t >= 4) {
                    t = 0;
                }
                func_02041624(a, t);
                a->mUnk_6bc = func_02044844(t);
                a->mUnk_61c = 20;
            }
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                a->mUnk_61e--;
                if (a->mUnk_61e <= 0) {
                    s32 k = func_02042b8c(a);
                    if (a->mUnk_682 < k) {
                        a->mUnk_682 = k;
                    }
                    func_02041724(a, 0);
                    func_0203fd6c(a, 2);
                }
            }
            break;
    }
}

void func_0202eac8(UnkStruct_020346f0 *a, Vec3 *b) {
    Vec3 v;
    Unk020655e0C c;
    u32 t;
    u16 *p;
    s32 k;
    switch (a->mUnk_61a) {
        case 0:
            func_02041584(a);
            v = func_0205683c(&a->mUnk_2f8);
            a->mUnk_688 = v.x + 0x10000;
            a->mUnk_68c = v.y;
            a->mUnk_690 = v.z + 0xe000;
            a->mUnk_653 = 1;
            a->mUnk_61a = 1;
            break;
        case 1:
            if (func_0203a618(a, b, func_02041378(a)) != 0) {
                func_0205f738(&a->mUnk_2f8->mUnk_374, 0, 60);
                func_02041724(a, 3);
                a->mUnk_61c = 0;
                a->mUnk_61e = 2;
                a->mUnk_61a = 2;
            }
            break;
        case 2:
            if (a->mUnk_61c == 0) {
                func_02042e7c(a);
                t = func_020415d8(a);
                c.mUnk_00 = 0;
                c.mUnk_04 = 0;
                func_020375f0(a, &c, t, 0, 0);
                t++;
                if (t >= 4) {
                    t = 0;
                }
                func_02041624(a, t);
                a->mUnk_6bc = func_02044844(t);
                a->mUnk_61c = 20;
            }
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                a->mUnk_61e--;
                if (a->mUnk_61e <= 0) {
                    k = a->mUnk_682;
                    if (k < 120) {
                        a->mUnk_682 = 120;
                    }
                    func_02041724(a, 0);
                    func_0203fd6c(a, 2);
                }
            }
            break;
    }
}

void func_0202ec10(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 k;
    Unk0206a318C r;
    Vec3 w;
    Unk0205f738 *q;
    u16 *p;
    switch (a->mUnk_61a) {
        case 0:
            func_02041724(a, 5);
            func_02042e7c(a);
            a->mUnk_61a = 1;
            break;
        case 1:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                q = &a->mUnk_2f8->mUnk_374;
                if (q->mUnk_45 == 0) {
                    func_0205f738(q, 1, 60);
                }
                w = *a->vfunc_76();
                func_0203ff9c(&r, a, 52, &w, 0, 0, 0xffff);
                k = a->mUnk_682;
                if (k < 720) {
                    a->mUnk_682 = 720;
                }
                func_0203fd6c(a, 3);
            }
            break;
    }
}

void func_0202ecc8(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 k;
    s32 *p;
    u16 *q;
    switch (a->mUnk_61a) {
        case 0:
            a->mUnk_6a0 = a->mUnk_4b8->mUnk_28->mUnk_07;
            if (a->vfunc_76()->y > 0) {
                func_02041724(a, 13);
                a->mUnk_2b6 = 2;
                a->mUnk_6c8 = func_02042b4c(a);
                a->mUnk_61a = 1;
            } else {
                func_02041724(a, 10);
                a->mUnk_61a = 10;
            }
            break;
        case 1:
            p = &a->mUnk_6c8;
            *p = *p + a->mUnk_604;
            b->y = *p;
            if (b->y < 0) {
                func_02042e7c(a);
                func_02041724(a, 14);
                a->mUnk_61c = 0;
                a->mUnk_2b6 = 1;
                a->mUnk_65f = 1;
                a->mUnk_61a = 2;
            }
            break;
        case 2:
            p = &a->mUnk_6c8;
            *p = *p + a->mUnk_604;
            b->y = *p;
            if (b->y + a->vfunc_76()->y < 0) {
                b->y = -a->vfunc_76()->y;
                func_020448fc(1);
                func_020a5d28(data_020f4fb8, 0x202b);
                func_02041724(a, 5);
                a->mUnk_61a = 100;
            }
            break;
        case 10:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                func_02042e7c(a);
                func_02041724(a, 5);
                func_020448fc(1);
                func_020a5d28(data_020f4fb8, 0x202b);
                a->mUnk_61a = 100;
            }
            break;
        case 100:
            a->mUnk_65e = 1;
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                func_02041724(a, 0);
                k = a->mUnk_682;
                if (k < 30) {
                    a->mUnk_682 = 30;
                }
                a->mUnk_6f3 = 0;
                if (a->mUnk_623 != 0) {
                    a->mUnk_6f0 = func_02044ab4(60) + 600;
                } else {
                    a->mUnk_6f0 = func_02044ab4(300) + 1800;
                }
                func_0203fd6c(a, 2);
            } else {
                if ((a->mUnk_620 & 31) == 0) {
                    func_020448fc(1);
                }
                k = a->mUnk_61c;
                if (k == 0) {
                    a->mUnk_61c = 30;
                    func_02041e98(a);
                }
            }
            break;
    }
}

void func_0202eeec(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 k;
    u16 *p;
    switch (a->mUnk_61a) {
        case 0:
            func_020426a4(a);
            a->mUnk_6a0 = a->mUnk_4b8->mUnk_28->mUnk_07;
            if (a->mUnk_4e4 != 0) {
                func_02041724(a, 10);
                a->mUnk_61a = 1;
                return;
            }
            func_02041724(a, 5);
            a->mUnk_61a = 2;
            return;
        case 1:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                func_02041724(a, 5);
                a->mUnk_61a = 2;
                return;
            }
            break;
        case 2:
            a->mUnk_65f = 1;
            func_020448fc(1);
            func_020a5d28(data_020f4fb8, 0x202b);
            a->mUnk_61c = 0;
            a->mUnk_61a = 3;
            return;
        case 3:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                func_02041724(a, 0);
                k = a->mUnk_682;
                if (k < 30) {
                    a->mUnk_682 = 30;
                }
                func_0203fd6c(a, 2);
                return;
            }
            a->mUnk_65e = 1;
            k = a->mUnk_61c;
            if (k == 0) {
                a->mUnk_61c = 30;
                func_02041e98(a);
            }
            break;
    }
}

void func_0202effc(UnkStruct_020346f0 *a, Vec3 *b) {
    Vec3 v;
    Vec3 w;
    Vec3 t;
    switch (a->mUnk_61a) {
        case 0:
            func_02041724(a, 5);
            a->mUnk_2b6 = 2;
            a->mUnk_710 = a->vfunc_76()->x;
            a->mUnk_714 = a->vfunc_76()->z;
            a->mUnk_61c = 180;
            a->mUnk_61a = 1;
            break;
        case 1:
            t = func_020447c0(func_02044aa0(12868));
            func_020b1468(&v, a->mUnk_710 + t.x * 6, 0, a->mUnk_714 + t.z * 6);
            a->mUnk_688 = v.x;
            a->mUnk_68c = v.y;
            a->mUnk_690 = v.z;
            a->mUnk_6bc = func_020414fc(a);
            a->mUnk_653 = 1;
            func_0203a5d0(a);
            a->mUnk_61a = 2;
            break;
        case 2:
            if (func_0203a618(a, b, 4000) != 0) {
                func_020b1468(&w, a->mUnk_710, 0, a->mUnk_714);
                a->mUnk_688 = w.x;
                a->mUnk_68c = w.y;
                a->mUnk_690 = w.z;
                a->mUnk_6bc = func_020414fc(a);
                a->mUnk_653 = 1;
                func_0203a5d0(a);
                a->mUnk_61a = 3;
            }
            break;
        case 3:
            if (func_0203a618(a, b, 4000) != 0) {
                if (a->mUnk_61c != 0) {
                    a->mUnk_61a = 1;
                } else {
                    func_0203fd6c(a, 2);
                }
            }
            break;
    }
}

void func_0202f15c(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 k;
    u16 *p;
    switch (a->mUnk_61a) {
        case 0:
            func_02041724(a, 3);
            a->mUnk_61a = 1;
            return;
        case 1:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                if (func_02007818(&a->mUnk_608) != 0) {
                    func_0202cd68(a, (func_02007818(&a->mUnk_608) != 0 ? a->mUnk_608 : 0)->vfunc_4());
                    func_02041724(a, 0);
                    a->mUnk_633 = 1;
                    k = a->mUnk_682;
                    if (k < 240) {
                        a->mUnk_682 = 240;
                    }
                }
                func_0203fd6c(a, 2);
            }
            break;
    }
}

void func_0202f1f4(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 k;
    Vec3 v;
    u16 *p;
    switch (a->mUnk_61a) {
        case 0:
            func_020a5d28(data_020f4fb8, 0x2057);
            func_02041724(a, 5);
            func_02042e3c(a, 0);
            func_02040fe0(a, 0);
            a->mUnk_61a = 1;
            break;
        case 1:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                func_02040720(&v, a);
                a->mUnk_688 = v.x;
                a->mUnk_68c = v.y;
                a->mUnk_690 = v.z;
                func_0203a5d0(a);
                a->mUnk_65d = 1;
                a->mUnk_61a = 2;
            }
            break;
        case 2:
            if (func_0203a618(a, b, func_02041324(a)) != 0) {
                func_020a5d28(data_020f4fb8, 0x2058);
                func_02041724(a, 11);
                a->mUnk_65d = 0;
                a->mUnk_61a = 3;
            }
            break;
        case 3:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                func_02042e3c(a, 1);
                k = a->mUnk_682;
                if (k < 240) {
                    a->mUnk_682 = 240;
                }
                func_0203fd6c(a, (u16) func_0203fcf4(a));
            }
            break;
    }
}

// non-matching: order: in the call with the Vec3 at sp+0x4, the load of the word at sp+0x20 comes before the add of
// sp+0x4 into r0; two words swapped
void func_0202f314(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 k;
    Vec3 w;
    Vec3 v;
    Vec3 t;
    s32 m;
    s32 e;
    s32 c;
    s32 *p;
    u16 *q;
    switch (a->mUnk_61a) {
        case 0:
            func_02041724(a, 8);
            func_020426a4(a);
            func_02042e7c(a);
            func_02040720(&v, a);
            a->mUnk_688 = v.x;
            a->mUnk_68c = v.y;
            a->mUnk_690 = v.z;
            p = &a->mUnk_6c0;
            *p = func_020414fc(a);
            a->mUnk_710 = *p;
            a->mUnk_61a = 1;
            break;
        case 1:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                func_02041724(a, 3);
                a->mUnk_6a0 = a->mUnk_4b8->mUnk_28->mUnk_07;
                a->mUnk_2be = 2;
                t = func_02041078(a, func_020415d8(a));
                e = t.y;
                func_020b1468(&w, 0, e, 0);
                func_020375f0(a, &a->mUnk_564, func_020415d8(a), &w, 0);
                a->mUnk_61c = 180;
                a->mUnk_61a = 2;
            }
            break;
        case 2:
            m = func_02041324(a);
            p = &a->mUnk_710;
            *p = func_0204487c(*p - 428);
            b->x = b->x + (-(m * (*p >= 0 ? data_020df688[(((*p << 16) / 0x6488 & 0xffff) >> 4) * 2]
                                          : -data_020df688[(((-*p << 16) / 0x6488 & 0xffff) >> 4) * 2])) >>
                           12);
            c = a->mUnk_710;
            if (c < 0) {
                c = -c;
            }
            b->z = b->z + (-(m * data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) >> 12);
            c = a->mUnk_6c0;
            if (c >= 0) {
                e = data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                e = -data_020df688[(((-c << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            m = m / 2;
            b->x = b->x + (-(m * e) >> 12);
            c = a->mUnk_6c0;
            if (c < 0) {
                c = -c;
            }
            b->z = b->z + (-(m * data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) >> 12);
            if (a->mUnk_61c == 0) {
                func_02041724(a, 9);
                a->mUnk_2be = 0;
                a->mUnk_61a = 3;
            }
            break;
        case 3:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                func_02042acc(a);
                k = a->mUnk_682;
                if (k < 240) {
                    a->mUnk_682 = 240;
                }
                func_02041724(a, 0);
                func_0203fd6c(a, 2);
            }
            break;
    }
}

// non-matching: frame: the three Vec3 locals sit at sp+0x0, +0xc, +0x18 where the order is +0x18, +0xc, +0x0 (3 add
// instructions differ)
void func_0202f58c(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 k;
    Vec3 u;
    Vec3 v;
    UnkStruct_020346f0 *p;
    s32 i;
    s32 t;
    switch (a->mUnk_61a) {
        case 0:
            func_02041724(a, 5);
            func_02042e7c(a);
            func_020a5d28(data_020f4fb8, 0x2055);
            a->mUnk_61a = 1;
            break;
        case 1:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                a->mUnk_65d = 1;
                func_02042e3c(a, 0);
                a->mUnk_61c = 30;
                a->mUnk_61a = 2;
            }
            break;
        case 2:
            if (a->mUnk_61c == 0) {
                func_02040720(&v, a);
                a->vfunc_74(&v);
                for (i = 0; i < 2; i++) {
                    t = a->vfunc_4();
                    if (t == 142) {
                        t = 143;
                    }
                    func_02040720(&u, a);
                    Vec3 w = u;
                    p = func_02040140(a, t, &w, a->mUnk_6bc);
                    func_0203f858(p, a);
                }
                a->mUnk_61a = 10;
            }
            break;
        case 10:
            a->mUnk_61c = func_02044ab4(45);
            a->mUnk_61a = 11;
            break;
        case 11:
            if (a->mUnk_61c == 0) {
                func_02041724(a, 11);
                a->mUnk_65d = 0;
                func_020a5d28(data_020f4fb8, 0x2054);
                a->mUnk_61a = 12;
            }
            break;
        case 12:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                func_02041724(a, 0);
                func_02042e3c(a, 1);
                k = a->mUnk_682;
                if (k < 480) {
                    a->mUnk_682 = 480;
                }
                func_0203fd6c(a, 2);
            }
            break;
    }
}

#pragma thumb off
