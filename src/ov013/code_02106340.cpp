#include "ov013/code_02106340.h"
#include "ov013/code_02102000.h"
#include "main/code_02007010.h"
#include "main/code_020b132c.h"
#include "main/code_020b2bd4.h"
#include "ov013/code_02106a00.h"
#include "ov013/code_02106be8.h"
#include "ov013/code_02106b24.h"
#include "ov013/code_020fa3a0_ov013.h"

static inline void func_ov013_02106340_inline(Vec3 *a, Vec3 *b) {
    Vec3 c;
    c.x = b->x;
    c.y = b->y;
    c.z = b->z;
    func_020b144c(a, &c);
}

void UnkStruct_02106a30::func_ov013_02106340(s32 a, s32 b) {
    s32 e;
    s32 f;
    s32 g;
    s32 j;
    s32 k;
    Vec3 v;
    Vec3 w;
    s32 h;
    s32 i;
    v.x = v.y = v.z = 0;
    w.x = w.y = w.z = 0;
    mUnk_0e[b] = mUnk_0c[b];
    mUnk_0c[b] = a;
    switch (mUnk_0c[b]) {
        case 0:
            mUnk_04[b]->mUnk_2e9 = 0;
            break;
        case 1:
            if (b == 0) {
                v.x = -0x1000;
                v.y = -0x400;
                v.z = 0x400;
                func_0200702c(mUnk_04[b], &v);
                func_ov013_02106b24(mUnk_04[b], -0x700, -0x400, 32);
            } else {
                v.x = 0x1000;
                v.y = -0x400;
                v.z = 0x400;
                func_0200702c(mUnk_04[b], &v);
                func_ov013_02106b24(mUnk_04[b], 0x700, -0x400, 32);
            }
            mUnk_04[b]->func_ov013_02106bc0(1);
            mUnk_04[b]->mUnk_2ea = 1;
            break;
        case 2:
            func_ov013_02106340_inline(&v, mUnk_04[b]->vfunc_08());
            if (b == 0) {
                f = mUnk_04[1]->mUnk_2d8;
                g = mUnk_04[1]->mUnk_2dc;
                func_ov013_02106340_inline(&w, mUnk_04[1]->vfunc_08());
            } else {
                f = mUnk_04[0]->mUnk_2d8;
                g = mUnk_04[0]->mUnk_2dc;
                func_ov013_02106340_inline(&w, mUnk_04[0]->vfunc_08());
            }
            for (i = 0; i < 10; i++) {
                h = (func_020b2bd4(mUnk_00, 5) * 44 - 96) << 5;
                e = (func_020b2bd4(mUnk_00, 4) * 24 - 44) << 5;
                if (func_ov013_02106228(v.x, v.y, h, e, w.x, v.y, f, g) == 0) {
                    break;
                }
            }
            if (i == 10 || v.x == h) {
                mUnk_04[b]->mUnk_2e9 = 0;
                mUnk_04[b]->func_ov013_02106bc0(3);
            } else {
                s32 d = v.x - h;
                if (d < 0) {
                    d = -d;
                }
                if (d > 0x800) {
                    func_ov013_02106b24(mUnk_04[b], h, e, 32);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                } else {
                    func_ov013_02106b24(mUnk_04[b], h, e, 8);
                    mUnk_04[b]->func_ov013_02106bc0(0);
                }
            }
            break;
        case 3:
            mUnk_04[b]->func_ov013_02106bc0(2);
            mUnk_04[b]->mUnk_2e9 = 0;
            break;
        case 4:
            if ((s8) mUnk_04[b]->mUnk_2e8 != 3) {
                mUnk_04[b]->mUnk_2e9 = 0;
                mUnk_04[b]->func_ov013_02106bc0(3);
            } else {
                func_ov013_02106340_inline(&v, mUnk_04[b]->vfunc_08());
                if (b == 0) {
                    j = mUnk_04[1]->mUnk_2d8;
                    k = mUnk_04[1]->mUnk_2dc;
                    func_ov013_02106340_inline(&w, mUnk_04[1]->vfunc_08());
                } else {
                    j = mUnk_04[0]->mUnk_2d8;
                    k = mUnk_04[0]->mUnk_2dc;
                    func_ov013_02106340_inline(&w, mUnk_04[0]->vfunc_08());
                }
                for (i = 0; i < 10; i++) {
                    h = (func_020b2bd4(mUnk_00, 5) * 44 - 96) << 5;
                    e = (func_020b2bd4(mUnk_00, 4) * 24 - 44) << 5;
                    if (func_ov013_02106228(v.x, v.y, h, e, w.x, v.y, j, k) == 0) {
                        break;
                    }
                }
                if (i == 10 || v.x == h) {
                    mUnk_04[b]->mUnk_2e9 = 0;
                    mUnk_04[b]->func_ov013_02106bc0(3);
                } else {
                    func_ov013_02106b24(mUnk_04[b], h, e, 32);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                }
            }
            break;
        case 5:
            mUnk_04[b]->mUnk_2e9 = 0;
            mUnk_04[b]->func_ov013_02106bc0(4);
            break;
        case 6:
            func_ov013_02106340_inline(&v, mUnk_04[b]->vfunc_08());
            if (b == 0) {
                if (v.x != -0x700) {
                    func_ov013_02106b24(mUnk_04[b], -0x700, -0x400, 64);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                    break;
                }
            } else {
                if (v.x != 0x700) {
                    func_ov013_02106b24(mUnk_04[b], 0x700, -0x400, 32);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                    break;
                }
            }
            mUnk_04[b]->func_ov013_02106b00(0);
            mUnk_04[b]->mUnk_2e9 = 0;
            mUnk_04[b]->func_ov013_02106bc0(5);
            break;
        case 7:
            func_ov013_02106340_inline(&v, mUnk_04[b]->vfunc_08());
            if (b == 0) {
                if (v.x != -0x700) {
                    func_ov013_02106b24(mUnk_04[b], -0x700, -0x400, 32);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                    break;
                }
            } else {
                if (v.x != 0x700) {
                    func_ov013_02106b24(mUnk_04[b], 0x700, -0x400, 32);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                    break;
                }
            }
            mUnk_04[b]->func_ov013_02106b00(0);
            mUnk_04[b]->mUnk_2e9 = 0;
            mUnk_04[b]->func_ov013_02106bc0(6);
            break;
        case 8:
            mUnk_04[b]->func_ov013_02106b00(0);
            mUnk_04[b]->mUnk_2e9 = 0;
            mUnk_04[b]->func_ov013_02106bc0(7);
            break;
        case 9:
            mUnk_04[b]->func_ov013_02106b00(0);
            mUnk_04[b]->mUnk_2e9 = 0;
            mUnk_04[b]->func_ov013_02106bc0(8);
            break;
        case 10:
            func_ov013_02106340_inline(&v, mUnk_04[b]->vfunc_08());
            if (v.x < 0) {
                h = -0x1000;
            } else {
                h = 0x1000;
            }
            if (v.y < 0) {
                e = -0xc00;
            } else {
                e = 0xc00;
            }
            func_ov013_02106b24(mUnk_04[b], h, e, 128);
            mUnk_04[b]->func_ov013_02106bc0(1);
            break;
    }
}
