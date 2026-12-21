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

// non-matching: frame, pool, regs, order: sub sp, #148 vs sub sp, #132; the first parameter is held in r5 vs r4; the
// temporaries of the three blend steps are in r4, r6, r7 vs r5, r6, r7; the stack slots at +0x18 and +0x1c are laid
// out differently vs swapped in order; 207 words differ (first +0x0)
void func_02004a24(UnkStruct_02007bc4 *a) {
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
    u32 k;
    u32 l;
    u8 o;
    u8 q;
    func_02004388((UnkStruct_0200568c *) a);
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
        n = data_020f1880;
        if (n > 30) {
            m = n - 30;
            if (m <= 60) {
                o = (m * 30) / 60;
            } else {
                m = n - 90;
                if (m <= 5) {
                    o = 30;
                } else {
                    m = n - 95;
                    if (m <= 60) {
                        o = 30 - (m * 30) / 60;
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
            Vec3 b = a->vfunc_124();
            func_0206eb40(&a->mUnk_454, &b);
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

// non-matching: size: the first test at +0x1c forms this + 0x464 in r1 (adds r1, r4, r1 / ldr r2, [r1]) and the
// first call loads through it, where the loads are direct from r4 here; the tests of the words at +0x474 and +0x468 are
// reloaded after the join where r0 is reused here; 8 bytes smaller
void func_02004768(UnkStruct_02007bc4 *a) {
    s32 b;
    s32 c;
    s32 d;
    a->mUnk_3b4 = a->mUnk_3b8 = a->mUnk_3bc = 0;
    if (a->mUnk_464 != 0) {
        ((Unk02012ef4B *) a->mUnk_464)->vfunc_08(a);
        a->mUnk_3fc = ((Unk02012ef4B *) a->mUnk_464)->vfunc_0c();
        a->mUnk_400 = ((Unk02012ef4B *) a->mUnk_464)->vfunc_10();
    } else if (a->vfunc_18c() == 0xff && (a->mUnk_474 != 0 || a->mUnk_468 != 0)) {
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
