#include "main/code_0203336c.h"
#include "main/code_020621d8.h"
#include "main/code_0203fe78.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203ff9c.h"
#include "main/code_02041584.h"
#include "main/code_0204186c.h"
#include "main/code_020415d8.h"
#include "main/code_02041624.h"
#include "main/code_02041724.h"
#include "main/code_02044844.h"
#include "main/code_0204487c.h"
#include "main/code_0206ec18.h"
#include "main/code_02042000.h"
#include "main/code_02041a28.h"
#include "main/code_02041ab0.h"
#include "main/code_0206a390.h"
#include "main/code_0206a318.h"
#include "main/code_020413cc.h"
#include "main/code_020414fc.h"
#include "main/code_02041324.h"
#include "main/code_02042474.h"
#include "main/code_0203a618.h"
#include "main/code_0203a91c.h"
#include "main/code_0203a99c.h"
#include "main/code_02040d7c.h"
#include "main/code_02040018.h"
#include "main/code_0202d20c.h"
#include "main/code_0203ea1c.h"
#include "main/code_02027080.h"
#include "main/code_02027124.h"
#include "main/code_020a5d28.h"
#include "main/code_0206be10.h"
#include "main/code_02003260.h"
#include "main/code_02040000.h"
#include "main/code_02043000.h"
#include "main/code_02062000.h"
#include "main/code_02070000.h"
#include "main/code_02042e7c.h"
#include "main/code_0204efa8.h"
#include "main/code_0207018c.h"
#include "main/code_020147d4.h"
#include "main/code_02070808.h"

#pragma thumb on
void func_0203431c(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 c = func_02041324(a) * 2;
    Unk0206a318C t;
    Vec3 u;
    Vec3 v;
    Vec3 x;
    switch (a->mUnk_61a) {
        case 0:
            if (a->mUnk_4a0 == 1) {
                a->mUnk_61a = 10;
            } else {
                a->mUnk_2b6 = 2;
                func_02040d7c(&v, a);
                a->mUnk_688 = v.x;
                a->mUnk_68c = v.y;
                a->mUnk_690 = v.z;
                a->mUnk_653 = 1;
                a->mUnk_6bc = func_020414fc(a);
                func_020415bc(a);
                func_0203a5d0(a);
                a->mUnk_61a = 1;
            }
            break;
        case 1:
            func_0203a618(a, b, c);
            if (a->vfunc_76()->y > 0) {
                func_0203a99c(a, b);
            } else {
                a->mUnk_61a = 2;
            }
            break;
        case 2:
            if (func_0203a618(a, b, c) != 0) {
                a->mUnk_61a = 10;
            }
            break;
        case 10: {
            s32 r;
            a->mUnk_2b6 = 1;
            r = func_020415d8(a);
            if (r == 1) {
                r = 0;
            }
            if (r == 2) {
                r = 3;
            }
            a->mUnk_6bc = func_02044844(r);
            func_020415bc(a);
            if (a->mUnk_4e4 != 0) {
                func_02041724(a, 10);
                a->mUnk_61a = 11;
            } else {
                func_02041724(a, 5);
                a->mUnk_61a = 12;
            }
            break;
        }
        case 11:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                a->mUnk_61a = 12;
            }
            break;
        case 12: {
            Vec3 *w = a->vfunc_76();
            u.x = w->x;
            u.y = w->y;
            u.z = w->z;
            func_0203ff9c(&t, a, 0x1a2, &u, NULL, NULL, 0xffff);
            a->mUnk_56c.mUnk_00 = (Unk020655e0B *) t.mUnk_00;
            a->mUnk_56c.mUnk_04 = t.mUnk_04;
            a->mUnk_61e = a->vfunc_34();
            a->mUnk_710 = 0;
            a->mUnk_61c = 10;
            a->mUnk_61a = 13;
            break;
        }
        case 13:
            if (a->mUnk_61c == 0) {
                if (a->mUnk_61e > 0 && data_020f4724->mUnk_204 < data_020f4724->mUnk_0b4.mUnk_104) {
                    func_02070838(data_020f4724);
                    ((Unk0202d20cE *) &a->mUnk_4fc)->mUnk_00[0].func_v2(0x3a);
                    a->mUnk_61e--;
                } else {
                    a->mUnk_61e = 0;
                }
                if (a->mUnk_61e <= 0) {
                    func_02062218(OFFSET_PTR(Unk02063384, data_020f4724, 0xb4), 0);
                    a->mUnk_61a = 14;
                } else {
                    if (a->mUnk_710 == 0) {
                        a->mUnk_710 = 1;
                        func_02062218(OFFSET_PTR(Unk02063384, data_020f4724, 0xb4), 1);
                    }
                    a->mUnk_61c = 10;
                }
            }
            break;
        case 14:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                func_0203e94c(a);
                func_0206be10((Unk020698d4 *) ((u8 *) a->mUnk_2f8 + 0x19b0), (s32) a);
                if (a->mUnk_4e8 != 0) {
                    func_02041724(a, 11);
                    a->mUnk_61a = 15;
                } else {
                    func_02041724(a, 0);
                    a->mUnk_61a = 16;
                }
            }
            break;
        case 15:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                func_02041724(a, 0);
                a->mUnk_61a = 16;
            }
            break;
        case 16:
            if (a->mUnk_4a0 == 1) {
                func_0203fd6c(a, 2);
            } else {
                a->mUnk_61a = 20;
            }
            break;
        case 20: {
            a->mUnk_2b6 = 2;
            func_02040480(&x, a, 1);
            a->mUnk_688 = x.x;
            a->mUnk_68c = x.y;
            a->mUnk_690 = x.z;
            a->mUnk_6bc = func_020414fc(a);
            func_020415bc(a);
            func_0203a5d0(a);
            a->mUnk_61a = 21;
            break;
        }
        case 21:
            func_0203a618(a, b, c);
            if (func_02040444(a) != 0) {
                a->mUnk_61a = 22;
            }
            break;
        case 22:
            b->y = b->y + 0x800;
            func_0203a91c(a, b, c, a->mUnk_6bc);
            if (func_020403d0(a) != 0) {
                data_020f18c8->vfunc_79(0);
                if (data_020f44bc->mUnk_6f2c != 0 && data_020f44bc->mUnk_6f2c->mUnk_19e8 != 0) {
                    func_020273bc(data_020f44bc->mUnk_6f2c->mUnk_19e8, 0, 0, 0);
                }
                func_0203fd6c(a, 2);
            }
            break;
    }
}

