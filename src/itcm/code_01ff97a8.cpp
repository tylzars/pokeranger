#include "itcm/code_01ff97a8.h"
#include "registers.h"
#include "main/code_02007bc4.h"
#include "main/code_02006dbc.h"
#include "main/code_02006fc8.h"
#include "main/code_02005c60.h"
#include "main/code_02007010.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"
#include "main/code_0200db4c.h"
#include "main/code_0200f410.h"
#include "main/code_02008c90.h"
#include "main/code_02058084.h"
#include "main/code_02058510.h"
#include "main/code_0206e858.h"
#include "main/code_0206efd8.h"
#include "main/code_02090a0c.h"
#include "main/code_020346f0.h"
#include "code_020c39b8.h"

#pragma thumb off

static inline Vec3 func_01ff97a8_inline(Vec3 *p) {
    Vec3 x;
    x.x = p->x & -0x200;
    x.y = p->y & -0x200;
    x.z = p->z & -0x200;
    return x;
}

struct Unk01ff97a8A : Vec3 {
    Unk01ff97a8A() {}
};

static inline Unk01ff97a8A func_01ff97a8_inline2(UnkStruct_02007bc4 *a) {
    Unk01ff97a8A x;
    x.x = a->mUnk_670;
    x.y = a->mUnk_674;
    x.z = a->mUnk_678;
    return x;
}

