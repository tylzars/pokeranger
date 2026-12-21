#include "main/code_020d3fc0.h"
#include "main/code_020d59ac.h"
#include "code_020d5044.h"

#pragma thumb off
#pragma optimize_for_size off

// non-matching: frame, regs, order: push {r4-r9, sl, fp, lr} vs push {r4-r9, sl, lr}; sub sp, sp, #52 vs sub sp, sp,
// #48; 178 words differ (first +0x4)
u8 *func_020d3fc0(double a, u8 *b, Unk020d4de0 c) {
    Unk020d4738 d;
    Unk020d4618 e;
    u8 *p;
    s32 f;
    s32 g;
    s32 h;
    s32 t;
    s32 u;
    s32 i;
    s32 j;
    s32 k;
    u8 *q;
    s32 m;
    s32 n;
    s32 o;
    s32 r;
    s32 l;
    s32 s;

    f = c.mUnk_05;
    g = c.mUnk_12;
    h = c.mUnk_03;
    t = c.mUnk_01;
    d.mUnk_00 = 0;
    d.mUnk_02 = 32;
    func_020d5ef4(&d, a, &e);
    q = e.mUnk_05 + e.mUnk_04;
    while (e.mUnk_04 > 1 && *--q == '0') {
        e.mUnk_04--;
        e.mUnk_02++;
    }
    switch (e.mUnk_05[0]) {
        case '0':
            e.mUnk_02 = 0;
            break;
        case 'I':
            if (a < 0.0) {
                p = b - 5;
                if ((f < 0 || f >= 128) ? 0 : data_020e3d38[f] & 0x200) {
                    func_020d59ac(p, data_020f14ac);
                } else {
                    func_020d59ac(p, data_020f14b4);
                }
            } else {
                p = b - 4;
                if ((f < 0 || f >= 128) ? 0 : data_020e3d38[f] & 0x200) {
                    func_020d59ac(p, data_020f14bc);
                } else {
                    func_020d59ac(p, data_020f14c0);
                }
            }
            return p;
        case 'N':
            if (e.mUnk_00 != 0) {
                p = b - 5;
                if ((f < 0 || f >= 128) ? 0 : data_020e3d38[f] & 0x200) {
                    func_020d59ac(p, data_020f14c4);
                } else {
                    func_020d59ac(p, data_020f14cc);
                }
            } else {
                p = b - 4;
                if ((f < 0 || f >= 128) ? 0 : data_020e3d38[f] & 0x200) {
                    func_020d59ac(p, data_020f14d4);
                } else {
                    func_020d59ac(p, data_020f14d8);
                }
            }
            return p;
        default:
            break;
    }
    p = b - 1;
    e.mUnk_02 = e.mUnk_02 + (e.mUnk_04 - 1);
    *p = 0;
    switch (f) {
        case 'g':
        case 'G':
            if (e.mUnk_04 > g) {
                func_020d4618(&e, g);
            }
            u = e.mUnk_02;
            if (u >= -4 && u < g) {
                if (h != 0) {
                    g = g - (u + 1);
                    goto L_fixed;
                }
                g = e.mUnk_04 - (u + 1);
                if (g < 0) {
                    g = 0;
                }
                goto L_fixed;
            }
            if (h != 0) {
                g = g - 1;
            } else {
                g = e.mUnk_04 - 1;
            }
            f = f == 'g' ? 'e' : 'E';
        case 'e':
        case 'E':
            if (e.mUnk_04 > g + 1) {
                func_020d4618(&e, g + 1);
            }
            i = e.mUnk_02;
            l = '+';
            j = 0;
            if (i < 0) {
                i = -i;
                l = '-';
            }
            while (i != 0 || j < 2) {
                *--p = i % 10 + '0';
                i = i / 10;
                j++;
            }
            *--p = l;
            *--p = f;
            if (g + (b - p) > 509) {
                return 0;
            }
            if (e.mUnk_04 < g + 1) {
                s = g + 1 - e.mUnk_04;
                if (s != 0) {
                    do {
                        *--p = '0';
                    } while (--s != 0);
                }
            }
            q = e.mUnk_05 + e.mUnk_04;
            s = e.mUnk_04 - 1;
            if (s != 0) {
                do {
                    *--p = *--q;
                } while (--s != 0);
            }
            if (g != 0 || h != 0) {
                *--p = '.';
            }
            *--p = e.mUnk_05[0];
            if (e.mUnk_00 != 0) {
                *--p = '-';
            } else if (t == 1) {
                *--p = '+';
            } else if (t == 2) {
                *--p = ' ';
            }
            break;
        case 'f':
        case 'F':
        L_fixed:
            k = e.mUnk_02;
            m = e.mUnk_04 - k - 1;
            if (m < 0) {
                m = 0;
            }
            if (m > g) {
                m = m - g;
                func_020d4618(&e, e.mUnk_04 - m);
                k = e.mUnk_02;
                m = e.mUnk_04 - k - 1;
                if (m < 0) {
                    m = 0;
                }
            }
            k = k + 1;
            if (k < 0) {
                k = 0;
            }
            if (k + m > 509) {
                return 0;
            }
            q = e.mUnk_05 + e.mUnk_04;
            n = g - m;
            o = 0;
            if (n > 0) {
                do {
                    *--p = '0';
                    o++;
                } while (o < n);
            }
            o = 0;
            while (o < m && o < e.mUnk_04) {
                *--p = *--q;
                o++;
            }
            if (o < m) {
                do {
                    *--p = '0';
                    o++;
                } while (o < m);
            }
            if (g != 0 || h != 0) {
                *--p = '.';
            }
            if (k != 0) {
                r = 0;
                if (k - e.mUnk_04 > 0) {
                    do {
                        *--p = '0';
                        r++;
                    } while (r < k - e.mUnk_04);
                }
                while (r < k) {
                    *--p = *--q;
                    r++;
                }
            } else {
                *--p = '0';
            }
            if (e.mUnk_00 != 0) {
                *--p = '-';
            } else if (t == 1) {
                *--p = '+';
            } else if (t == 2) {
                *--p = ' ';
            }
            break;
    }
    return p;
}