s32 func_020342c8(UnkStruct_020346f0 *a) {
    s16 t = a->vfunc_34();
    s32 n = data_020f4724->mUnk_204;
    if (n <= 1) {
        return 0;
    }
    switch (t) {
        case 1:
            n = n / 3;
            break;
        case 2:
            n = n / 4;
            break;
        default:
            n = n / 2;
            break;
    }
    if (n <= 0) {
        n = 1;
    }
    return n;
}

void func_020342c4() {}

void func_02033ff8(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 c = func_02041324(a) * 2;
    switch (a->mUnk_61a) {
        case 0: {
            Vec3 v;
            a->mUnk_2b6 = 2;
            if (data_020f44bc->mUnk_6f2c != 0) {
                data_020f44bc->mUnk_6f2c->vfunc_62(a);
            }
            func_02040d7c(&v, a);
            a->mUnk_688 = v.x;
            a->mUnk_68c = v.y;
            a->mUnk_690 = v.z;
            a->mUnk_653 = 1;
            a->mUnk_6bc = func_020414fc(a);
            func_020415bc(a);
            func_0203a5d0(a);
            a->mUnk_61a = 1;
            break;
        }
        case 1:
            func_0203a618(a, b, c);
            if (a->vfunc_76()->y > 0) {
                func_0203a99c(a, b);
            } else {
                a->mUnk_61a = 2;
            }
            break;
        case 2:
            if (func_0203a618(a, b, c) != 0) {
                a->mUnk_61a = 10;
            }
            break;
        case 10:
            a->mUnk_2b6 = 1;
            func_02041724(a, 3);
            a->mUnk_710 = func_020342c8(a);
            a->mUnk_714 = 0;
            a->mUnk_61c = 0;
            a->mUnk_61a = 11;
            break;
        case 11:
            if (a->mUnk_61c == 0) {
                a->mUnk_61c = 10;
                func_0207085c(data_020f4724);
                func_020a5d28(data_020f4fb8, 0x2051);
                a->mUnk_714 = a->mUnk_714 + 0x168;
                a->mUnk_710 = a->mUnk_710 - 1;
                if (a->mUnk_710 <= 0) {
                    s32 x = a->vfunc_35();
                    s32 y = a->mUnk_714;
                    s32 z = a->vfunc_33();
                    if (data_020f44bc->mUnk_6f2c != 0 && data_020f44bc->mUnk_6f2c->mUnk_19e8 != 0) {
                        func_020273bc(data_020f44bc->mUnk_6f2c->mUnk_19e8, z, y, x);
                    }
                    a->mUnk_61a = 12;
                }
            }
            break;
        case 12:
            if (a->mUnk_61c == 0) {
                func_020a5d28(data_020f4fb8, 0x204c);
                a->mUnk_61a = 13;
            }
            break;
        case 13:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                func_02041724(a, 0);
                a->mUnk_61a = 20;
            }
            break;
        case 20: {
            Vec3 v;
            a->mUnk_2b6 = 2;
            func_02040480(&v, a, 1);
            a->mUnk_688 = v.x;
            a->mUnk_68c = v.y;
            a->mUnk_690 = v.z;
            a->mUnk_653 = 1;
            a->mUnk_6bc = func_020414fc(a);
            func_020415bc(a);
            func_0203a5d0(a);
            a->mUnk_61a = 21;
            break;
        }
        case 21:
            func_0203a618(a, b, c);
            if (func_02040444(a) != 0) {
                a->mUnk_61a = 22;
            }
            break;
        case 22:
            b->y = b->y + 0x800;
            func_0203a91c(a, b, c, a->mUnk_6bc);
            if (func_020403d0(a) != 0) {
                if (data_020f44bc->mUnk_6f2c != 0) {
                    data_020f44bc->mUnk_6f2c->vfunc_63();
                }
                func_0203fd6c(a, 2);
            }
            break;
    }
}

