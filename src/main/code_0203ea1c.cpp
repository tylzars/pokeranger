#include "main/code_0203ea1c.h"
#include "main/code_0203f224.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fd6c.h"
#include "main/code_02043054.h"
#include "main/code_020655e0.h"
#include "main/code_02065658.h"
#include "main/code_02065688.h"
#include "main/code_020656a4.h"
#include "main/code_020b132c.h"
#include "main/code_02041a8c.h"
#include "main/code_02041a04.h"
#include "main/code_02041954.h"
#include "main/code_0204186c.h"

// non-matching: frame, regs, order: the three-word copy from the offset-12 member loads r2, r1, r0 first then stores to
// the stack; here it loads and stores one word at a time with r1 as the base
void func_0203ea1c(UnkStruct_020346f0 *a, u32 b, Unk020655e0 *c) {
    u8 f = a->mUnk_66a;
    s32 v = 0;
    u16 g = a->mUnk_618;
    s32 h1, h2, h3, h4, h5, h6, h7, h8, h9, h10;
    Vec3 t1, t2, t3, t4, t5, t6, t7;
    Vec3 *w;
    switch (b & 0x67ffff) {
        case 0x400: {
            s32 h = func_0203f224(a, 14);
            if (f == 0 && h != 0 && g != 69) {
                func_0203e94c(a);
                a->mUnk_710 = h;
                a->mUnk_2be = 0;
                func_0203fd6c(a, 74);
            }
            break;
        }
        case 0x2: {
            if (a->mUnk_677 != 0) {
                break;
            }
            h8 = func_0203f224(a, 9);
            if (f != 0 || h8 == 0) {
                break;
            }
            if (g == 57 || g == 58 || g == 69) {
                if (c != 0 && func_020655e0(c) == 0) {
                    func_02065688(c);
                }
                break;
            }
            func_0203e94c(a);
            if (c != 0) {
                h8 += func_020655f4(c) / 10;
            }
            a->mUnk_710 = h8;
            if (c != 0 && func_020655e0(c) == 0) {
                func_02065688(c);
            }
            a->mUnk_2be = 0;
            func_02043054(a, c->mUnk_46);
            break;
        }
        case 0x10: {
            if (a->mUnk_623 != 0) {
                break;
            }
            if (a->vfunc_76()->y > 0) {
                break;
            }
            h7 = func_0203f224(a, 12);
            if (f != 0 || h7 == 0) {
                break;
            }
            if (g == 60) {
                if (c != 0 && func_020655e0(c) == 0) {
                    func_02065688(c);
                }
                break;
            }
            func_0203e94c(a);
            if (c != 0) {
                h7 += func_020655f4(c) / 10;
            }
            a->mUnk_710 = h7;
            if (c != 0) {
                t2 = c->mUnk_00;
                func_02041a8c(a, &t2);
            }
            if (c != 0 && func_020655e0(c) == 0) {
                func_02065688(c);
            }
            a->mUnk_2be = 0;
            func_0203fd6c(a, 60);
            break;
        }
        case 0x100: {
            if (a->mUnk_623 != 0) {
                break;
            }
            if (a->vfunc_76()->y > 0) {
                break;
            }
            h6 = func_0203f224(a, 3);
            if (f != 0 || h6 == 0) {
                break;
            }
            if (g == 61) {
                if (c != 0 && func_020655e0(c) == 0) {
                    func_02065688(c);
                }
                break;
            }
            func_0203e94c(a);
            if (c != 0) {
                h6 += func_020655f4(c) / 10;
            }
            a->mUnk_710 = h6;
            if (c != 0) {
                t3 = c->mUnk_00;
                func_02041a04(a, &t3);
            }
            if (c != 0 && func_020655e0(c) == 0) {
                func_02065688(c);
            }
            a->mUnk_2be = 0;
            func_0203fd6c(a, 61);
            break;
        }
        case 0x800: {
            h5 = func_0203f224(a, 5);
            if (f != 0 || h5 == 0) {
                break;
            }
            if (g == 63) {
                if (c != 0 && func_020655e0(c) == 0) {
                    func_02065688(c);
                }
                break;
            }
            func_0203e94c(a);
            if (c != 0) {
                h5 += func_020655f4(c) / 10;
            }
            a->mUnk_710 = h5;
            if (c != 0) {
                func_020418e0(a, 1);
            }
            if (c != 0 && func_020655e0(c) == 0) {
                func_02065688(c);
            }
            a->mUnk_2be = 0;
            func_0203fd6c(a, 63);
            break;
        }
        case 0x1000: {
            h4 = func_0203f224(a, 6);
            if (f != 0 || h4 == 0) {
                break;
            }
            if (g == 59) {
                if (c != 0 && func_020655e0(c) == 0) {
                    func_02065688(c);
                }
                break;
            }
            func_0203e94c(a);
            if (c != 0) {
                h4 += func_020655f4(c) / 10;
            }
            a->mUnk_710 = h4;
            if (c != 0 && func_020655e0(c) == 0) {
                func_02065688(c);
            }
            if (c != 0) {
                w = (Vec3 *) &c->mUnk_0c;
                t1 = *w;
                func_020b144c(&a->mUnk_6b0, &t1);
                a->mUnk_2be = 0;
                func_0203fd6c(a, 59);
            }
            break;
        }
        case 0x4: {
            h9 = func_0203f224(a, 10);
            if (f != 0 || h9 == 0 || c == 0) {
                break;
            }
            if (func_02065658(c) != 0x157) {
                if (func_020655e0(c) == 0) {
                    func_02065688(c);
                }
                break;
            }
            if (g == 67 || g == 69) {
                break;
            }
            a->mUnk_714 = c->mUnk_34->mUnk_2e8;
            if (a->mUnk_714 >= 0x1000) {
                func_0203e94c(a);
                a->mUnk_710 = h9 + func_020655f4(c) / 10;
                func_020656a4(c);
                a->mUnk_2be = 0;
                func_0203fd6c(a, 67);
            } else {
                func_02065688(c);
            }
            break;
        }
        case 0x200: {
            if (g == 68) {
                break;
            }
            h10 = func_0203f224(a, 4);
            if (f != 0 || h10 == 0 || g == 69 || c == 0) {
                break;
            }
            func_0203e94c(a);
            a->mUnk_710 = h10 + func_020655f4(c) / 10;
            if (func_020655e0(c) == 0) {
                func_02065688(c);
            }
            w = (Vec3 *) &c->mUnk_0c;
            t5 = *w;
            t4 = *func_020b1344(&t5, 0x4000);
            func_020b144c(&a->mUnk_6b0, &t4);
            a->mUnk_2be = 0;
            func_0203fd6c(a, 68);
            break;
        }
        case 0x20: {
            if (a->mUnk_676 != 0) {
                break;
            }
            if (a->mUnk_623 != 0) {
                break;
            }
            if (a->vfunc_76()->y > 0) {
                break;
            }
            h3 = func_0203f224(a, 13);
            if (f != 0 || h3 == 0) {
                break;
            }
            if (g == 69) {
                a->mUnk_659 = 1;
                break;
            }
            a->mUnk_659 = 1;
            func_0203e94c(a);
            if (c != 0) {
                h3 += func_020655f4(c) / 10;
            }
            a->mUnk_710 = h3;
            if (c != 0 && func_020655e0(c) == 0) {
                func_02065688(c);
            }
            w = &a->mUnk_3b4;
            t6 = *w;
            func_020b144c(&a->mUnk_6b0, &t6);
            a->mUnk_2be = 0;
            func_0203fd6c(a, 69);
            break;
        }
        case 0x80: {
            h2 = func_0203f224(a, 2);
            if (f != 0 || h2 == 0) {
                break;
            }
            if (g == 64) {
                if (c != 0 && func_020655e0(c) == 0) {
                    func_02065688(c);
                }
                break;
            }
            func_0203e94c(a);
            if (c != 0) {
                h2 += func_020655f4(c) / 10;
            }
            a->mUnk_710 = h2;
            if (c != 0) {
                t7 = c->mUnk_00;
                func_02041954(a, &t7);
            }
            if (c != 0 && func_020655e0(c) == 0) {
                func_02065688(c);
            }
            a->mUnk_2be = 0;
            func_0203fd6c(a, 64);
            break;
        }
        case 0x2000: {
            h1 = func_0203f224(a, 7);
            if (f != 0 || h1 == 0) {
                break;
            }
            if (g == 62) {
                if (c != 0 && func_020655e0(c) == 0) {
                    func_02065688(c);
                }
                break;
            }
            func_0203e94c(a);
            if (c != 0) {
                h1 += func_020655f4(c) / 10;
            }
            a->mUnk_710 = h1;
            if (c != 0 && func_020655e0(c) == 0) {
                func_02065688(c);
            }
            a->mUnk_2be = 0;
            func_0203fd6c(a, 62);
            break;
        }
        case 0x8:
        case 0x20000:
        case 0x40000:
            switch (b & 0x67ffff) {
                case 8:
                    v = func_0203f224(a, 11);
                    break;
                case 0x20000:
                    v = func_0203f224(a, 17);
                    break;
                case 0x40000:
                    v = func_0203f224(a, 18);
                    break;
            }
            if (f != 0 || v == 0) {
                break;
            }
            func_0203e94c(a);
            if (c != 0) {
                v += func_020655f4(c) / 10;
            }
            a->mUnk_710 = v;
            if (c != 0 && func_020655e0(c) == 0) {
                func_02065688(c);
            }
            a->mUnk_2be = 0;
            func_0203fd6c(a, 71);
            break;
        default:
            v = func_0203f224(a, 0);
            if (f != 0 || v == 0) {
                if (c != 0 && func_020655e0(c) == 0) {
                    func_020656a4(c);
                }
            } else if (g != 69 && g != 90) {
                func_0203e94c(a);
                a->mUnk_2be = 0;
                func_0203fd6c(a, 90);
            }
            break;
    }
}
