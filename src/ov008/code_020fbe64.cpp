#include "ov008/code_020fbe64.h"
#include "ov008/code_020fc4f4.h"
#include "main/code_020b6714.h"
#include "main/code_020b1064.h"
#include "main/code_020b46d8.h"
#include "main/code_020b44a0.h"
#include "main/code_020d93b4.h"
#include "code_020d3510.h"
#include "file_archive_access_7.h"
#include "fixed_arctangent.h"
#include "code_020c1734.h"
#include "code_020c1504.h"
#include "code_020c1734.h"
#include "ov008/code_020fa3a0_ov008.h"
#include "ov008/code_020fa8b0.h"
#include "ov008/code_020fb0c0_ov008.h"

extern s16 data_020df688[];
extern u8 data_ov008_020fd228[];
extern u8 data_ov008_020fd248[];
extern u8 data_ov008_020fd268[];

static inline s32 func_ov008_020fbf0c_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

#pragma thumb off

// non-matching: size, frame: the push list lacks r9 and there is no sub sp, #4; the word at sp+44 is loaded into r4
// right after the byte at sp+32 is tested and kept there, here it is loaded from the stack at its use and stored back
// to sp+36; 4 bytes smaller
void func_ov008_020fc1e4(Unk020fa8b0B *a, s32 b, s32 c, u32 d, bool e, s32 f, s32 g, s32 h) {
    s32 r7;
    s32 r8;
    s32 r9;
    s32 r1;
    s32 r2;
    s32 r5;
    if (e != 0) {
        r7 = a->mUnk_00 + 5;
        r9 = (a->mUnk_08 + (r7 << 12)) - (b << 12);
        r8 = (a->mUnk_0c + ((a->mUnk_04 + 5) << 12)) - (c << 12);
        if (func_ov008_020fc4f4(r9) < 0x40000 && func_ov008_020fc4f4(r8) < 0x40000) {
            r7 = FX_Sqrt(MUL_FIXED12_ROUNDED(r9, r9) + MUL_FIXED12_ROUNDED(r8, r8));
            if (r7 > 0) {
                r8 = (FX_Atan2Idx(r8, r9) >> 4) << 1;
                r1 = r7 >> (d + 5);
                r7 = data_020df688[r8];
                r8 = data_020df688[r8 + 1];
                if (r1 < 0x1000) {
                    r2 = func_020c1734(0x1000 - r1, 0x1000 + r1) >> 2;
                    if (d != 0) {
                        r2 <<= 1;
                    }
                    a->mUnk_10 += MUL_FIXED12_ROUNDED(r8, r2) << 8;
                    a->mUnk_14 += MUL_FIXED12_ROUNDED(r7, r2) << 8;
                }
            }
        }
    }
    a->mUnk_10 = a->mUnk_10 - (a->mUnk_08 >> 3);
    a->mUnk_14 = a->mUnk_14 - (a->mUnk_0c >> 3);
    a->mUnk_10 = a->mUnk_10 >> 1;
    a->mUnk_14 = a->mUnk_14 >> 1;
    a->mUnk_08 = a->mUnk_08 + a->mUnk_10;
    a->mUnk_0c = a->mUnk_0c + a->mUnk_14;
    r5 = 0x1000;
    r8 = (a->mUnk_08 + ((a->mUnk_00 + 5) << 12)) - (f << 12);
    r7 = (a->mUnk_0c + ((a->mUnk_04 + 5) << 12)) - (g << 12);
    if (func_ov008_020fc4f4(r8) < 0x1000 && func_ov008_020fc4f4(r7) < 0x1000) {
        r5 = FX_Sqrt(MUL_FIXED12_ROUNDED(r8, r8) + MUL_FIXED12_ROUNDED(r7, r7));
    }
    r1 = r5 >> 7;
    if (r1 >= 0x1000) {
        h = 0;
    } else {
        h = MUL_FIXED12_ROUNDED(h, func_020c1734(0x1000 - r1, 0x1000 + r1));
    }
    a->mUnk_1c = a->mUnk_1c + (h >> 2);
    a->mUnk_1c = a->mUnk_1c - (data_020df688[(((a->mUnk_18 << 4) & 0xffff) >> 4) * 2] >> 4);
    a->mUnk_1c = a->mUnk_1c >> 2;
    if (a->mUnk_1c > 512) {
        a->mUnk_1c = 512;
    }
    if (a->mUnk_1c < -512) {
        a->mUnk_1c = -512;
    }
    a->mUnk_18 = a->mUnk_18 + a->mUnk_1c;
    if (func_ov008_020fc4f4((a->mUnk_18 << 20) >> 20) < 128 && func_ov008_020fc4f4(a->mUnk_1c) < 128) {
        a->mUnk_1c = 0;
        a->mUnk_18 = a->mUnk_1c;
    }
}