void func_02033ff4() {}

void func_02033ff0() {}

void func_02033c78(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 c = func_02041324(a) * 2;
    switch (a->mUnk_61a) {
        case 0: {
            Vec3 v;
            a->mUnk_2b6 = 2;
            func_02040d7c(&v, a);
            a->mUnk_688 = v.x;
            a->mUnk_68c = v.y;
            a->mUnk_690 = v.z;
            a->mUnk_6bc = func_020414fc(a);
            func_020415bc(a);
            if (a->mUnk_4a4 == 10) {
                a->vfunc_74((Vec3 *) &a->mUnk_688);
                func_02041724(a, 11);
                a->mUnk_61a = 3;
            } else {
                a->mUnk_653 = 1;
                func_0203a5d0(a);
                a->mUnk_61a = 1;
            }
            break;
        }
        case 1:
            func_0203a618(a, b, c);
            if (a->vfunc_76()->y > 0) {
                func_0203a99c(a, b);
            } else {
                a->mUnk_61a = 2;
            }
            break;
        case 2:
            if (func_0203a618(a, b, c) != 0) {
                a->mUnk_61a = 10;
            }
            break;
        case 3:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                func_02041724(a, 0);
                a->mUnk_61a = 10;
            }
            break;
        case 10:
            a->mUnk_2b6 = 1;
            func_02041724(a, 3);
            func_02042e7c(a);
            a->mUnk_61a = 11;
            break;
        case 11:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                func_02041724(a, 0);
                a->mUnk_2f8->vfunc_64();
                a->mUnk_61a = 20;
            }
            break;
        case 20: {
            UnkStruct_020346f0 *p;
            for (p = a->mUnk_48c->mUnk_00; p != 0; p = p->mUnk_490) {
                if (p != a && (p->mUnk_418 & 0x10) && p->mUnk_4a0 == 2 && (p->mUnk_2bf & 1) && p->mUnk_639 == 0) {
                    func_0203ea1c(p, 0x400, 0);
                }
            }
            if (a->mUnk_4a4 == 10) {
                func_02041724(a, 5);
                a->mUnk_61a = 23;
            } else {
                Vec3 v;
                a->mUnk_2b6 = 2;
                func_02040480(&v, a, 1);
                a->mUnk_688 = v.x;
                a->mUnk_68c = v.y;
                a->mUnk_690 = v.z;
                a->mUnk_653 = 1;
                a->mUnk_6bc = func_020414fc(a);
                func_020415bc(a);
                func_0203a5d0(a);
                a->mUnk_61a = 21;
            }
            break;
        }
        case 21:
            func_0203a618(a, b, c);
            if (func_02040444(a) != 0) {
                a->mUnk_61a = 22;
            }
            break;
        case 22:
            b->y = b->y + 0x800;
            func_0203a91c(a, b, c, a->mUnk_6bc);
            if (func_020403d0(a) != 0) {
                a->mUnk_61a = 30;
            }
            break;
        case 23:
            if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
                func_02041724(a, 0);
                a->mUnk_61a = 30;
            }
            break;
        case 30: {
            UnkStruct_020346f0 *p;
            for (p = a->mUnk_48c->mUnk_00; p != 0; p = p->mUnk_490) {
                if (p != a && (p->mUnk_418 & 0x10) && (p->mUnk_418 & 0x10) && p->mUnk_4a0 == 2) {
                    func_02043418(p);
                }
            }
            func_020a5d28(data_020f4fb8, 0x2018);
            if (data_020f44bc->mUnk_6f2c != 0) {
                data_020f44bc->mUnk_6f2c->vfunc_63();
            }
            data_020f18c8->vfunc_79(0);
            if (data_020f44bc->mUnk_6f2c != 0 && data_020f44bc->mUnk_6f2c->mUnk_19e8 != 0) {
                func_020273bc(data_020f44bc->mUnk_6f2c->mUnk_19e8, 0, 0, 0);
            }
            func_0203fd6c(a, 2);
            break;
        }
    }
}