extern "C" void func_01ff97a8(UnkStruct_02007bc4 *a) {
    Billboard *p;
    Vec3 q;
    Unk0206a318C s;
    u8 c;
    u16 n;
    u16 n2, n3;
    s32 b;
    s32 d, g, h, i, j, k, l, m;

    if (func_02012ac0(a) != 0) {
        return;
    }
    if ((a->mUnk_418 & 0xe000) != 0) {
        return;
    }
    n2 = a->mUnk_40c;
    a->mUnk_94.mUnk_0e = n2;
    a->mUnk_8c |= 0x100;
    p = a->mUnk_6e0;
    if (p != 0) {
        p->mUnk_8c.mUnk_0e = n2;
        p->mUnk_84 |= 0x100;
    }
    n3 = a->mUnk_40e;
    SetBillboardColor(&a->mUnk_08, n3);
    if (a->mUnk_6e0 != 0) {
        SetBillboardColor(a->mUnk_6e0, n3);
    }
    b = a->mUnk_702;
    n = a->mUnk_410;
    c = a->mUnk_412;
    if (b != 0) {
        d = (b << 14) / (b + c);
        i = n & 0x1f;
        k = (31 - i) * d;
        g = (n & 0x3e0) >> 5;
        l = (31 - g) * d;
        j = (n & 0x7c00) >> 10;
        m = (31 - j) * d;
        h = i + (k >> 14);
        i = g + (l >> 14);
        g = j + (m >> 14);
        if (h > 31) {
            h = 31;
        } else if (h < 0) {
            h = 0;
        }
        if (i > 31) {
            i = 31;
        } else if (i < 0) {
            i = 0;
        }
        if (g > 31) {
            g = 31;
        } else if (g < 0) {
            g = 0;
        }
        n = h | (i << 5) | (g << 10);
        if (c > b) {
            c = c & 0xff;
        } else {
            c = b & 0xff;
        }
    }
    a->mUnk_94.mUnk_10 = n;
    a->mUnk_94.mUnk_0c = c;
    a->mUnk_8c |= 0x100;
    p = a->mUnk_6e0;
    if (p != 0) {
        p->mUnk_8c.mUnk_10 = n;
        p->mUnk_8c.mUnk_0c = c;
        p->mUnk_84 |= 0x100;
    }
    q = *a->vfunc_130();
    if ((GetProbeNonFlowCollisionAt(&a->mUnk_2fc, a->vfunc_130()) & 8) != 0) {
        if ((q.z / 0x1000 & 1) > 0) {
            q.y += 0x400;
        }
    }
    func_020b1434(&q, (Vec3 *) &(const Vec3 &) func_01ff97a8_inline2(a));
    Vec3 w = q;
    s32 u = func_02009ad8(a);
    s32 e = 1;
    s32 f = 0;
    if (a->mUnk_750 == 3) {
        e = f;
    }
    i = GetRampedTerrainHeight(&a->mUnk_2fc, &q);
    j = GetProbeTerrainDepth(&a->mUnk_2fc, &q);
    k = q.y >> 9;
    l = i - k;
    if (l > 0) {
        a->mUnk_8c |= 2;
        a->mUnk_8a = l;
        a->mUnk_507 = 1;
        if (IsAtFullTerrainHeight(&a->mUnk_2fc, &q) != 0) {
            f = 1;
        }
    } else if (e != 0 && (m = j - k) > 0) {
        a->mUnk_8c |= 2;
        a->mUnk_8a = m;
        q.y = -(m << 9);
        a->mUnk_507 = 1;
    } else {
        a->mUnk_8c &= ~2;
        l = a->mUnk_5f0;
        if (l == 7) {
            a->mUnk_507 = 1;
        } else if (l == 45) {
            a->mUnk_507 = 1;
        } else if (l == 29) {
            if ((a->mUnk_604 & 6) != 0) {
                a->mUnk_507 = 1;
            } else {
                a->mUnk_507 = 0;
            }
        } else {
            a->mUnk_507 = 0;
        }
    }
    if (f != 0) {
        if (IsEffectAlive(&a->mUnk_7e8) == 0) {
            func_0200de44(&s, a, i, a->mUnk_750 != 0);
            a->mUnk_7e8.mUnk_00 = s.mUnk_00;
            a->mUnk_7e8.mUnk_04 = s.mUnk_04;
        }
    } else {
        if (IsEffectAlive(&a->mUnk_7e8) != 0) {
            StopEffect(&a->mUnk_7e8);
        }
    }
    if (a->mUnk_750 != 0 && a->mUnk_6b8.mBillboard != 0) {
        k = w.y >> 9;
        l = i - k;
        if (l > 0) {
            a->mUnk_6e0->mUnk_84 |= 2;
            a->mUnk_6e0->mUnk_82 = l;
            a->mUnk_507 = 1;
        } else if (e != 0 && (j -= k) > 0) {
            a->mUnk_6e0->mUnk_84 |= 2;
            a->mUnk_6e0->mUnk_82 = j;
            w.y = -(j << 9);
            a->mUnk_507 = 1;
        } else {
            a->mUnk_6e0->mUnk_84 &= ~2;
        }
    }
    b = GetShadowFullAlpha(&a->mUnk_4d4) * u >> 5;
    if (b > 31) {
        b = 31;
    } else if (b < 0) {
        b = 0;
    }
    a->mUnk_505 = b;
    SetBillboardPosition(&a->mUnk_08, (Vec3 *) &(const Vec3 &) func_01ff97a8_inline(&q));
    if (a->mUnk_614 != 0) {
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
        G3X_SetToonTable(func_02005c60());
        SetZSortPolygonAttr(&a->mUnk_08, 0, 2, 3, 21, u, 0);
    } else {
        SetZSortPolygonAttr(&a->mUnk_08, 0, 0, 3, 21, u, 0);
    }
    DrawOrAddZSort(&a->mUnk_08, q.z, 3);
    if (a->mUnk_6e0 != 0) {
        SetBillboardPosition(a->mUnk_6e0, (Vec3 *) &(const Vec3 &) func_01ff97a8_inline(&w));
        if (a->mUnk_614 != 0) {
            reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
            G3X_SetToonTable(func_02005c60());
            SetZSortPolygonAttr(a->mUnk_6e0, 0, 2, 3, 21, u, 0);
        } else {
            SetZSortPolygonAttr(a->mUnk_6e0, 0, 0, 3, 21, u, 0);
        }
        DrawOrAddZSort(a->mUnk_6e0, a->vfunc_130()->z - 10, 3);
    }
}
