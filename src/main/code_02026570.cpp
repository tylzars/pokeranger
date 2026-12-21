#include "main/code_02026570.h"
#include "itcm/code_01ff9ddc.h"
#include "main/code_020b2bd4.h"
#include "main/code_02003260.h"
#include "main/code_020c3d6c.h"
#include "registers.h"

#pragma thumb off

// non-matching: size: mov r8, #0 at +0x4 vs mov r5, #0; ldrb r9, [r0, r8, lsl #4] at +0x28 vs ldrb r7, [r0, r5, lsl
// #4]; add r7, r0, r8, lsl #4 at +0x2c vs lsl r4, r5, #4 and add r7, r0, r4 in each case; strb r6, [r7] vs strb lr,
// [r0, r4]; 16 bytes smaller (0x2a0 vs 0x2b0); 126 words differ (first +0x4)
void func_02026ca8(Unk02022808K *a, s32 b) {
    s32 i;
    for (i = 0; i < b; i++) {
        Unk02022808K *e = &a[i];
        switch (e->mUnk_00) {
            case 1:
            case 2:
            case 3:
                if (e->mUnk_01 != 0) {
                    e->mUnk_01--;
                    break;
                }
                e->mUnk_02 -= 12;
                if (e->mUnk_02 < 4) {
                    e->mUnk_00 = 0;
                    break;
                }
                e->mUnk_08 += e->mUnk_0c;
                e->mUnk_0a += e->mUnk_0e;
                break;
            case 4:
            case 5:
            case 6:
                e->mUnk_02--;
                if (e->mUnk_02 < 1) {
                    e->mUnk_00 = 0;
                    break;
                }
                e->mUnk_08 += e->mUnk_0c;
                e->mUnk_0a += e->mUnk_0e;
                break;
            case 7:
                e->mUnk_01--;
                if (e->mUnk_01 < 1) {
                    e->mUnk_00 = 0;
                    break;
                }
                e->mUnk_08 += e->mUnk_0c;
                e->mUnk_0a += e->mUnk_0e;
                break;
            case 8:
                e->mUnk_01--;
                if (e->mUnk_01 < 1) {
                    e->mUnk_00 = 9;
                    e->mUnk_0c = -e->mUnk_0c >> 1;
                    e->mUnk_0e = -e->mUnk_0e >> 1;
                    break;
                }
                e->mUnk_08 += e->mUnk_0c;
                e->mUnk_0a += e->mUnk_0e;
                break;
            case 9:
                e->mUnk_02 -= 8;
                if (e->mUnk_02 < 1) {
                    e->mUnk_00 = 0;
                    break;
                }
                e->mUnk_06 += 0x600;
                e->mUnk_08 += e->mUnk_0c;
                e->mUnk_0a += e->mUnk_0e;
                break;
            case 10:
                e->mUnk_02 -= 12;
                if (e->mUnk_02 < 1) {
                    e->mUnk_00 = 0;
                    break;
                }
                e->mUnk_06 += 0x600;
                e->mUnk_08 += e->mUnk_0c;
                e->mUnk_0a += e->mUnk_0e;
                break;
            case 11:
                e->mUnk_02 -= 12;
                if (e->mUnk_02 < 1) {
                    e->mUnk_00 = 0;
                    break;
                }
                e->mUnk_06 += 0x600;
                e->mUnk_08 += e->mUnk_0c;
                e->mUnk_0a += e->mUnk_0e;
                e->mUnk_0e += 8;
                break;
        }
    }
}

// non-matching: size, frame: 12 bytes smaller; three separate zero stack words at [sp+0x24], [sp+0x28], [sp+0x2c] and
// r8 = 0 are used for the zero stores, the table values are loaded in a different order into other registers
void func_02026864(Unk02022808K *a, s32 b, s32 c) {
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    s32 n;
    s32 o;
    s32 p;
    s32 q;
    s32 r;
    s32 s;
    s32 t;
    s32 u;
    s32 v;
    m = (c << 13 & 0xffff) >> 4 << 1;
    n = ((c << 13) + 0xaaaa & 0xffff) >> 4 << 1;
    o = ((c << 13) + 0x5555 & 0xffff) >> 4 << 1;
    reg_G3_TEXIMAGE_PARAM = 0x20000000;
    k = data_020df688[m + 1];
    l = data_020df688[m];
    p = data_020df688[o + 1];
    q = data_020df688[o];
    r = data_020df688[n + 1];
    s = data_020df688[n];
    for (i = 0; i < b; i++) {
        Unk02022808K *e = &a[i];
        if (e->mUnk_00 == 0) {
            continue;
        }
        if (e->mUnk_00 == 1 && e->mUnk_01 != 0) {
            continue;
        }
        j = e->mUnk_08;
        t = e->mUnk_0a;
        u = e->mUnk_02;
        v = e->mUnk_04;
        switch (e->mUnk_00) {
            case 4:
            case 5:
            case 6:
                reg_G3_POLYGON_ATTR = 0x031e00c0;
                reg_G3_COLOR = v;
                reg_G3_BEGIN_VTXS = 0;
                reg_G3_VTX_16 = (u16) j | (u16) (s16) (t - u) << 16;
                reg_G3_VTX_16 = 0xfc00;
                reg_G3_VTX_XY = (u16) (s16) (j - u) | (u16) (s16) (t + u) << 16;
                reg_G3_VTX_XY = (u16) (s16) (j + u) | (u16) (s16) (t + u) << 16;
                reg_G3_END_VTXS = 0;
                break;
            case 1:
            case 2:
            case 3:
            case 7:
            case 8:
            case 9:
                reg_G3_POLYGON_ATTR = 0x031e00c0;
                reg_G3_COLOR = v;
                reg_G3_BEGIN_VTXS = 0;
                reg_G3_VTX_16 = (u16) (s16) (j + (s16) (l * u >> 12)) | (u16) (s16) (t + (s16) (k * u >> 12)) << 16;
                reg_G3_VTX_16 = 0xfc00;
                reg_G3_VTX_XY = (u16) (s16) (j + (s16) (q * u >> 12)) | (u16) (s16) (t + (s16) (p * u >> 12)) << 16;
                reg_G3_VTX_XY = (u16) (s16) (j + (s16) (s * u >> 12)) | (u16) (s16) (t + (s16) (r * u >> 12)) << 16;
                reg_G3_END_VTXS = 0;
                break;
            case 10:
            case 11:
                m = (e->mUnk_06 & 0xffff) >> 4 << 1;
                reg_G3_POLYGON_ATTR = 0x031700c0;
                reg_G3_COLOR = v;
                reg_G3_MTX_PUSH = 0;
                reg_G3_MTX_TRANS = j;
                reg_G3_MTX_TRANS = t;
                reg_G3_MTX_TRANS = -1024;
                n = data_020df688[m + 1];
                o = data_020df688[m];
                func_020c3da8(o, n);
                func_020c3d6c(o, n);
                reg_G3_BEGIN_VTXS = 0;
                reg_G3_VTX_16 = (u16) (s16) -u << 16;
                reg_G3_VTX_16 = 0;
                reg_G3_VTX_XY = (u16) (s16) -u | (u16) u << 16;
                reg_G3_COLOR = 0x7fff;
                reg_G3_VTX_XY = (u16) u | (u16) u << 16;
                reg_G3_END_VTXS = 0;
                reg_G3_MTX_POP = 1;
                break;
        }
    }
}

