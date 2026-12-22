#include "main/code_02096248.h"
#include "main/code_020b20e8.h"
#include "cpu_copy_fill.h"

#pragma thumb on

void func_02096610(Unk02096248 *a, u8 b, u8 c, u32 *d) {
    a->mUnk_14 = b;
    a->mUnk_15 = c;
    a->mUnk_16 = b << 3;
    a->mUnk_18 = c << 3;
    a->mUnk_08 = (b * c) << 5;
    if (d != 0) {
        a->mUnk_04 = d;
        a->mUnk_0a = 0;
    } else {
        a->mUnk_04 = (u32 *) func_020b20e8(a->mUnk_08);
        a->mUnk_0a = 1;
    }
}

#pragma thumb on

void func_02096608(Unk02096248 *a, u8 b, u8 c, u8 d) {
    a->mUnk_11 = b;
    a->mUnk_12 = c;
    a->mUnk_13 = d;
}

void func_020965f8(Unk02096248 *a, u8 b, u8 c) {
    a->mUnk_0b = b;
    a->mUnk_0d = a->mUnk_0b;
    a->mUnk_0c = c;
    a->mUnk_0e = a->mUnk_0c;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

void func_020965f0(Unk02096248 *a, u8 b, u8 c) {
    a->mUnk_0b = b;
    a->mUnk_0c = c;
}

#pragma thumb on

void func_020965e8(Unk02096248 *a, u8 b, u8 c) {
    a->mUnk_0f = b;
    a->mUnk_10 = c;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

void func_020965c8(Unk02096248 *a, u16 *b) {
    if (b != 0) {
        while (*b != 0) {
            func_0209654c(a, *b);
            b++;
        }
    }
}

#pragma thumb on

void func_02096594(Unk02096248 *a, u16 *b) {
    u16 c;

    if (b != 0) {
        c = func_02096478(a, b);
        if (c >= a->mUnk_16) {
            a->mUnk_0b = 0;
        } else {
            a->mUnk_0b = (a->mUnk_16 - c) / 2;
        }
        func_020965c8(a, b);
    }
}

#pragma thumb on

void func_02096568(Unk02096248 *a, u16 *b) {
    u16 c;

    if (b != 0) {
        c = func_02096478(a, b);
        if (c >= a->mUnk_16) {
            a->mUnk_0b = 0;
        } else {
            a->mUnk_0b = a->mUnk_16 - c;
        }
        func_020965c8(a, b);
    }
}

#pragma thumb on

void func_0209654c(Unk02096248 *a, s32 b) {
    if (b != 0) {
        if (b == 10) {
            func_020964f8(a);
        } else {
            func_02096418(a, b);
        }
    }
}

#pragma thumb on

void func_02096524(Unk02096248 *a) {
    vu32 m = a->mUnk_13 * 0x11111111;
    MIi_CpuClearFast(m, a->mUnk_04, a->mUnk_08);
    a->mUnk_0b = a->mUnk_0d;
    a->mUnk_0c = a->mUnk_0e;
}

#pragma thumb on

void func_020964f8(Unk02096248 *a) {
    a->mUnk_0b = a->mUnk_0d;
    if (a->mUnk_0c + a->mUnk_1b < a->mUnk_18 - a->mUnk_1b) {
        a->mUnk_0c += a->mUnk_1b + a->mUnk_10;
    } else {
        a->mUnk_1c = a->mUnk_1b + a->mUnk_10;
        func_020964d4(a);
    }
}

#pragma thumb on

void func_020964d4(Unk02096248 *a) {
    while (a->mUnk_1c != 0) {
        func_02096278(a);
        a->mUnk_1c--;
    }
}

u16 func_02096478(Unk02096248 *a, u16 *b) {
    u16 c;
    if (b == 0) {
        return 0;
    }
    c = 0;
    if (a->mUnk_00 & 2) {
        for (; *b != 0 && *b != 10; b++) {
            c = c + (a->mUnk_1a + a->mUnk_0f);
        }
    } else {
        for (; *b != 0 && *b != 10; b++) {
            c = c + (a->mUnk_0f + func_02096248(a, *b));
        }
    }
    return c - a->mUnk_0f;
}

#pragma thumb on

void func_02096468(Unk02096248 *a, Unk02096248B *b) {
    a->mUnk_20 = b;
    a->mUnk_1a = a->mUnk_20->mUnk_08;
    a->mUnk_1b = a->mUnk_20->mUnk_09;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

void func_02096418(Unk02096248 *a, s32 b) {
    u8 c;

    if ((a->mUnk_00 & 2) != 0) {
        c = a->mUnk_1a;
    } else {
        c = a->mUnk_0f + func_02096248(a, b);
    }
    if (a->mUnk_0b + c > a->mUnk_16) {
        if ((a->mUnk_00 & 1) != 0) {
            return;
        }
        func_020964f8(a);
    }
    func_020962e4(a, b);
    a->mUnk_0b = a->mUnk_0b + (c + a->mUnk_0f);
}

#pragma thumb on

void func_020962e4(Unk02096248 *a, s32 b) {
    u8 *r = func_02096264(a, b);
    s32 n;
    s32 c;
    s32 i;
    s32 f;
    s32 d = (a->mUnk_0b & 7) * 4;
    s32 e = 32 - d;
    c = a->mUnk_0c & 7;
    u32 *q = (u32 *) ((u8 *) a->mUnk_04 + (((a->mUnk_0b >> 3) + (a->mUnk_0c >> 3) * a->mUnk_14) << 5) + c * 4);
    f = (a->mUnk_14 - 1) << 3;
    n = a->mUnk_1b;
    s32 g = a->mUnk_18;
    if (a->mUnk_0c + n >= g) {
        n = g - a->mUnk_0c;
    }
    for (i = 0; i < n; i++) {
        u32 x = data_020de548[r[0]];
        u32 y = data_020de548[r[0x20]];
        u32 s = a->mUnk_12 * y + a->mUnk_11 * x;
        u32 t = (y + x) * 15;
        q[8] = (q[8] & ~(t >> e)) + (s >> e);
        q[0] = (q[0] & ~(t << d)) + (s << d);
        x = data_020de548[r[1]];
        y = data_020de548[r[0x21]];
        s = a->mUnk_12 * y + a->mUnk_11 * x;
        t = (y + x) * 15;
        q[16] = (q[16] & ~(t >> e)) + (s >> e);
        q[8] = (q[8] & ~(t << d)) + (s << d);
        r += 2;
        c++;
        q++;
        if ((c & 7) == 0) {
            q += f;
        }
    }
}

#pragma thumb on

void func_02096278(Unk02096248 *a) {
    u32 *p = a->mUnk_04;
    s32 n = a->mUnk_14 * (a->mUnk_15 - 1);
    s32 i;
    s32 j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 7; j++) {
            p[j] = p[j + 1];
        }
        p[7] = p[a->mUnk_14 << 3];
        p += 8;
    }
    u32 m = a->mUnk_13 * 0x11111111;
    s32 k;
    s32 l;
    for (k = 0; k < a->mUnk_14; k++) {
        for (l = 0; l < 7; l++) {
            p[l] = p[l + 1];
        }
        p[7] = m;
        p += 8;
    }
}

u8 *func_02096264(Unk02096248 *a, s32 b) {
    Unk02096248B *p = a->mUnk_20;
    if (b < 32) {
        return p->mUnk_00;
    }
    return p->mUnk_00 + ((b - 32) << 6);
}

u8 func_02096248(Unk02096248 *a, s32 b) {
    Unk02096248B *p = a->mUnk_20;
    if (b < 32) {
        return 0;
    }
    u8 c = (p->mUnk_04 + b)[-32];
    if (c == 0) {
        c = 3;
    }
    return c;
}

#pragma thumb off
#pragma thumb on