void func_02033c50(UnkStruct_020346f0 *a, Vec3 *b) {
    if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
        func_02041724(a, 0);
        func_0203fd6c(a, 2);
    }
}

void func_02033ae8(UnkStruct_020346f0 *a, Vec3 *b) {
    switch (a->mUnk_61a) {
        case 0:
            func_0203fe78(a);
            func_02041584(a);
            a->mUnk_61e = a->mUnk_710;
            if (func_02040ddc(a) != 0) {
                a->mUnk_61a = 2;
            } else {
                a->mUnk_6c8 = 0x1000;
                b->y = b->y + a->mUnk_6c8;
                a->mUnk_61a = 1;
            }
            break;
        case 1:
            a->mUnk_6c8 = a->mUnk_6c8 - 0x199;
            b->y = a->mUnk_6c8;
            if (b->y + a->vfunc_76()->y <= 0) {
                b->y = -a->vfunc_76()->y;
                if (a->mUnk_61e == 0) {
                    a->mUnk_677 = 60;
                    func_02041724(a, 0);
                    func_0203fd6c(a, 2);
                } else {
                    a->mUnk_61c = 30;
                    func_0203a5d0(a);
                    func_02040518(a);
                    a->mUnk_61a = 2;
                }
            } else if ((a->mUnk_620 & 7) == 0) {
                func_02042474(a);
            }
            break;
        case 2:
            if (func_0203a618(a, b, func_020413cc(a, 0x300)) != 0) {
                a->mUnk_61c = 0;
            }
            if (a->mUnk_61c == 0) {
                a->mUnk_61a = 1;
            }
            a->mUnk_6bc = func_020414fc(a);
            func_020415bc(a);
            break;
    }
    a->mUnk_62b = (a->mUnk_620 & 3) == 0 ? 1 : 0;
    if (a->mUnk_61e != 0) {
        a->mUnk_61e--;
    }
}