Unk020fc4f4B *func_ov008_020fbf0c(Unk020fc4f4B *a, u32 b) {
    Unk020fc4f4G m[9];
    u8 v1[67];
    Unk020fc4f4A *p;
    Unk020fc4f4A *q;
    FSFile f1;
    FSFile f2;
    FSFile f3;
    u32 r6;
    u32 r7;
    a->mUnk_00.mUnk_00 = 0;
    a->mUnk_00.mUnk_04 = 0;
    a->mUnk_00.mUnk_08 = 0;
    a->mUnk_0c.mUnk_00 = 0;
    p = &a->mUnk_0c;
    p->mUnk_04 = 0;
    p->mUnk_08 = 0;
    a->mUnk_18.mUnk_00 = 0;
    q = &a->mUnk_18;
    q->mUnk_04 = 0;
    q->mUnk_08 = 0;
    sprintf((char *) v1, (const char *) data_ov008_020fd228, b);
    func_020b46d8(&f1, v1);
    r6 = func_ov008_020fc4fc(func_020b4554(&f1));
    m[3] = *(Unk020fc4f4G *) func_020d93b4(&m[0], 1);
    r7 = a->mUnk_00.mUnk_04;
    if (r6 > r7) {
        func_ov008_020fc588(&a->mUnk_00, r6 - r7, m[3]);
    } else if (r6 < r7) {
        func_020d93b4(&m[6], 1);
        a->mUnk_00.mUnk_04 = a->mUnk_00.mUnk_04 - (r7 - r6);
    }
    func_020b44a0(&f1, a->mUnk_00.mUnk_00, 0);
    DC_FlushRange(a->mUnk_00.mUnk_00, a->mUnk_00.mUnk_04);
    sprintf((char *) v1, (const char *) data_ov008_020fd248, b);
    func_020b46d8(&f2, v1);
    r6 = func_ov008_020fc4fc(func_020b4554(&f2));
    m[4] = *(Unk020fc4f4G *) func_020d93b4(&m[1], 1);
    r7 = a->mUnk_18.mUnk_04;
    if (r6 > r7) {
        func_ov008_020fc588(&a->mUnk_18, r6 - r7, m[4]);
    } else if (r6 < r7) {
        func_020d93b4(&m[7], 1);
        a->mUnk_18.mUnk_04 = a->mUnk_18.mUnk_04 - (r7 - r6);
    }
    func_020b44a0(&f2, a->mUnk_18.mUnk_00, 0);
    DC_FlushRange(a->mUnk_18.mUnk_00, a->mUnk_18.mUnk_04);
    sprintf((char *) v1, (const char *) data_ov008_020fd268, b);
    func_020b46d8(&f3, v1);
    b = func_ov008_020fc4fc(func_020b4554(&f3));
    m[5] = *(Unk020fc4f4G *) func_020d93b4(&m[2], 1);
    r6 = a->mUnk_0c.mUnk_04;
    if (b > r6) {
        func_ov008_020fc588(&a->mUnk_0c, b - r6, m[5]);
    } else if (b < r6) {
        func_020d93b4(&m[8], 1);
        a->mUnk_0c.mUnk_04 = a->mUnk_0c.mUnk_04 - (r6 - b);
    }
    func_020b44a0(&f3, a->mUnk_0c.mUnk_00, 0);
    DC_FlushRange(a->mUnk_0c.mUnk_00, a->mUnk_0c.mUnk_04);
    if (func_ov008_020fbf0c_inline(&f3) != 0) {
        FS_CloseFile(&f3);
    }
    if (func_ov008_020fbf0c_inline(&f2) != 0) {
        FS_CloseFile(&f2);
    }
    if (func_ov008_020fbf0c_inline(&f1) != 0) {
        FS_CloseFile(&f1);
    }
    return a;
}

void func_ov008_020fbe94(Unk020fc4f4B *a) {
    func_020b6674(data_020f5008, 63, (s32) a->mUnk_00.mUnk_00, 0, a->mUnk_00.mUnk_04);
    func_020b6674(data_020f5008, 54, (s32) a->mUnk_18.mUnk_00, 0, a->mUnk_18.mUnk_04);
    func_020b6674(data_020f5008, 57, (s32) a->mUnk_0c.mUnk_00, 0, a->mUnk_0c.mUnk_04);
}

void func_ov008_020fbe64(Unk020fa8b0B *a) {
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    a->mUnk_08 = 0;
    a->mUnk_0c = 0;
    a->mUnk_10 = 0;
    a->mUnk_14 = 0;
    a->mUnk_18 = 0;
    a->mUnk_1c = 0;
    a->mUnk_20 = 0;
    a->mUnk_22 = 0;
}
