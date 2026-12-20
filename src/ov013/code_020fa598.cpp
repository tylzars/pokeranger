#include "ov013/code_020fa598.h"
#include "ov013/code_020fa440.h"
#include "main/code_020147d4.h"
#include "main/code_020cf000.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_0208ddd4.h"
#include "main/code_0208de18.h"
#include "main/code_020b20e8.h"
#include "main/code_0208d6bc.h"
#include "main/code_0208de18.h"
#include "main/code_0208e160.h"
#include "main/code_0208e140.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_02105420.h"
#include "ov013/code_020ffa38.h"
#include "ov013/code_0210153c.h"
#include "ov013/code_02101b54.h"
#include "main/code_0208cca4.h"
#include "main/code_02012ef4.h"
#include "main/code_02001afc.h"
#include "main/code_02006e80.h"
#include "ov013/code_020fa3a0_ov013.h"

#pragma thumb on
s32 UnkStruct_021033d4::func_ov013_020fa598(s32 a) {
    if ((a & 3) == 0) {
        if (a % 100 == 0) {
            if (a % 400 == 0) {
                return 1;
            }
            return 0;
        }
        return 1;
    }
    return 0;
}

s32 UnkStruct_021033d4::func_ov013_020fa5d0(s32 a, s32 b, s32 c) {
    s32 r = 0;
    for (; b < c; b++) {
        if (b == 2) {
            if (func_ov013_020fa598(a)) {
                r += 29;
            } else {
                r += 28;
            }
        } else if (b == 4 || b == 6 || b == 9 || b == 11) {
            r += 30;
        } else {
            r += 31;
        }
    }
    return r;
}

s32 func_ov013_020fa61c(UnkStruct_021033d4 *a) {
    s32 r = 1;
    u32 b;
    s32 c;
    u32 d;
    s32 e;
    u32 t[4];
    s64 f;
    s64 g;
    func_020152dc(data_020f18ac, (s32 *) &b, &c, (s32 *) &d, &e);
    if (func_020cf3b4(t) == 0) {
        f = d;
        g = t[2];
        if (b > t[0]) {
            return 1;
        }
        if (b != t[0]) {
            u32 h = b + 3 >> 2;
            u32 k = t[0] + 3 >> 2;
            f += h * 366 + (b - h) * 365;
            g += k * 366 + (t[0] - k) * 365;
        }
        f += a->func_ov013_020fa5d0(b, 1, c);
        g += a->func_ov013_020fa5d0(t[0], 1, t[1]);
        g -= f;
        if (g > 998) {
            r = 999;
        } else if (g > 0) {
            r += g;
        }
    }
    return r;
}

void UnkStruct_021033d4::func_ov013_020fa704(s32 a) {
    switch (a) {
        case 0:
            mUnk_bc3c = 1;
            break;
        case 1:
            mUnk_bc3c = 2;
            break;
        case 2:
            mUnk_bc3c = 3;
            break;
        case 3:
            if (mUnk_bc3c == 3) {
                mUnk_bc3c = 4;
            } else {
                mUnk_bc3c = 6;
            }
            break;
        case 4:
            mUnk_bc3c = 5;
            break;
    }
}

void UnkStruct_021033d4::func_ov013_020fa758() {
    if (mUnk_b62c != 0) {
        func_02029f10(mUnk_b62c, (0xcb - mUnk_bd66) & 0x1ff, 0x4f);
    }
}

inline UnkStruct_0208ddd4::UnkStruct_0208ddd4() : Unk020295fc(0x60) {
    mUnk_54 = 0;
    mUnk_58 = 0x6400;
    mUnk_4c = func_020b20e8(0x6400);
}

void func_ov013_020fa788(UnkStruct_021033d4 *a, s32 b) {
    if (a->mUnk_b62c == 0) {
        a->mUnk_b62c = new UnkStruct_0208ddd4();
    }
    if (a->mUnk_b62c->mUnk_54 != 0) {
        func_0208ddd4(a->mUnk_b62c);
    }
    if (b < 0 || b >= 7) {
        func_02029f5c(a->mUnk_b62c, 1);
        return;
    }
    func_0208dea0(a->mUnk_b62c,
                  (u8 *) *OFFSET_PTR(u32, data_020f1898->mUnk_08,
                                     *OFFSET_PTR(u16, OFFSET_PTR(u8, data_020f18ac, b * 0x56c), 0x74) * 20),
                  data_ov013_0210711c, 1);
    func_02029eb4(a->mUnk_b62c);
    func_02029f5c(a->mUnk_b62c, 0);
    func_02029ee4(a->mUnk_b62c, 1);
}