// non-matching: size, frame: 40 bytes smaller; r7 is also pushed with 4 bytes of stack, the array fields at +0xc and
// +0xe are reached through pool constants plus the index shifted by 4, and the stores at +0xc2/+0xc4 use a shared base
// register
s32 func_02026608(Unk02022808 *a, s32 b, s16 c, s16 d, s16 e, s16 f, u8 g) {
    s32 i;
    for (i = a->mUnk_4dbc; i < 128; i++) {
        if (a->mUnk_4dc0[i].mUnk_00 == 0) {
            break;
        }
    }
    a->mUnk_4dbc = i;
    if (i >= 128) {
        return -1;
    }
    a->mUnk_4dc0[i].mUnk_00 = b;
    a->mUnk_4dc0[i].mUnk_08 = c;
    a->mUnk_4dc0[i].mUnk_0a = d;
    a->mUnk_4dc0[i].mUnk_0c = e;
    a->mUnk_4dc0[i].mUnk_0e = f;
    a->mUnk_4dc0[i].mUnk_01 = g;
    switch (b) {
        case 1:
        case 2:
        case 3:
            *OFFSET_PTR(s16, a, 0x4dcc + (i << 4)) = *OFFSET_PTR(s16, a, 0x4dcc + (i << 4)) >> 1;
            *OFFSET_PTR(s16, a, 0x4dce + (i << 4)) = *OFFSET_PTR(s16, a, 0x4dce + (i << 4)) >> 1;
            a->mUnk_4dc0[i].mUnk_02 = 192;
            if (b == 1) {
                a->mUnk_4dc0[i].mUnk_04 = 0x7fff;
            } else if (b == 2) {
                a->mUnk_4dc0[i].mUnk_04 = 0x3ff;
            } else if (b == 3) {
                a->mUnk_4dc0[i].mUnk_04 = 0x1f;
            }
            break;
        case 4:
        case 5:
        case 6:
            a->mUnk_4dc0[i].mUnk_02 = 64;
            if (b == 4) {
                a->mUnk_4dc0[i].mUnk_04 = 0x7fff;
            } else if (b == 5) {
                a->mUnk_4dc0[i].mUnk_04 = 0x3ff;
            } else if (b == 6) {
                a->mUnk_4dc0[i].mUnk_04 = 0x1f;
            }
            break;
        case 7:
        case 8:
            a->mUnk_4dc0[i].mUnk_04 = 0x7fff;
            a->mUnk_4dc0[i].mUnk_02 = 128;
            break;
        case 10:
        case 11:
            a->mUnk_4dc0[i].mUnk_08 = a->mUnk_4dc0[i].mUnk_08 + e * func_020b2bd4(&data_020f44bc->mUnk_04, 8);
            a->mUnk_4dc0[i].mUnk_0a = a->mUnk_4dc0[i].mUnk_0a + f * func_020b2bd4(&data_020f44bc->mUnk_04, 8);
            a->mUnk_4dc0[i].mUnk_06 = func_020b2bfc(&data_020f44bc->mUnk_04);
            a->mUnk_4dc0[i].mUnk_02 = func_020b2bd4(&data_020f44bc->mUnk_04, 128) + 256;
            if (b == 10) {
                a->mUnk_4dc0[i].mUnk_04 = 0x3ff;
            } else {
                a->mUnk_4dc0[i].mUnk_04 = 0x7fe0;
            }
            break;
    }
    return i;
}

void func_020265c8(Unk02022808 *a, Unk02022808B *b, s32 c, s32 d) {
    s32 i;
    for (i = 0; i < c; i++) {
        func_01ff9f88(a, b, i, d);
    }
}

void func_02026570(Unk02022808 *a) {
    s32 i;
    s32 j;
    j = a->mUnk_4c78;
    for (i = 0; i < a->mUnk_4c7c; i++) {
        a->mUnk_4c14[j].mUnk_10 = -4096 - (i << 9);
        j--;
        if (j < 0) {
            j = a->mUnk_4c7c - 1;
        }
    }
}