// non-matching: order: +0x12a has adds r3, r2, #0; ands r3, r0; cmp r3, #0; the other has ands r2, r0; cmp r2, #0 and a
// second ldr r2, [r1, #0] (4 words) second ldr r2, [r1, #0]
void func_02033938(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 c = func_020413cc(a, 0x100);
    switch (a->mUnk_61a) {
        case 0:
            func_0203fe78(a);
            func_02041584(a);
            a->mUnk_6bc = func_0204487c(a->mUnk_6bc + 0x3244);
            func_020415bc(a);
            if (func_02040ddc(a) != 0) {
                a->mUnk_61a = 10;
            } else {
                a->mUnk_6c8 = 0xbb8;
                b->y = b->y + a->mUnk_6c8;
                a->mUnk_61a = 1;
            }
            break;
        case 1:
            a->mUnk_6c8 = a->mUnk_6c8 - 0x190;
            func_0203a91c(a, b, c, a->mUnk_6bc);
            b->y = a->mUnk_6c8;
            if (b->y + a->vfunc_76()->y < 0) {
                b->y = -a->vfunc_76()->y;
                a->mUnk_61a = 100;
            } else if ((a->mUnk_620 & 7) == 0) {
                func_02042474(a);
            }
            break;
        case 10:
            func_0203a91c(a, b, c, a->mUnk_6bc);
            if (a->mUnk_61c == 0) {
                b->y = -a->vfunc_76()->y;
                a->mUnk_61a = 100;
            } else if ((a->mUnk_620 & 7) == 0) {
                func_02042474(a);
            }
            break;
        case 100:
            if (a->mUnk_4a8 & 0x800) {
                a->mUnk_4a8 &= ~0x800;
                a->mUnk_67e = 0;
            }
            a->mUnk_677 = 40;
            func_02041724(a, 0);
            func_0203fd6c(a, 2);
            break;
    }
    a->mUnk_62b = (a->mUnk_620 & 3) == 0 ? 1 : 0;
}

void func_020337d0(UnkStruct_020346f0 *a, Vec3 *b) {
    switch (a->mUnk_61a) {
        case 0:
            func_0203fe78(a);
            func_02041724(a, 0);
            func_02041584(a);
            a->mUnk_6c8 = 0x555;
            b->y = b->y + a->mUnk_6c8;
            a->mUnk_61a = 1;
            break;
        case 1:
            a->mUnk_6c8 = a->mUnk_6c8 - 0x199;
            b->y = a->mUnk_6c8;
            b->x = a->mUnk_6b0.x;
            b->z = a->mUnk_6b0.z;
            if (b->y + a->vfunc_76()->y < 0) {
                b->y = -a->vfunc_76()->y;
                func_02041584(a);
                a->mUnk_2b6 = 2;
                a->mUnk_61e = a->mUnk_710;
                a->mUnk_61c = 0;
                func_0204186c(a, 1);
                a->mUnk_61a = 10;
            }
            break;
        case 10:
            if (a->mUnk_61c == 0) {
                s32 r = func_020415d8(a);
                a->mUnk_61c = 30;
                s32 c = r == 0 ? 3 : 0;
                func_02041624(a, c);
                a->mUnk_6bc = func_02044844(c);
            }
            if ((a->mUnk_620 & 0x1f) == 0) {
                func_020425e0(a);
            }
            if (a->mUnk_61e != 0) {
                a->mUnk_61e--;
                if (a->mUnk_61e == 0) {
                    func_0204186c(a, 0);
                    func_02041724(a, 0);
                    func_0203fd6c(a, 2);
                }
            }
            break;
    }
    a->mUnk_62b = (a->mUnk_620 & 3) == 0 ? 1 : 0;
}

void func_02033690(UnkStruct_020346f0 *a, Vec3 *b) {
    switch (a->mUnk_61a) {
        case 0:
            func_0203fe78(a);
            func_02041584(a);
            b->y = -a->vfunc_76()->y;
            a->mUnk_2b6 = 2;
            a->mUnk_61e = a->mUnk_710;
            a->mUnk_61c = 0;
            a->mUnk_61a = 1;
            break;
        case 1:
            if (a->mUnk_61c == 0) {
                s32 r = func_020415d8(a);
                a->mUnk_61c = 30;
                s32 c = r == 0 ? 3 : 0;
                func_02041624(a, c);
                a->mUnk_6bc = func_02044844(c);
            }
            if ((a->mUnk_620 & 0x1f) == 0) {
                func_020425e0(a);
            }
            if (a->mUnk_61e != 0) {
                a->mUnk_61e--;
                if (a->mUnk_61e == 0) {
                    func_02041ab0(a, 0);
                    func_02041724(a, 0);
                    func_0203fd6c(a, 2);
                }
            }
            break;
    }
    if ((a->mUnk_61e & 0x3f) == 0) {
        Vec3 v;
        Vec3 *w = a->vfunc_80();
        v.x = w->x;
        v.y = w->y;
        v.z = w->z;
        Unk0206a318C t;
        func_0206f048(&t, func_0206a390(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0xa5, 0, &v, 0, 0, 0xffff, 0, 0, 6));
    }
}

