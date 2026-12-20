#include "main/code_0203d68c.h"
#include "main/unk_types.h"
#include "main/code_02003260.h"
#include "main/code_02007818.h"
#include "main/code_02007bc4.h"
#include "main/code_02040018.h"
#include "main/code_0203ce74.h"
#include "main/code_0203d61c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203ff9c.h"
#include "main/code_0203ffe0.h"
#include "main/code_0203f27c.h"
#include "main/code_02041000.h"
#include "main/code_02041f44.h"
#include "main/code_02042000.h"
#include "main/code_02042ab4.h"
#include "main/code_02043d44.h"
#include "main/code_02042d84.h"
#include "main/code_02044000.h"
#include "main/code_02044ab4.h"
#include "main/code_0204487c.h"
#include "main/code_02058000.h"
#include "main/code_02090bd4.h"
#include "main/code_0206b4ac.h"
#include "main/code_0206e8f0.h"
#include "main/code_0206ec18.h"
#include "main/code_02022808.h"
#include "main/code_0206efd8.h"

#pragma thumb on

void func_0203d68c(UnkStruct_020346f0 *a) {
    if ((a->mUnk_620 & 3) == 0) {
        u32 b = a->mUnk_41f;
        switch (a->mUnk_680) {
            case 1:
                if (b > 1) {
                    a->mUnk_41f = b - 1;
                    b = b - 1;
                    func_02090bd4(&a->mUnk_520, b);
                }
                if (b <= 1) {
                    a->mUnk_680 = 2;
                }
                break;
            case 2:
                if (b < 31) {
                    a->mUnk_41f = b + 1;
                    b = b + 1;
                    func_02090bd4(&a->mUnk_520, b);
                }
                if (b >= 31) {
                    a->mUnk_41f = 30;
                    a->mUnk_680 = 0;
                }
                break;
        }
    }
}

void func_0203d708(UnkStruct_020346f0 *a, Vec3 *b) {
    if (a->mUnk_680 != 0) {
        if (a->mUnk_4a4 == 18) {
            func_0203d68c(a);
            return;
        }
        switch (func_02042de0(a)) {
            case 8:
                if ((a->mUnk_620 & 3) == 0) {
                    func_0203d61c(a);
                }
                break;
            case 9:
                func_0203d5fc(a);
                break;
        }
    }
}

