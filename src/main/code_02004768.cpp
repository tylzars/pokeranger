#include "main/code_02004768.h"
#include "main/code_020051a8.h"
#include "main/code_020054e0.h"
#include "main/code_0209b788.h"
#include "fixed_vector_math_4.h"
#include "fixed_vector_math.h"
#include "main/code_02004238.h"
#include "main/code_02004f54.h"
#include "main/code_020050cc.h"
#include "main/code_020075cc.h"
#include "main/code_01ff8000.h"
#include "main/code_0206a390.h"
#include "main/code_0206efd8.h"
#include "main/code_0206e8f0.h"
#include "main/code_02056768.h"
#include "main/code_020b11c4.h"
#include "main/code_02002e6c.h"
#include "main/code_02040018.h"
#include "main/code_020519cc.h"
#include "main/code_0209b1a4.h"
#include "main/code_0209b244.h"
#include "main/code_02002398.h"

#pragma thumb on

void func_02004ed4(UnkStruct_02007bc4 *a, s32 b) {
    if (b) {
        if ((a->mUnk_41c & 0x1000) == 0) {
            a->mUnk_41c |= 0x1000;
            a->mUnk_44a = 0;
        }
    } else {
        a->mUnk_41c &= ~0x1000;
    }
}

// non-matching: regs, order: the first parameter is held in r5 vs r4; the two blend steps keep the loaded word in a
// stack word at +0x18 / +0x1c and the result in r7 vs the loaded word in r7 and the first result at +0x18 / +0x1c, the
// masked halves in r4 vs r5; 101 words differ (first +0x4)
void func_02004a24(UnkStruct_02007bc4 *a) {
    u16 t;
    u16 w;
    Vec3 c;
    Vec3 d;
    Vec3 e;
    Vec3 f;
    Unk0206a318C g;
    Unk0206a318C h;
    s32 p;
    s32 n;
    s32 m;
    u32 i;
    u32 j;
    u16 k;
    u16 l;
    u8 o;
    u8 q;
    func_02004388((Character *) a);
    a->mUnk_40c = 0;
    a->mUnk_40e = 0x7fff;
    if ((a->mUnk_418 & 0x1000000) == 0) {
        n = func_02056784(&a->mUnk_2f8);
        m = a->mUnk_40e;
        func_020b11e8((m & 31) * (n & 31), 31);
        p = ((m & 0x3e0) >> 5) * ((n & 0x3e0) >> 5);
        i = func_020b11c4();
        func_020b11e8(p, 31);
        p = ((m & 0x7c00) >> 10) * ((n & 0x7c00) >> 10);
        l = func_020b11c4();
        k = FX_DivS32(p, 31);
        i |= l << 5;
        a->mUnk_40e = (k << 10) | i;
    }
    if ((a->mUnk_418 & 0x2000000) == 0) {
        n = func_02056768(&a->mUnk_2f8);
        m = a->mUnk_40e;
        func_020b11e8((m & 31) * (n & 31), 31);
        p = ((m & 0x3e0) >> 5) * ((n & 0x3e0) >> 5);
        j = func_020b11c4();
        func_020b11e8(p, 31);
        p = ((m & 0x7c00) >> 10) * ((n & 0x7c00) >> 10);
        l = func_020b11c4();
        k = FX_DivS32(p, 31);
        j |= l << 5;
        a->mUnk_40e = (k << 10) | j;
    }
    a->mUnk_410 = 0;
    a->mUnk_412 = 0;
    o = 0;
    m = a->mUnk_41c;
    if ((m & 8) != 0) {
        a->mUnk_448++;
        a->mUnk_410 = 0x5014;
        t = data_020f1880;
        if (t > 30) {
            w = t - 30;
            if (w <= 60) {
                o = (w * 30) / 60;
            } else {
                w = t - 90;
                if (w <= 5) {
                    o = 30;
                } else {
                    w = t - 95;
                    if (w <= 60) {
                        o = 30 - (w * 30) / 60;
                    }
                }
            }
        }
        a->mUnk_412 = o;
    } else if ((m & 4) != 0) {
        if (a->mUnk_448 == 120) {
            func_020050cc(a, 1);
        } else {
            p = a->mUnk_448 % 120;
            if (p == 0) {
                func_020075cc(&a->mUnk_420, 0x5014, 31, 60);
            } else if (p == 60) {
                func_020075cc(&a->mUnk_420, 0x5014, 0, 60);
            }
            func_01ff90a0(&a->mUnk_420);
            a->mUnk_448++;
            a->mUnk_410 = a->mUnk_420.mUnk_04;
            a->mUnk_412 = a->mUnk_420.mUnk_06;
        }
    }
    if ((a->mUnk_41c & 0xc) > 0 && (a->mUnk_448 & 31) == 0 && a->mUnk_44b == 0) {
        c = a->vfunc_124();
        d = *a->vfunc_130();
        func_020b1434(&d, &c);
        func_0206f048(
            &g, func_0206a390((u8 *) a->mUnk_2f8 + 0x19b0, 0x7d, (UnkStruct_020346f0 *) a, &d, 0, 0, 0xffff, 0, 0, 6));
        a->mUnk_44c = (s32) g.mUnk_00;
        a->mUnk_450 = g.mUnk_04;
    }
    m = a->mUnk_41c;
    if ((m & 0x200) != 0) {
        a->mUnk_449++;
    } else if ((m & 0x100) != 0) {
        a->mUnk_449++;
        if (a->mUnk_449 == 120) {
            func_02004f54(a, 1);
        }
    }
    if ((a->mUnk_41c & 0x300) > 0) {
        if (func_0206efd8((Unk020655e0C *) &a->mUnk_454) == 0) {
            if (a->mUnk_44b == 0) {
                e = a->vfunc_124();
                f = *a->vfunc_130();
                func_0206f048(&h, func_0206a390((u8 *) a->mUnk_2f8 + 0x19b0, 0x7e, (UnkStruct_020346f0 *) a, &f, 0, &e,
                                                0xffff, 0, 0, 6));
                a->mUnk_454 = (s32) h.mUnk_00;
                a->mUnk_458 = h.mUnk_04;
            }
        } else {
            func_0206eb40(&a->mUnk_454, (Vec3 *) &(const Vec3 &) a->vfunc_124());
        }
    }
    if ((a->mUnk_41c & 0x1000) != 0) {
        if (a->mUnk_44a == 0x20) {
            func_02004ed4(a, 0);
        } else {
            p = a->mUnk_44a % 16;
            if (p == 0) {
                func_020075cc(&a->mUnk_434, 31, 31, 8);
            } else if (p == 8) {
                func_020075cc(&a->mUnk_434, 31, 0, 8);
            }
            func_01ff90a0(&a->mUnk_434);
            a->mUnk_44a++;
            a->mUnk_410 = a->mUnk_434.mUnk_04;
            a->mUnk_412 = a->mUnk_434.mUnk_06;
        }
    }
    if (a->mUnk_44b != ((a->mUnk_418 & 0xe000) != 0)) {
        a->mUnk_44b = (a->mUnk_418 & 0xe000) != 0;
        q = a->mUnk_44b;
        func_0206e8f0(&a->mUnk_44c, q);
        func_0206e8f0(&a->mUnk_454, q);
    }
}

