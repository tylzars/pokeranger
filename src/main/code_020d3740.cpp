#include "main/code_020d3740.h"
#include "main/code_020d3fc0.h"
#include "main/code_020d4618.h"
#include "main/code_020d579c.h"
#include "code_020d2df0.h"
#include "code_020d339c.h"
#include "flush_memcmp_raise_and_string_copy.h"

#pragma thumb off

// non-matching: size: 0x7b4 vs 0x880; 306 words differ (first +0x14)
s32 func_020d3740(s32 (*a)(void *, u8 *, s32), void *b, u8 *c, u8 *d) {
    Unk020d4de0 e;
    u8 f[513];
    u8 g[2];
    u8 *h;
    u8 *p;
    u8 *q;
    u16 *r;
    s32 i;
    s32 j;
    s32 k;
    s64 o;
    u32 m;
    double t;

    g[0] = 32;
    k = 0;
    if (*c != 0) {
        do {
            h = func_020d579c(c, 37);
            if (h == 0) {
                i = strlen(c);
                k += i;
                if (i != 0) {
                    if (a(b, c, i) == 0) {
                        return -1;
                    }
                }
                break;
            }
            i = h - c;
            k += i;
            if (i != 0) {
                if (a(b, c, i) == 0) {
                    return -1;
                }
            }
            c = func_020d5044(h, &d, &e);
            switch (e.mUnk_05) {
                case 'd':
                case 'i':
                    if (e.mUnk_04 == 3) {
                        m = *(u32 *) (d += 4, d - 4);
                    } else if (e.mUnk_04 == 7) {
                        d += 8;
                        o = *(s64 *) (d - 8);
                    } else if (e.mUnk_04 == 4) {
                        d += 8;
                        m = *(u32 *) (d - 8);
                    } else if (e.mUnk_04 == 5) {
                        d += 4;
                        m = *(u32 *) (d - 4);
                    } else if (e.mUnk_04 == 6) {
                        d += 4;
                        m = *(s32 *) (d - 4);
                    } else {
                        d += 4;
                        m = *(u32 *) (d - 4);
                    }
                    if (e.mUnk_04 == 2) {
                        m = (s16) m;
                    }
                    if (e.mUnk_04 == 1) {
                        m = (s8) m;
                    }
                    if (e.mUnk_04 == 7) {
                        p = func_020d4af8(o, f + 512, e);
                        if (p == 0) {
                            goto L_default;
                        }
                    } else {
                        p = func_020d4de0(m, f + 512, e);
                        if (p == 0) {
                            goto L_default;
                        }
                    }
                    j = f + 511 - p;
                    break;
                case 'X':
                case 'o':
                case 'u':
                case 'x':
                    if (e.mUnk_04 == 3) {
                        m = *(u32 *) (d += 4, d - 4);
                    } else if (e.mUnk_04 == 7) {
                        d += 8;
                        o = *(s64 *) (d - 8);
                    } else if (e.mUnk_04 == 4) {
                        d += 8;
                        m = *(u32 *) (d - 8);
                    } else if (e.mUnk_04 == 5) {
                        d += 4;
                        m = *(u32 *) (d - 4);
                    } else if (e.mUnk_04 == 6) {
                        d += 4;
                        m = *(s32 *) (d - 4);
                    } else {
                        d += 4;
                        m = *(u32 *) (d - 4);
                    }
                    if (e.mUnk_04 == 2) {
                        m = (u16) m;
                    }
                    if (e.mUnk_04 == 1) {
                        m = (u8) m;
                    }
                    if (e.mUnk_04 == 7) {
                        p = func_020d4af8(o, f + 512, e);
                        if (p == 0) {
                            goto L_default;
                        }
                    } else {
                        p = func_020d4de0(m, f + 512, e);
                        if (p == 0) {
                            goto L_default;
                        }
                    }
                    j = f + 511 - p;
                    break;
                case 'E':
                case 'F':
                case 'G':
                case 'e':
                case 'f':
                case 'g':
                    if (e.mUnk_04 != 8) {
                        d += 8;
                        t = *(double *) (d - 8);
                    } else {
                        d += 8;
                        t = *(long double *) (d - 8);
                    }
                    p = func_020d3fc0(t, f + 512, e);
                    if (p == 0) {
                        goto L_default;
                    }
                    j = f + 511 - p;
                    break;
                case 'A':
                case 'a':
                    if (e.mUnk_04 != 8) {
                        d += 8;
                        t = *(double *) (d - 8);
                    } else {
                        d += 8;
                        t = *(long double *) (d - 8);
                    }
                    p = func_020d4738(t, f + 512, e);
                    if (p == 0) {
                        goto L_default;
                    }
                    j = f + 511 - p;
                    break;
                case 's':
                    if (e.mUnk_04 == 9) {
                        d += 4;
                        r = *(u16 **) (d - 4);
                        if (r == 0) {
                            r = data_020f14a4;
                        }
                        if (func_020d32d8(f, r, 512) < 0) {
                            goto L_default;
                        }
                        p = f;
                    } else {
                        d += 4;
                        p = *(u8 **) (d - 4);
                    }
                    if (p == 0) {
                        p = data_020f14a8;
                    }
                    if (e.mUnk_03 != 0) {
                        j = *p++;
                        if (e.mUnk_02 != 0) {
                            if (j > e.mUnk_12) {
                                j = e.mUnk_12;
                            }
                        }
                    } else if (e.mUnk_02 != 0) {
                        j = e.mUnk_12;
                        q = func_020d3400(p, 0, j);
                        if (q != 0) {
                            j = q - p;
                        }
                    } else {
                        j = strlen(p);
                    }
                    break;
                case 'n':
                    d += 4;
                    q = *(u8 **) (d - 4);
                    switch (e.mUnk_04) {
                        case 0:
                            *(s32 *) q = k;
                            break;
                        case 2:
                            *(s16 *) q = k;
                            break;
                        case 3:
                            *(s32 *) q = k;
                            break;
                        case 7:
                            *(s32 *) q = k;
                            *(s32 *) (q + 4) = k >> 31;
                            break;
                    }
                    continue;
                case 'c':
                    d += 4;
                    p = f;
                    j = 1;
                    f[0] = *(u32 *) (d - 4);
                    break;
                case '%':
                    p = f;
                    f[0] = 37;
                    j = 1;
                    break;
                default:
                L_default:
                    i = strlen(h);
                    k += i;
                    if (i != 0) {
                        if (a(b, h, i) == 0) {
                            return -1;
                        }
                    }
                    return k;
            }
            i = j;
            if (e.mUnk_00 != 0) {
                if (e.mUnk_00 == 2) {
                    g[0] = 48;
                } else {
                    g[0] = 32;
                }
                if (*p == 43 || *p == 45 || *p == 32) {
                    if (g[0] == 48) {
                        if (a(b, p, 1) == 0) {
                            return -1;
                        }
                        p++;
                        j--;
                    }
                }
                while (i < e.mUnk_08) {
                    if (a(b, g, 1) == 0) {
                        return -1;
                    }
                    i++;
                }
            }
            if (j != 0) {
                if (a(b, p, j) == 0) {
                    return -1;
                }
            }
            if (e.mUnk_00 == 0) {
                while (i < e.mUnk_08) {
                    g[1] = 32;
                    if (a(b, g + 1, 1) == 0) {
                        return -1;
                    }
                    i++;
                }
            }
            k += i;
        } while (*c != 0);
    }
    return k;
}
