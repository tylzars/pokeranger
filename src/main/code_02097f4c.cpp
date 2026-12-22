#include "main/code_02097f4c.h"
#include "main/code_020878ac.h"
#include "main/code_020d59ac.h"
#include "main/code_0201c21c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b447c.h"
#include "main/code_020b45b8.h"
#include "code_020cbe2c.h"
#include "code_020c833c.h"
#include "code_020d3510.h"
#include "main/code_02003260.h"
#include "main/code_020194b0.h"
#include "main/code_020147d4.h"
#include "main/code_0201a654.h"
#include "main/code_02001afc.h"
#include "main/code_02003e88.h"
#include "main/code_020b44a0.h"

#pragma thumb on

void func_020989b8(u16 *a) {
    s32 i;
    s32 j;
    for (i = 1; a[i] != 0; i++) {
        for (j = 0; data_020ed594[j * 2] != 0; j++) {
            if (a[i] == data_020ed594[j * 2]) {
                a[i] = data_020ed594[j * 2 + 1];
                break;
            }
        }
    }
    if (a[0] == 0x4d && a[1] == 0x72 && a[2] == 0x2d) {
        s32 k;
        s32 l;
        for (k = 3; a[k] != 0; k++) {
            for (l = 0; data_020ed594[l * 2] != 0; l++) {
                if (a[k] == data_020ed594[l * 2 + 1]) {
                    a[k] = data_020ed594[l * 2];
                    return;
                }
            }
        }
    }
}

u32 func_0209898c(u32 a) {
    u32 k = a >> 16;
    s32 i;
    for (i = 0; data_020debe8[i * 2] != 0; i++) {
        if (k == data_020debe8[i * 2]) {
            return data_020debec[i * 2];
        }
    }
    return data_020debe8[1];
}

void func_02098974(u16 *a, char *b) {
    while (*b != 0) {
        *a++ = *b++;
    }
    *a = 0;
}