void func_ov013_020fa848(UnkStruct_021033d4 *a, s32 b, s32 c, u16 **d) {
    s32 e = 1;
    s32 i;
    s32 f;
    s32 g;
    s32 h;
    s32 z;
    s32 y;
    func_0208dc20(OFFSET_PTR(UnkStruct_0208d59c, a, 0xb648), b, c);
    if (a->mUnk_bd7d == 1) {
        for (i = 0; i < 5; i++) {
            if (a->mUnk_b5e4[i]->mUnk_7c != 0 || a->mUnk_b5e4[i]->mUnk_7b != 0) {
                e = 0;
            }
        }
        if (e == 1) {
            a->mUnk_bd7d = 0;
        }
    }
    if (a->mUnk_bd7d != 0) {
        return;
    }
    e = (u8) a->mUnk_b648.mUnk_15;
    f = a->mUnk_bd7c;
    if (e != f) {
        h = (f + 4) % 5;
        if ((u32) f < (u32) e) {
            if (e - f > 1) {
                a->mUnk_bd7c = e - 1;
                z = 0;
                y = 0;
                for (i = 0; i < 5; i++) {
                    func_ov013_0210153c(a, (a->mUnk_bd7c + i) % 5, d[a->mUnk_bd7c + i]);
                    func_0208e020(a->mUnk_b5e4[(a->mUnk_bd7c + i) % 5], z);
                    g = func_02029ef4(a->mUnk_b5e4[0]);
                    func_0208e140(a->mUnk_b5e4[(a->mUnk_bd7c + i) % 5], g, i * 28 + 44);
                    g = func_02029ef4(a->mUnk_b5e4[i]);
                    func_0208e468(a->mUnk_b5e4[(a->mUnk_bd7c + i) % 5], g, (i - 1) * 28 + 44, y, 8);
                }
            } else {
                g = func_02029ef4(a->mUnk_b5e4[0]);
                func_0208e140(a->mUnk_b5e4[h], (s16) g, 156);
                func_ov013_0210153c(a, h, d[a->mUnk_bd7c + 4]);
                z = 0;
                y = 0;
                for (i = 0; i < 5; i++) {
                    g = func_02029ef4(a->mUnk_b5e4[i]);
                    func_0208e468(a->mUnk_b5e4[(a->mUnk_bd7c + i) % 5], g, (i - 1) * 28 + 44, z, 8);
                    func_0208e020(a->mUnk_b5e4[(a->mUnk_bd7c + i) % 5], y);
                }
            }
            a->mUnk_bd7c++;
        } else {
            if (f - e > 1) {
                a->mUnk_bd7c = e;
                z = 0;
                y = 0;
                for (i = 0; i < 5; i++) {
                    func_ov013_0210153c(a, (a->mUnk_bd7c + i) % 5, d[a->mUnk_bd7c + i]);
                    func_0208e020(a->mUnk_b5e4[(a->mUnk_bd7c + i) % 5], z);
                    g = func_02029ef4(a->mUnk_b5e4[0]);
                    func_0208e140(a->mUnk_b5e4[(a->mUnk_bd7c + i) % 5], g, (i - 1) * 28 + 44);
                    g = func_02029ef4(a->mUnk_b5e4[i]);
                    func_0208e468(a->mUnk_b5e4[(a->mUnk_bd7c + i) % 5], g, i * 28 + 44, y, 8);
                }
            } else {
                g = func_02029ef4(a->mUnk_b5e4[0]);
                func_0208e140(a->mUnk_b5e4[h], (s16) g, 16);
                func_ov013_0210153c(a, h, d[a->mUnk_bd7c - 1]);
                z = 0;
                y = 0;
                for (i = 0; i < 5; i++) {
                    g = func_02029ef4(a->mUnk_b5e4[i]);
                    func_0208e468(a->mUnk_b5e4[(a->mUnk_bd7c + i) % 5], g, ((i + 1) % 5) * 28 + 44, z, 8);
                    func_0208e020(a->mUnk_b5e4[(a->mUnk_bd7c + i) % 5], y);
                }
                a->mUnk_bd7c--;
            }
        }
        a->mUnk_bd7d = 1;
        if (a->mUnk_b648.mUnk_18 != 0) {
            OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x25);
        }
    } else {
        a->mUnk_bd5c = func_ov013_020ffa38(a, b, c);
    }
}

void func_ov013_020fabac(UnkStruct_021033d4 *a, s32 b, u16 **c) {
    s32 i;
    s32 n = 4;
    s32 z;
    s32 y;
    func_ov013_0210214c(a);
    if ((u32) b < 5) {
        n = b;
        func_0208dc04(OFFSET_PTR(UnkStruct_0208d59c, a, 0xb648), 0, 0);
        ((UnkStruct_02105420 *) &a->mUnk_b648)->func_v1(1);
    } else {
        func_0208dc04(OFFSET_PTR(UnkStruct_0208d59c, a, 0xb648), b - 4, 0);
    }
    z = 0;
    y = 0;
    for (i = 0; i < n; i++) {
        func_ov013_0210153c(a, i, c[i]);
        func_0208e140(a->mUnk_b5e4[i], 116, (s16) (i * 28 - 68));
        func_0208e468(a->mUnk_b5e4[i], 116, (s16) (i * 28 + 44), z, 8);
        func_0208e020(a->mUnk_b5e4[i], y);
    }
    for (; i < 5; i++) {
        func_0208e140(a->mUnk_b5e4[i], 116, -68);
        func_0208e020(a->mUnk_b5e4[i], 0);
    }
    a->mUnk_bd7c = 0;
    a->mUnk_bd7d = 0;
}