void func_020335b4(UnkStruct_020346f0 *a, Vec3 *b) {
    switch (a->mUnk_61a) {
        case 0:
            func_0203fe78(a);
            func_02041584(a);
            b->y = -a->vfunc_76()->y;
            a->mUnk_2b6 = 2;
            a->mUnk_61e = a->mUnk_710;
            a->mUnk_61c = 0;
            a->mUnk_61a = 1;
            break;
        case 1:
            if (a->mUnk_61c == 0) {
                s32 r = func_020415d8(a);
                a->mUnk_61c = 30;
                s32 c = r == 0 ? 3 : 0;
                func_02041624(a, c);
                a->mUnk_6bc = func_02044844(c);
            }
            if ((a->mUnk_620 & 0x1f) == 0) {
                func_020425e0(a);
            }
            if (a->mUnk_61e != 0) {
                a->mUnk_61e--;
                if (a->mUnk_61e == 0) {
                    func_02041a28(a, 0);
                    func_02041724(a, 0);
                    func_0203fd6c(a, 2);
                }
            }
            break;
    }
}

void func_020334f8(UnkStruct_020346f0 *a, Vec3 *b) {
    switch (a->mUnk_61a) {
        case 0:
            func_0203fe78(a);
            func_02041584(a);
            a->mUnk_2b6 = 2;
            a->mUnk_61e = a->mUnk_710;
            a->mUnk_61c = 0;
            a->mUnk_61a = 1;
            break;
        case 1:
            if (a->mUnk_61c == 0) {
                s32 c;
                s32 r = func_020415d8(a);
                a->mUnk_61c = 30;
                c = r == 0 ? 3 : 0;
                func_02041624(a, c);
                a->mUnk_6bc = func_02044844(c);
            }
            if ((a->mUnk_620 & 0x1f) == 0) {
                func_020425e0(a);
            }
            if (a->mUnk_61e != 0) {
                a->mUnk_61e--;
                if (a->mUnk_61e == 0) {
                    func_020418e0(a, 0);
                    func_0203fd6c(a, 2);
                }
            }
            break;
    }
}

// non-matching: size: pool constant: the multiplies by 0x30 and 0x18 use mov immediates, not pool words
void func_0203336c(UnkStruct_020346f0 *a, Vec3 *b) {
    Vec3 v;
    Vec3 *w = a->vfunc_80();
    v.x = w->x;
    v.y = w->y;
    v.z = w->z;
    switch (a->mUnk_61a) {
        case 0: {
            func_02041724(a, 0);
            func_0203fe78(a);
            a->mUnk_2b7 |= 1;
            a->mUnk_61c = a->mUnk_710;
            func_0203e94c(a);
            Unk0206a318C t;
            func_0203ff9c(&t, a, 0x172, &v, NULL, NULL, 0xffff);
            a->mUnk_56c.mUnk_00 = (Unk020655e0B *) t.mUnk_00;
            a->mUnk_56c.mUnk_04 = t.mUnk_04;
            a->mUnk_714 = func_02044844(a->mUnk_3f4);
            a->mUnk_61a = 1;
            break;
        }
        case 1: {
            if (a->mUnk_61c == 0) {
                func_0203e94c(a);
                a->mUnk_2b7 &= ~1;
                func_0203fd6c(a, 2);
            } else {
                s32 o = a->mUnk_714;
                s32 p;
                if (o >= 0) {
                    p = data_020df688[(((o << 16) / 0x6488 & 0xffff) >> 4) * 2];
                } else {
                    p = -data_020df688[(((-o << 16) / 0x6488 & 0xffff) >> 4) * 2];
                }
                v.x += -(p * 0x30) >> 12;
                s32 q = o < 0 ? -o : o;
                v.z += -(data_020df688[(((q << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * 0x18) >> 12;
                func_0206ec18(&a->mUnk_56c, &v);
                a->mUnk_714 = func_0204487c(o + 0x359);
                a->mUnk_6bc = a->mUnk_714;
                func_020415bc(a);
            }
            break;
        }
    }
}
#pragma thumb off