void func_02098950(Unk02097f4c *a) {
    a->mUnk_0a = 0;
    a->mUnk_08 = a->mUnk_0a;
    a->mUnk_0c = 0;
    a->mUnk_14 = 0;
    a->mUnk_10 = a->mUnk_14;
    a->mUnk_1c = 0;
    a->mUnk_18 = a->mUnk_1c;
    a->mUnk_24 = 0;
    a->mUnk_20 = a->mUnk_24;
    a->mUnk_00 = 1;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

void func_0209892c(Unk02097f4c *a) {
    a->mUnk_0a = 0;
    a->mUnk_08 = a->mUnk_0a;
    a->mUnk_0c = 0;
    a->mUnk_14 = 0;
    a->mUnk_10 = a->mUnk_14;
    a->mUnk_1c = 0;
    a->mUnk_18 = a->mUnk_1c;
    a->mUnk_24 = 0;
    a->mUnk_20 = a->mUnk_24;
    a->mUnk_00 = 1;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

u16 *func_02098914(void *a, u16 *b, u16 *c) {
    while (*c != 0) {
        *b++ = *c++;
    }
    *b = 0;
    return b;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

u16 *func_02098900(void *a, u16 *b, u16 *c) {
    while (*b != 0) {
        b++;
    }
    return func_02098914(a, b, c);
}

#pragma thumb on

s32 func_02098814(void *a, s32 b) {
    switch (b) {
        case 0xfff0:
            return 4;
        case 0xfff5:
            return 3;
        case 6:
        case 7:
        case 8:
        case 9:
        case 11:
        case 0x702:
        case 0xff08:
        case 0xff09:
        case 0xff0a:
        case 0xff0c:
        case 0xff0d:
        case 0xff10:
        case 0xff28:
        case 0xff29:
        case 0xfff1:
        case 0xfff2:
        case 0xfff4:
            return 2;
        default:
            return 1;
    }
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

u16 *func_02098448(Unk02097f4c *a, u16 *b, u16 *c) {
    s32 g;
    u16 *f;
    char *e;
    u16 *d = (u16 *) func_020b20e8(0x80);
    e = (char *) func_020b20e8(12);
    f = c;
    g = 0;
    char k[12];
    u16 l;
    Unk020194b0 *q;
    s32 m;
    for (; (l = *b) != 0; b++) {
        if (g == 0) {
            if (l == 2) {
                g = 1;
            } else {
                s32 n = func_02098814(a, l);
                for (m = 0; m < n; m++) {
                    *c++ = *b++;
                }
                b--;
            }
        } else {
            *c = 0;
            switch (*b) {
                case 3:
                    g = 0;
                    break;
                case 0x101:
                    q = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0];
                    c = func_02098448(a, &q->mUnk_002, c);
                    break;
                case 0x201:
                    func_0209836c(a, a->mUnk_08 | 0x01f70000, d);
                    func_020989b8(d);
                    c = func_02098900(a, c, d);
                    break;
                case 0x301:
                    func_0209836c(a, a->mUnk_0a | 0x01f70000, d);
                    func_020989b8(d);
                    c = func_02098900(a, c, d);
                    break;
                case 0x702:
                    b++;
                    func_0209836c(a, *b | 0x01f70000, d);
                    func_020989b8(d);
                    c = func_02098900(a, c, d);
                    break;
                case 0x401:
                    func_0209836c(a, a->mUnk_0c | 0x01f70000, d);
                    func_020989b8(d);
                    c = func_02098900(a, c, d);
                    break;
                case 0x501:
                    func_0209836c(a, a->mUnk_10 | 0x01f50000, d);
                    c = func_02098900(a, c, d);
                    break;
                case 0x601:
                    func_0209836c(a, a->mUnk_14 | 0x01f50000, d);
                    c = func_02098900(a, c, d);
                    break;
                case 0x801:
                    if (a->mUnk_00 == 1) {
                        sprintf(e, (const char *) data_020ed600, a->mUnk_18);
                    } else {
                        func_020d59ac((char *) k, data_020ed604);
                        k[2] = a->mUnk_04 + 48;
                        sprintf(e, k, a->mUnk_18);
                    }
                    func_02098974(d, e);
                    c = func_02098900(a, c, d);
                    break;
                case 0x901:
                    if (a->mUnk_00 == 1) {
                        sprintf(e, (const char *) data_020ed600, a->mUnk_1c);
                    } else {
                        func_020d59ac((char *) k, data_020ed604);
                        k[2] = a->mUnk_04 + 48;
                        sprintf(e, k, a->mUnk_1c);
                    }
                    func_02098974(d, e);
                    c = func_02098900(a, c, d);
                    break;
                case 0xff28:
                    b++;
                    func_0209836c(a, *b | 0x01f90000, d);
                    c = func_02098900(a, c, d);
                    break;
                case 0xff29:
                    b++;
                    func_0209836c(a, *b | 0x01f60000, d);
                    c = func_02098900(a, c, d);
                    break;
                case 0xff2a:
                    if (a->mUnk_20 != 0) {
                        c = func_02098900(a, c, (u16 *) a->mUnk_20);
                    }
                    break;
                case 0xff2b:
                    if (a->mUnk_24 != 0) {
                        c = func_02098900(a, c, (u16 *) a->mUnk_24);
                    }
                    break;
                case 0xff2c:
                    sprintf(e, (const char *) data_020ed600, func_0201c21c(data_020f18b8, 0x10007e));
                    func_02098974(d, e);
                    c = func_02098900(a, c, d);
                    break;
                case 0xff2d:
                    sprintf(e, (const char *) data_020ed600, func_0201c21c(data_020f18b8, 0x1000cf));
                    func_02098974(d, e);
                    c = func_02098900(a, c, d);
                    break;
                case 0xff2e:
                    sprintf(e, (const char *) data_020ed600, func_0201c21c(data_020f18b8, 0x1000cd));
                    func_02098974(d, e);
                    c = func_02098900(a, c, d);
                    break;
            }
        }
    }
    *c = 0;
    a->mUnk_28 = (u32) ((u8 *) c - (u8 *) f) >> 1;
    func_020b20b0(e);
    func_020b20b0(d);
    return c;
}

static inline s32 func_020982c0_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

u32 func_0209836c(Unk02097f4c *a, u32 b, u16 *c) {
    FSFile f;
    Unk020982c0C d;
    u32 g = 0;
    s32 h;
    Unk020982c0B *p;
    if ((b >> 16) != 1000) {
        func_020cbe2c(&f);
        u32 q = func_0209898c(b);
        d.mUnk_00 = 0;
        if (func_020b45b8(&f, (const char *) q) != 0) {
            func_020b44a0(&f, &d.mUnk_00, 4);
            func_020b44a0(&f, d.mUnk_04, d.mUnk_00);
            h = 1;
        } else {
            h = 0;
        }
        if (h != 0) {
            u32 i = b & 0xffff;
            u32 j = d.mUnk_04[i];
            g = (d.mUnk_04[i + 1] - j) << 2;
            func_020b447c(&f, d.mUnk_00 + (j << 2) + 4);
            func_020b44a0(&f, c, g);
        }
        d.mUnk_00 = 0;
        if (func_020982c0_inline(&f) != 0) {
            FS_CloseFile(&f);
        }
    } else {
        u32 i = b & 0xffff;
        u16 j;
        u16 *t;
        p = (Unk020982c0B *) data_020f18b4->mUnk_154;
        t = p->mUnk_04;
        j = t[i];
        g = (t[i + 1] - j) << 2;
        MIi_CpuCopy16((u8 *) p + (p->mUnk_00 + (j << 2) + 4), c, g + 2);
    }
    return g;
}

u16 *func_02098350(UnkStruct_02097f74 *a, Unk020982c0B *b, s32 c) {
    s32 d = b->mUnk_00;
    return (u16 *) ((u8 *) b + (d + (b->mUnk_04[c & 0xffff] << 2) + 4));
}

u32 func_020982c0(Unk02097f4c *a, u32 b, u16 *c) {
    u16 d[4098];
    u32 e;
    u16 *f;
    d[0] = 0;
    e = func_0209836c(a, b, d);
    f = (u16 *) func_020b20e8((e + 16) * 2);
    func_02098448(a, func_020981dc(a, f, d), d);
    MIi_CpuCopy16(d, c, a->mUnk_28 * 2 + 2);
    func_020b20b0(f);
    return e;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

u16 *func_020981dc(void *a, u16 *b, u16 *c, ...) {
    u16 *d = b;
    s32 e = 1;
    s32 f;
    s32 g;
    u16 *h;
    while (*c != 0) {
        switch (*c) {
            case 0xff27:
                h = c;
                c += 2;
                f = func_0201c21c(data_020f18b8, h[1] | 0x100000);
                break;
            case 0xff20:
                c++;
                break;
            default:
                if (func_0209814c(a, *c, 0, 0, 0) != 0) {
                    h = c;
                    c++;
                    g = *h;
                    c++;
                    if (func_0209814c(a, g, f, h[1], e) != 0) {
                        if (func_0209814c(a, *c, 0, 0, 0) == 0) {
                            func_020980fc(a, &b, &c);
                        }
                    } else {
                        func_02098084(a, &c);
                    }
                } else {
                    g = func_02098814(a, *c);
                    while (g-- != 0) {
                        *b++ = *c++;
                    }
                }
                break;
        }
    }
    *b = *c;
    return d;
}

#pragma thumb on

s32 func_0209814c(void *a, s32 b, s32 c, s32 d, s32 e) {
    s32 r = 1;
    switch (b) {
        case 0:
        case 0xff20:
        case 0xff27:
            if (e != 0) {
                r = 0;
            }
            break;
        case 0xff21:
            if (e != 0 && c != d) {
                r = 0;
            }
            break;
        case 0xff22:
            if (e != 0 && c >= d) {
                r = 0;
            }
            break;
        case 0xff23:
            if (e != 0 && c > d) {
                r = 0;
            }
            break;
        case 0xff24:
            if (e != 0 && c <= d) {
                r = 0;
            }
            break;
        case 0xff25:
            if (e != 0 && c < d) {
                r = 0;
            }
            break;
        case 0xff26:
            if (e != 0 && c == d) {
                r = 0;
            }
            break;
        default:
            r = 0;
            break;
    }
    return r;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

void func_02098084(void *a, u16 **b) {
    s32 d = 0;
    s32 z = d;
    while (d == 0) {
        if (func_0209814c(a, **b, z, z, z)) {
            u16 v = **b;
            switch (v) {
                case 0xff27:
                    *b += 4;
                    break;
                case 0:
                case 0xff20:
                    d = 1;
                    break;
                default:
                    *b += 2;
                    break;
            }
        } else {
            d = 1;
        }
    }
    d = 0;
    while (!func_0209814c(a, **b, d, d, d)) {
        *b += 1;
    }
}

void func_020980fc(void *a, u16 **b, u16 **c) {
    s32 z = 0;
    while (!func_0209814c(a, **c, z, z, z)) {
        s32 i;
        s32 n;
        n = func_02098814(a, **c);
        for (i = z; i < n; i++) {
            **b = **c;
            *b += 1;
            *c += 1;
        }
    }
}

#pragma thumb on

UnkStruct_02097f74::UnkStruct_02097f74() {
    func_02098950(this);
    if (data_020f474c == 0) {
        data_020f474c = this;
    }
    mUnk_2c = (u16 *) func_020b20e8(0x800);
}

UnkStruct_02097f74::~UnkStruct_02097f74() {
    if (data_020f474c == this) {
        data_020f474c = 0;
    }
    func_020b20b0(mUnk_2c);
}

u16 *func_02098000(UnkStruct_02097f74 *a, u32 b, u8 c) {
    u32 t[4] = {
        0x01f700d5,
        0x01f700d6,
        0x01f700d7,
        0x01f700d8,
    };
    if (b == 0xd5) {
        b = t[c];
    }
    func_0209836c(a, b | 0x01f70000, a->mUnk_2c);
    return a->mUnk_2c;
}

u16 *func_02097fc4(UnkStruct_02097f74 *a, u32 b, u8 c) {
    u32 t[4] = {
        0x01f800d5,
        0x01f800d6,
        0x01f800d7,
        0x01f800d8,
    };
    if (b == 0xd5) {
        b = t[c];
    }
    func_0209836c(a, b | 0x01f80000, a->mUnk_2c);
    return a->mUnk_2c;
}

u16 *func_02097f74(UnkStruct_02097f74 *a, s32 b, u32 c) {
    if (data_020deac8[b].mUnk_00 == 0) {
        func_0209836c(a, c | (data_020deacc[b].mUnk_00 << data_020dead0[b].mUnk_00), a->mUnk_2c);
    } else {
        func_020982c0(a, c | (data_020deacc[b].mUnk_00 << data_020dead0[b].mUnk_00), a->mUnk_2c);
    }
    return a->mUnk_2c;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

void func_02097f4c(Unk02097f4c *a, Unk02097f4c *b) {
    b->mUnk_08 = a->mUnk_08;
    b->mUnk_0a = a->mUnk_0a;
    b->mUnk_0c = a->mUnk_0c;
    b->mUnk_10 = a->mUnk_10;
    b->mUnk_14 = a->mUnk_14;
    b->mUnk_18 = a->mUnk_18;
    b->mUnk_1c = a->mUnk_1c;
    b->mUnk_20 = a->mUnk_20;
    b->mUnk_24 = a->mUnk_24;
}

#pragma thumb off
#pragma thumb on