void func_02004768(UnkStruct_02007bc4 *a) {
    s32 b;
    s32 c;
    s32 d;
    a->mUnk_3b4 = a->mUnk_3b8 = a->mUnk_3bc = 0;
    if (*(s32 *) &a->mUnk_464 != 0) {
        ((Unk02012ef4B *) a->mUnk_464)->vfunc_08(a);
        a->mUnk_3fc = ((Unk02012ef4B *) a->mUnk_464)->vfunc_0c();
        a->mUnk_400 = ((Unk02012ef4B *) a->mUnk_464)->vfunc_10();
    } else if (a->vfunc_18c() == 0xff && (*(s32 *) &a->mUnk_474 != 0 || a->mUnk_468 != 0)) {
        if (a->mUnk_474 != 0) {
            func_0209b788(a->mUnk_474, a);
            a->mUnk_3fc = a->mUnk_474->mUnk_168;
            a->mUnk_400 = a->mUnk_474->mUnk_16c;
        } else if (a->mUnk_468 != 0) {
            ((Unk02012ef4B *) a->mUnk_468)->vfunc_08(a);
            a->mUnk_3fc = ((Unk02012ef4B *) a->mUnk_468)->vfunc_0c();
            a->mUnk_400 = ((Unk02012ef4B *) a->mUnk_468)->vfunc_10();
        } else {
            a->mUnk_3fc = a->mUnk_400 = 0;
        }
    } else {
        a->vfunc_100();
    }
    if (a->mUnk_3fc != 0 || a->mUnk_400 != 0) {
        if ((a->mUnk_418 & 0x1000) != 0) {
            func_02005598(a, func_020051a8(a));
        }
        b = (s32) (((s64) a->mUnk_3d0 * a->mUnk_3e0 + 0x800) >> 12);
        d = a->mUnk_3cc;
        if (d >= 0) {
            c = data_020df688[(((d << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            c = -data_020df688[(((-d << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        a->mUnk_3b4 = -(c * b) >> 12;
        a->mUnk_3b8 = 0;
        b = (s32) (((s64) a->mUnk_3d0 * a->mUnk_3e0 + 0x800) >> 12);
        d = a->mUnk_3cc;
        if (d < 0) {
            d = -d;
        }
        c = data_020df688[(((d << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
        a->mUnk_3bc = -(c * b) >> 12;
    }
    c = VEC_Mag((Vec3 *) &a->mUnk_3b4);
    if (c > a->mUnk_3d4) {
        VEC_Normalize((Vec3 *) &a->mUnk_3b4, (Vec3 *) &a->mUnk_3b4);
        a->mUnk_3b4 = (s32) (((s64) a->mUnk_3b4 * a->mUnk_3d4 + 0x800) >> 12);
        a->mUnk_3b8 = (s32) (((s64) a->mUnk_3b8 * a->mUnk_3d4 + 0x800) >> 12);
        a->mUnk_3bc = (s32) (((s64) a->mUnk_3bc * a->mUnk_3d4 + 0x800) >> 12);
    } else if (c < a->mUnk_3d8) {
        a->mUnk_3b4 = a->mUnk_3b8 = a->mUnk_3bc = 0;
    }
    a->mUnk_3f0 = 0;
}
