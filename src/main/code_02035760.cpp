#include "main/code_02041584.h"
#include "main/code_02035760.h"
#include "main/code_0202d20c.h"
#include "main/code_0203041c.h"
#include "main/code_0203fd6c.h"
#include "main/code_02003260.h"
#include "main/code_02007048.h"
#include "main/code_02040018.h"
#include "main/code_02040d7c.h"
#include "main/code_02041714.h"
#include "main/code_02041724.h"
#include "main/code_02041f44.h"
#include "main/code_02044844.h"
#include "main/code_02044bd4.h"
#include "main/code_0205f738.h"
#include "main/code_020415d8.h"
#include "main/code_020355a4.h"
#include "main/code_02022808.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"
#include "main/code_0202cb30.h"

#pragma thumb on

// non-matching: size, frame: 0x7d4 vs 0x7dc; frame sub sp #100 vs #108; the Vec3 locals k, k2, k3 at +68, +80, +92 vs
// +12, +24, +36; 257 words differ (first +0x1da)
void func_02035760(UnkStruct_020346f0 *a, Vec3 *b) {
    Vec3 h;
    Vec3 g;
    Vec3 f;
    Vec3 l;
    Vec3 k4;
    int c;
    int d;
    int e;
    int i;
    Vec3 *q;
    switch (a->mUnk_61a) {
        case 0:
            func_02041f44(a, 0);
            if (a->mUnk_5f0 != 0) {
                a->mUnk_61a = 40;
                break;
            }
            b->y = b->y + (-(a->mUnk_2b4 >> 8) << 9);
            ((Unk0202d20cE *) &a->mUnk_4fc)->mUnk_00[0].func_v2(5);
            if (a->mUnk_62a != 0) {
                func_02040eb0(a);
            }
            a->mUnk_628 = 0;
            a->mUnk_65d = 0;
            if ((a->mUnk_4a8 & 0x10) == 0) {
                func_02035630(a);
            }
            func_0203fe78(a);
            func_020415bc(a);
            func_0203e94c(a);
            a->mUnk_637 = 1;
            a->mUnk_62e = 0x1000;
            a->mUnk_638 = 0;
            a->mUnk_88 = 0;
            e = a->mUnk_3b0;
            i = a->mUnk_3a8;
            a->mUnk_84 = i;
            a->mUnk_86 = e;
            a->mUnk_710 = 2;
            a->mUnk_714 = 0;
            d = func_02044044(a);
            if (d < 10) {
                c = 60;
            } else if (d <= 39) {
                c = 70;
            } else if (d <= 59) {
                c = 80;
            } else if (d <= 69) {
                c = 90;
            } else if (d <= 79) {
                c = 100;
            } else if (d <= 89) {
                c = 110;
            } else {
                c = 120;
            }
            if (func_02043f8c(a) != 0) {
                a->mUnk_638 = 1;
                c = 120;
                if (a->vfunc_4() == 139) {
                    func_020439cc(a);
                }
            }
            a->mUnk_61c = c + (a->mUnk_639 - 1) * 8;
            a->mUnk_61a = 1;
            break;
        case 1:
            func_020355a4(a);
            if (func_02040288(a) != 0) {
                if (a->mUnk_61c == 0) {
                    a->mUnk_61a = 2;
                }
            } else {
                d = (data_020f18ac->mUnk_7478 * 500) >> 12;
                q = &f;
                func_02040d7c(q, a);
                Vec3 k = *q;
                g = k;
                c = func_020414c8(a, &g);
                h = k;
                if (func_0204119c(a, &h) > 0x2000) {
                    func_0203a91c(a, b, 1000, c);
                }
                if (a->vfunc_76()->y > 0x2000) {
                    b->y = -d;
                }
            }
            break;
        case 2:
            a->mUnk_6c8 = 0x1000;
            if (a->mUnk_638 != 0) {
                a->mUnk_61a = 50;
                break;
            }
            a->mUnk_88 = 0;
            if (a->vfunc_7() != 82) {
                a->mUnk_62c = 4;
            }
            d = 0x40000 / a->mUnk_63e;
            d = (d * a->mUnk_63d) >> 12;
            if (d < 10) {
                a->mUnk_61c = 0;
            } else if (d <= 39) {
                a->mUnk_61c = 5;
            } else if (d <= 59) {
                a->mUnk_61c = 10;
            } else if (d <= 69) {
                a->mUnk_61c = 15;
            } else if (d <= 79) {
                a->mUnk_61c = 20;
            } else if (d <= 89) {
                a->mUnk_61c = 25;
            } else {
                a->mUnk_61c = 30;
            }
            d = a->vfunc_7();
            switch (d) {
                case 28:
                case 29:
                    a->mUnk_61c = 0;
                    a->mUnk_61a = 35;
                    break;
                default:
                    if (a->mUnk_61c != 0) {
                        func_0203fe28(a);
                        a->mUnk_61a = 20;
                    } else {
                        a->mUnk_61a = 30;
                    }
                    break;
            }
            break;
        case 20: {
            Vec3 k2 = *a->vfunc_76();
            if (a->mUnk_61c == 0) {
                a->mUnk_6c8 = a->mUnk_6c8 - 0x199;
            }
            k2.y = k2.y + a->mUnk_6c8;
            if (k2.y <= 0) {
                k2.y = 0;
                a->mUnk_6c8 = 0x1000;
                ((Unk0202d20cE *) &a->mUnk_4fc)->mUnk_00[0].func_v2(60);
                a->mUnk_65d = 0;
                a->mUnk_61a = 30;
            } else if (a->vfunc_7() != 82) {
                if (func_020043d8(a) != 0) {
                    a->mUnk_65d = 0;
                } else {
                    a->mUnk_65d = 1;
                    if (func_0203fdf4(a) != 0 && func_02044044(a) >= 100 && func_02041714(a) != 6) {
                        d = func_020415d8(a);
                        if (d == 1) {
                            d = 0;
                        }
                        if (d == 2) {
                            d = 3;
                        }
                        a->mUnk_6bc = func_02044844(d);
                        func_020415bc(a);
                        func_02041724(a, 6);
                    }
                }
            }
            a->vfunc_74(&k2);
            break;
        }
        case 30: {
            Vec3 k3 = *a->vfunc_76();
            a->mUnk_6c8 = a->mUnk_6c8 - 0x199;
            k3.y = k3.y + a->mUnk_6c8;
            if (k3.y <= 0) {
                k3.y = 0;
                a->mUnk_61a = 35;
                if (func_0203fdf4(a) != 0 && func_02044044(a) >= 100) {
                    func_02041724(a, 1);
                    a->mUnk_61a = 31;
                }
            }
            a->vfunc_74(&k3);
            break;
        }
        case 31:
            if (func_020020d4(a->mUnk_2a8, a->mUnk_38) != 0) {
                func_02041724(a, 7);
                a->mUnk_61a = 35;
            }
            break;
        case 35:
            if (a->mUnk_2f8->vfunc_42() != 0) {
                q = a->vfunc_80();
                UnkStruct_020f44bc_2 *m = data_020f44bc->mUnk_6f2c;
                if (m != 0) {
                    if (m->mUnk_19e8 != 0) {
                        func_02027274(m->mUnk_19e8, q);
                    }
                }
            }
            a->mUnk_637 = 0;
            ((Unk0202d20cE *) &a->mUnk_4fc)->mUnk_00[0].func_v2(6);
            a->mUnk_61a = 40;
            if (func_0203fdf4(a) != 0 && func_02044044(a) >= 100) {
                a->mUnk_61a = 36;
            }
            break;
        case 36:
            if (func_020020d4(a->mUnk_2a8, a->mUnk_38) != 0) {
                a->mUnk_61a = 40;
            }
            break;
        case 40:
            func_02035678(a);
            break;
        case 50: {
            Unk0205f738 *p = (Unk0205f738 *) ((u8 *) a->mUnk_2f8 + 0x374);
            if (p->mUnk_45 != 0) {
                func_0205f738(p, 0, 30);
            }
            func_02043fbc(a);
            a->mUnk_635 = 1;
            a->mUnk_61c = 30;
            a->mUnk_61a = 51;
            break;
        }
        case 51:
            func_020355a4(a);
            if (a->mUnk_61c == 0) {
                a->mUnk_88 = 0;
                if (a->vfunc_7() != 82) {
                    a->mUnk_62c = 4;
                }
                func_0203fe28(a);
                a->mUnk_660 = 1;
                d = a->vfunc_7();
                switch (d) {
                    case 28:
                    case 29:
                        a->mUnk_61a = 53;
                        break;
                    default:
                        a->mUnk_61a = 52;
                        break;
                }
            }
            break;
        case 52:
            q = a->vfunc_76();
            if (q->y > 0x1a000 && func_020403d0(a) != 0) {
                if (a->mUnk_498 != 0) {
                    for (i = 0; (u32) i < a->mUnk_498->mUnk_00->mUnk_00; i++) {
                        if (a->mUnk_498->mUnk_00 != 0 && (u32) i <= a->mUnk_498->mUnk_00->mUnk_00) {
                            a->mUnk_498->mUnk_214[i].mUnk_00->mUnk_84 |= 1;
                        }
                    }
                }
                a->mUnk_61a = 60;
            } else {
                q = a->vfunc_76();
                k4 = *q;
                k4.y = k4.y + a->mUnk_6c8;
                a->vfunc_74(&k4);
                if (a->vfunc_7() != 82) {
                    a->mUnk_65d = func_020043d8(a) == 0 ? 1 : 0;
                }
            }
            break;
        case 53:
            if (func_020043d8(a) == 0) {
                a->mUnk_61a = 60;
                break;
            }
            q = a->vfunc_76();
            l = *q;
            l.z = l.z - a->mUnk_6c8;
            b->z = b->z - a->mUnk_6c8;
            func_0203db0c(a, b, a->mUnk_620 & 1);
            b->z = b->z + a->mUnk_6c8;
            a->vfunc_74(&l);
            break;
        case 60:
            func_02041724(a, 0);
            d = a->vfunc_4();
            if (d == 8) {
                func_0202cd68(a, 6);
            } else if (d == 207) {
                func_0202cd68(a, 206);
            }
            a->mUnk_65d = 1;
            a->mUnk_8c |= 1;
            a->mUnk_520.mUnk_33 = 1;
            a->mUnk_418 &= ~0x10;
            ((Unk0202d20cE *) &a->mUnk_4fc)->mUnk_00[0].func_v2(54);
            func_0203fd6c(a, 115);
            break;
    }
}
