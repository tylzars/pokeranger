#include "ov008/code_020fa3a0_ov008.h"
#include "ov008/code_020fa8b0.h"
#include "ov008/code_020fc4f4.h"
#include "code_020c1734.h"
#include "code_020c5094.h"
#include "main/code_020b44a0.h"
#include "main/code_020b1064.h"
#include "registers.h"

#pragma thumb off

void func_ov008_020fa3a0() {
    u32 v1;
    u32 i;
    Unk020fa8b0B *p;
    u32 r7;
    u32 r6;
    s32 x;
    s32 y;
    r7 = 0;
    v1 = data_ov008_020fd320->mUnk_40;
    r6 = 0;
    x = MUL_FIXED12_ROUNDED(data_ov008_020fd320->mUnk_3c + 0x180, func_020c1734((v1 - 240) << 12, 0x01770000));
    for (i = 0; i < data_ov008_020fd320->mUnk_38; i++) {
        p = &data_ov008_020fd320->mUnk_34[i];
        if (p->mUnk_22 == 0) {
            y = p->mUnk_04 + (p->mUnk_0c >> 12);
            if (416 - x + y >= 0 && 384 - x + y <= 192 && r7 < 128) {
                Unk020fa8b0A *q = &data_ov008_020fd320->mUnk_58[r7++];
                s32 a = func_ov008_020fa9d0(p);
                s32 b = func_ov008_020fa9c0(p);
                func_ov008_020fa8b0(q, (s16) a, (s16) (384 - x + b), 0, 0, 0, 0x300, 0x8000, 0, p->mUnk_20 - 32, 0,
                                    (p->mUnk_18 >> 7) & 31);
            }
        } else {
            y = p->mUnk_04 + (p->mUnk_0c >> 12);
            if (384 - x + y <= 192 && r7 < 128) {
                if (y + 384 - x > 66) {
                    Unk020fa8b0A *q = &data_ov008_020fd320->mUnk_58[r7++];
                    s32 a = func_ov008_020fa9d0(p);
                    s32 b = func_ov008_020fa9c0(p);
                    func_ov008_020fa8b0(q, (s16) a, (s16) (384 - x + b), 0, 0, 0, 0x300, 0x8000, 0, p->mUnk_20 - 32, 0,
                                        (p->mUnk_18 >> 7) & 31);
                } else {
                    Unk020fa8b0A *q = &data_ov008_020fd320->mUnk_58[r7++];
                    s32 a = func_ov008_020fa9d0(p);
                    s32 b = func_ov008_020fa9c0(p);
                    func_ov008_020fa8b0(q, (s16) a, (s16) (66 - y + b), 0, 0, 0, 0x300, 0x8000, 0, p->mUnk_20 - 32, 0,
                                        (p->mUnk_18 >> 7) & 31);
                }
            }
        }
        y = p->mUnk_04 + (p->mUnk_0c >> 12);
        if (408 - x + y >= 192 && 384 - x + y <= 384 && r6 < 128) {
            Unk020fa8b0A *q = &data_ov008_020fd320->mUnk_54[r6++];
            s32 a = func_ov008_020fa9d0(p);
            s32 b = func_ov008_020fa9c0(p);
            func_ov008_020fa8b0(q, (s16) a, (s16) (192 - x + b), 0, 0, 0, 0x300, 0x8000, 0, p->mUnk_20 - 32, 0,
                                (p->mUnk_18 >> 7) & 31);
        }
    }
    for (; r6 < 128; r6++) {
        data_ov008_020fd320->mUnk_54[r6].mUnk_00 = (data_ov008_020fd320->mUnk_54[r6].mUnk_00 & 0xc1fffcff) | 0x200;
    }
    for (; r7 < 128; r7++) {
        data_ov008_020fd320->mUnk_58[r7].mUnk_00 = (data_ov008_020fd320->mUnk_58[r7].mUnk_00 & 0xc1fffcff) | 0x200;
    }
    if (v1 == 0x1860) {
        reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
    }
    DC_FlushRange(data_ov008_020fd320->mUnk_54, 0x400);
    if (v1 < 0x1860) {
        GXS_LoadOAM(data_ov008_020fd320->mUnk_54, 0, 0x400);
    } else {
        GX_LoadOAM(data_ov008_020fd320->mUnk_54, 0, 0x400);
    }
    DC_FlushRange(data_ov008_020fd320->mUnk_58, 0x400);
    if (v1 < 0x1860) {
        GX_LoadOAM(data_ov008_020fd320->mUnk_58, 0, 0x400);
    } else {
        GXS_LoadOAM(data_ov008_020fd320->mUnk_58, 0, 0x400);
    }
    ((u32 *) data_027c0000 + 0xc00)[0x3fe] |= 1;
    func_ov008_020fc868(data_ov008_020fd320->mUnk_44, v1 - 0x1860);
}