void func_0203d758(UnkStruct_020346f0 *a) {
    s32 d;
    s32 e;
    s32 f;
    s32 h;
    s32 b;
    for (b = 0; b < a->mUnk_5f0; b++) {
        Vec3 *c = a->vfunc_80();
        d = c->x;
        e = c->y;
        f = c->z;
        if (func_0206efd8((Unk020655e0C *) &a->mUnk_574[b]) != 0) {
            Vec3 g;
            g.x = d;
            g.y = e;
            g.z = f;
            h = func_0204487c(a->mUnk_5ec + b * (0x6488 / a->mUnk_5f0));
            s32 i;
            if (h >= 0) {
                i = data_020df688[(((h << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                i = -data_020df688[(((-h << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            g.x += -(i * 0x3000) >> 12;
            if (h < 0) {
                h = -h;
            }
            g.z += -(data_020df688[(((h << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * 0x1800) >> 12;
            Unk020655e0C *j = (Unk020655e0C *) ((u8 *) a->mUnk_574 + b * 8);
            g.y = func_0206ebb0(j)->y;
            func_0206ec18(j, &g);
        }
    }
    a->mUnk_5ec = func_0204487c(a->mUnk_5ec + 0x8e);
}

void func_0203d86c(UnkStruct_020346f0 *a) {
    if (a->mUnk_65d != 0) {
        a->mUnk_8c |= 1;
        a->mUnk_520.mUnk_33 = 1;
    } else {
        a->mUnk_8c &= ~1;
        if (a->mUnk_4a4 != 28) {
            a->mUnk_520.mUnk_33 = 0;
        }
    }
    if (a->mUnk_65d != 0) {
        if (a->vfunc_76()->y <= 0) {
            if ((a->mUnk_620 & 31) == 0) {
                func_02041f44(a, 1);
            }
            func_02041ee4(a, a->mUnk_41f);
        }
    }
}

void func_0203d8fc(UnkStruct_020346f0 *a, int b) {
    a->mUnk_665 = 0;
    u8 c = a->mUnk_65d;
    if (c != 0 || b != 0) {
        if (c != 0) {
            a->mUnk_8c |= 1;
        } else if (a->mUnk_4b8->mUnk_13 == 1) {
            s32 d = func_02058154(&a->mUnk_2fc, a->vfunc_76());
            s32 e = d - (a->vfunc_76()->y >> 9);
            if (e > 0) {
                a->mUnk_8a = e;
                a->mUnk_8c |= 2;
            } else {
                a->mUnk_8c &= ~2;
            }
            a->mUnk_8c &= ~1;
        } else {
            a->mUnk_8c |= 1;
            a->mUnk_665 = 1;
        }
        a->mUnk_520.mUnk_33 = 1;
    } else {
        a->mUnk_8c &= ~2;
        a->mUnk_8c &= ~1;
        u32 f = a->mUnk_618;
        if (f == 43 || f == 52 || f == 54) {
            a->mUnk_520.mUnk_33 = 1;
        } else {
            a->mUnk_520.mUnk_33 = 0;
        }
    }
    if (a->mUnk_8c & 2) {
        if (func_0206efd8((Unk020655e0C *) &a->mUnk_554) == 0) {
            func_02041e34(a, (Unk0206a318C *) &a->mUnk_554);
        }
        if (func_0206efd8((Unk020655e0C *) &a->mUnk_554) != 0) {
            Vec3 g;
            func_020b1468(&g, 0, a->mUnk_8a << 9, 0);
            func_0206eb40(&a->mUnk_554, &g);
        }
    } else if (func_0206efd8((Unk020655e0C *) &a->mUnk_554) != 0) {
        func_0206b4ac((Unk0206b4ac *) &a->mUnk_2f8->mUnk_19b0, (Unk0206b4acB *) &a->mUnk_554);
        Unk020655e0B *g = 0;
        a->mUnk_554 = g;
        if (g != 0) {
            a->mUnk_558 = g->mUnk_4c;
        } else {
            a->mUnk_558 = (s32) g;
        }
    }
}

void func_0203daa0(UnkStruct_020346f0 *a) {
    if (a->mUnk_520.mUnk_33 == 0) {
        s32 b = a->vfunc_76()->y;
        if (a->mUnk_4a4 == 20) {
            b = 0;
        } else if (a->mUnk_4a8 & 0x80) {
            b = 0;
        }
        s32 c = 32 - (b >> 31);
        if (c < 0) {
            c = 0;
        }
        if (c > 32) {
            c = 32;
        }
        if ((u32) c < a->mUnk_41f) {
            func_02090bd4(&a->mUnk_520, c);
        }
    }
}

void func_0203db0c(UnkStruct_020346f0 *a, Vec3 *b, int c) {
    s32 d = 0;
    if (a->vfunc_76()->y == 0) {
        switch (a->vfunc_7()) {
            case 28:
            case 29:
                d = 1;
                break;
            default:
                if (a->mUnk_4a0 != 1 && a->mUnk_65d != 0) {
                    d = 1;
                }
                break;
        }
    }
    if (d != 0 && (c & 7) == 0) {
        if (b->x != 0 || b->z != 0) {
            s32 f = func_020c1b28(b->x, b->z);
            f = func_0204487c(f + (func_02044ab4(2) != 0 ? 0x1922 : -0x1922));
            s32 g = func_02044ab4(0x800);
            Vec3 *h = a->vfunc_76();
            Vec3 i;
            i.x = h->x;
            i.y = h->y;
            i.z = h->z;
            s32 j;
            if (f >= 0) {
                j = data_020df688[(((f << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                j = -data_020df688[(((-f << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            i.x += -(g * j) >> 12;
            if (f < 0) {
                f = -f;
            }
            i.z += -(g * data_020df688[(((f << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) >> 12;
            Unk0206a318C k;
            func_0203ff9c(&k, a, 0x65, &i, 0, 0, 0xffff);
        }
    }
}

void func_0203dc48(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 c = 0;
    switch (a->vfunc_7()) {
        case 55:
            c = 100;
            break;
        case 56:
            c = 0x176;
            break;
        case 117:
            c = 0x13f;
            break;
        case 118:
            c = 0x179;
            break;
    }
    if (c != 0) {
        if ((a->mUnk_620 & 31) == 0) {
            if (b->x != 0 || b->z != 0) {
                if (a->vfunc_76()->y == 0) {
                    s32 d = func_020c1b28(b->x, b->z);
                    d = func_0204487c(d + (func_02044ab4(2) != 0 ? 0x1922 : -0x1922));
                    s32 e = func_02044ab4(0x400);
                    Vec3 *f = a->vfunc_76();
                    Vec3 g;
                    g.x = f->x;
                    g.y = f->y;
                    g.z = f->z;
                    s32 h;
                    if (d >= 0) {
                        h = data_020df688[(((d << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        h = -data_020df688[(((-d << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    g.x += -(e * h) >> 12;
                    if (d < 0) {
                        d = -d;
                    }
                    g.z += -(e * data_020df688[(((d << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) >> 12;
                    Unk0206a318C i;
                    func_0203fffc(&i, a, c, &g, 0, 0xffff);
                }
            }
        }
    } else {
        switch (a->vfunc_7()) {
            case 72:
            case 73:
                if (a->vfunc_76()->y == 0) {
                    if ((a->mUnk_620 & 15) == 0) {
                        if (b->x != 0 || b->z != 0) {
                            func_02042818(a);
                        }
                    }
                }
                break;
        }
    }
}

void func_0203dde4(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 c = 0;
    s32 d = 0;
    s32 e = func_020583fc(&a->mUnk_2fc, a->vfunc_76());
    switch (e) {
        case 0x100:
            if (a->vfunc_76()->y == 0) {
                if ((a->mUnk_620 & 15) == 0) {
                    func_020428ec(a);
                }
                c = 1;
                d = c;
            }
            break;
        case 8:
        case 16:
            if (a->vfunc_76()->y == 0) {
                if (a->mUnk_4a4 != 26) {
                    if ((a->mUnk_620 & 15) == 0) {
                        if (b->x != 0 || b->z != 0) {
                            func_02042818(a);
                        }
                    }
                    d = 1;
                }
            }
            break;
        default:
            if (a->vfunc_76()->y == 0) {
                if (a->mUnk_629 != 0) {
                    if ((a->mUnk_620 & 15) == 0) {
                        if (b->x != 0 || b->z != 0) {
                            func_020423e4(a);
                        }
                    }
                }
            }
            break;
    }
    if (d == 0) {
        switch (a->mUnk_4a4) {
            case 11:
                if (a->mUnk_4a0 != 1) {
                    func_0203dc48(a, b);
                }
                break;
            case 9:
                func_0203db0c(a, b, a->mUnk_620);
                break;
        }
    }
    if (a->mUnk_4a0 == 2 && a->mUnk_4a4 == 39 && (a->mUnk_620 & 31) == 0) {
        Vec3 f;
        func_020b1468(&f, 0, func_02042ab4(a), 4);
        Vec3 *g = a->vfunc_76();
        Vec3 h;
        h.x = g->x;
        h.y = g->y;
        h.z = g->z;
        Unk0206a318C i;
        func_0203ff9c(&i, a, 0x148, &h, 0, &f, 0xffff);
    }
    if (a->mUnk_4a0 == 2 && a->vfunc_4() == 137) {
        if (a->mUnk_706 != 0) {
            a->mUnk_706--;
            if (a->mUnk_706 == 0) {
                a->mUnk_706 = a->mUnk_704;
                a->mUnk_704 += a->mUnk_704 * 100 / 110;
                if (a->mUnk_704 > 0x320) {
                    a->mUnk_704 = 0x320;
                }
                Vec3 *f = a->vfunc_76();
                Vec3 g;
                g.x = f->x;
                g.y = f->y;
                g.z = f->z;
                Unk0206a318C h;
                func_0203fffc(&h, a, 0x11e, &g, 0, 0xffff);
                Unk0206a318C i;
                func_0203fffc(&i, a, 0x187, &g, 0, 0xffff);
            }
        }
    }
    func_0203d8fc(a, c);
    if (a->vfunc_7() == 82) {
        if (a->mUnk_3f8 == 12) {
            s32 f = -a->vfunc_76()->y << 7 >> 16;
            a->mUnk_8a = f;
            a->mUnk_8c |= 2;
            if (f >= -96 && (a->mUnk_620 & 15) == 0) {
                s32 g = a->vfunc_76()->x;
                s32 h = a->vfunc_76()->z + 0x1000;
                Vec3 i;
                func_020b1468(&i, g, 0, h);
                func_02042134(a, &i);
                Vec3 j;
                func_020b1468(&j, g - 0x2000, 0, h);
                func_02042134(a, &j);
                Vec3 k;
                func_020b1468(&k, g + 0x2000, 0, h);
                func_02042134(a, &k);
            }
        } else {
            a->mUnk_8c &= ~2;
        }
    }
}

void func_0203e0cc(UnkStruct_020346f0 *a, Vec3 *b) {
    if (a->mUnk_418 & 0x10) {
        func_0203d758(a);
        if (a->mUnk_658 != 0 && (a->mUnk_620 & 31) == 0) {
            func_02042518(a);
        }
        if (a->mUnk_626 != 0) {
            func_0203d86c(a);
        } else {
            func_0203dde4(a, b);
            func_0203daa0(a);
        }
    }
}

void func_0203e130(UnkStruct_020346f0 *a) {
    for (s32 b = 0; b < a->mUnk_5f0; b++) {
        Vec3 *c = a->vfunc_80();
        Vec3 d;
        d.x = c->x;
        d.y = c->y;
        d.z = c->z;
        if (func_0206efd8((Unk020655e0C *) &a->mUnk_574[b]) == 0) {
            Unk0206a318C e;
            func_0203fffc(&e, a, 0x127, &d, 0, 0xffff);
            a->mUnk_574[b].mUnk_00 = (s32) e.mUnk_00;
            a->mUnk_574[b].mUnk_04 = e.mUnk_04;
        }
    }
}
