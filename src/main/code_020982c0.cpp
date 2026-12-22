#include "main/code_020982c0.h"
#include "main/code_020878ac.h"
#include "main/code_020981dc.h"
#include "main/code_02098814.h"
#include "main/code_02098900.h"
#include "main/code_02098950.h"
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
#include "main/code_02097f74.h"
#include "main/code_02001afc.h"
#include "main/code_02003e88.h"
#include "main/code_020b44a0.h"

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
