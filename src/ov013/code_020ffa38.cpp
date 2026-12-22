#include "ov013/code_020ffa38.h"
#include "main/code_02096524.h"
#include "main/code_02096594.h"
#include "main/code_02097f74.h"
#include "main/code_020b6714.h"
#include "main/code_02001afc.h"
#include "code_020c5034.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02102fd0.h"
#include "main/code_0208fc40.h"
#include "main/code_02096610.h"
#include "ov013/code_020fa3a0_ov013.h"
#include "main/code_020965c8.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208eac8.h"
#include "code_020c833c.h"
#include "code_020c4fd4.h"
#include "code_020c4954.h"
#include "main/code_0201cf50.h"
#include "main/code_0202b680.h"
#include "ov015/code_02108400.h"
#include "ov015/code_0210a354.h"
#include "main/code_020964f8.h"
#include "main/code_020147d4.h"
#include "main/code_0208fcd0.h"
#include "main/code_02001af4.h"
#include "main/code_02073eb8.h"

void ModeCommu::func_ov013_02101878(u32 a) {
    func_02096610(&mUnk_61b8, 8, 2, OFFSET_PTR(u32, this, 0x4638));
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 1, 2, 0);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_02096594(&mUnk_61b8, func_02097f74(data_020f474c, 17, a));
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mUnk_04,
                  mUnk_b600->mUnk_20->mUnk_00->mUnk_00 + 0x3c0, mUnk_61b8.mUnk_08);
}

void ModeCommu::func_ov013_021016b4(u32 a, u16 *b, s32 c) {
    if (c != 0 && a != 0) {
        func_02096610(&mUnk_61b8, 25, 2, OFFSET_PTR(u32, this, 0x5538) + (a - 1) * 400);
    } else {
        func_02096610(&mUnk_61b8, 25, 4, OFFSET_PTR(u32, this, 0x48b8) + a * 800);
    }
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 2, 3, 1);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_020965c8(&mUnk_61b8, b);
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mUnk_04,
                  a != 2 ? a * 0xe60 + mUnk_b5d8[a]->mUnk_20->mUnk_00->mUnk_00
                         : mUnk_b5d8[a]->mUnk_20->mUnk_00->mUnk_00 + 0x14a0,
                  mUnk_61b8.mUnk_08);
}

void ModeCommu::func_ov013_0210153c(u32 a, u16 *b) {
    func_02096610(&mUnk_61b8, 19, 2, OFFSET_PTR(u32, this, 0x48b8) + a * 0x130);
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 2, 4, 1);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_020965c8(&mUnk_61b8, b);
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mUnk_04,
                  ((a * 0x26 + 0x40) << 5) + mUnk_b5e4[a]->mUnk_20->mUnk_00->mUnk_00, mUnk_61b8.mUnk_08);
}

void ModeCommu::func_ov013_021013d0(u32 a) {
    func_02096610(&mUnk_61b8, 10, 2, OFFSET_PTR(u32, this, 0x48b8));
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 2, 3, 0);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_02096594(&mUnk_61b8, func_02097f74(data_020f474c, 17, a));
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mUnk_04,
                  mUnk_b5f8->mUnk_20->mUnk_00->mUnk_00 + 0x600, mUnk_61b8.mUnk_08);
}

void ModeCommu::func_ov013_02101260() {
    func_02096610(&mUnk_61b8, 8, 4, OFFSET_PTR(u32, this, 0x48b8));
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 2, 3, 0);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_020965c8(&mUnk_61b8, func_02097f74(data_020f474c, 17, 0x00d5002b));
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mUnk_04,
                  mUnk_b5fc->mUnk_20->mUnk_00->mUnk_00 + 0x900, mUnk_61b8.mUnk_08);
}

void ModeCommu::func_ov013_02100f94() {
    func_02096610(&mUnk_61b8, 14, 2, OFFSET_PTR(u32, this, 0x48b8));
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 1, 2, 0);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_02096594(&mUnk_61b8, func_02097f74(data_020f474c, 17, 0x00d50026));
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mUnk_04, mUnk_b624->mUnk_20->mUnk_00->mUnk_00,
                  mUnk_61b8.mUnk_08);
    data_020f474c->mUnk_18 = mUnk_bd90;
    func_02096610(&mUnk_61b8, 7, 2, OFFSET_PTR(u32, this, 0x4c38));
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    if (mUnk_bd90 < 100) {
        func_02096608(&mUnk_61b8, 11, 14, 0);
    } else {
        func_02096608(&mUnk_61b8, 12, 13, 0);
    }
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_02096594(&mUnk_61b8, func_02097f74(data_020f474c, 17, 0x00d50027));
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mUnk_04,
                  mUnk_b624->mUnk_20->mUnk_00->mUnk_00 + 0x380, mUnk_61b8.mUnk_08);
}

void func_ov013_02100cc0(ModeCommu *a) {
    func_02096610(&a->mUnk_61b8, 5, 2, OFFSET_PTR(u32, a, 0x48b8));
    func_02096468(&a->mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&a->mUnk_61b8, 2, 3, 0);
    a->mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&a->mUnk_61b8, 0, 0);
    func_02096524(&a->mUnk_61b8);
    func_02096594(&a->mUnk_61b8, func_02097f74(data_020f474c, 17, 0x00d50045));
    DC_FlushRange(a->mUnk_61b8.mUnk_04, a->mUnk_61b8.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) a->mUnk_61b8.mUnk_04,
                  a->mUnk_b540.mUnk_48[func_0208eac8(&a->mUnk_b540, 0x23)]->mUnk_0c24.mUnk_20->mUnk_00->mUnk_00 + 0x380,
                  a->mUnk_61b8.mUnk_08);
    func_02096610(&a->mUnk_61b8, 5, 2, OFFSET_PTR(u32, a, 0x49f8));
    func_02096468(&a->mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&a->mUnk_61b8, 2, 3, 0);
    a->mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&a->mUnk_61b8, 0, 0);
    func_02096524(&a->mUnk_61b8);
    func_02096594(&a->mUnk_61b8, func_02097f74(data_020f474c, 17, 0x00d50046));
    DC_FlushRange(a->mUnk_61b8.mUnk_04, a->mUnk_61b8.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) a->mUnk_61b8.mUnk_04,
                  a->mUnk_b540.mUnk_48[func_0208eac8(&a->mUnk_b540, 0x24)]->mUnk_0c24.mUnk_20->mUnk_00->mUnk_00 + 0x380,
                  a->mUnk_61b8.mUnk_08);
}

#pragma thumb on
void func_ov013_02100b00(ModeCommu *a, u16 *b) {
    vu16 z;
    u16 d[2];
    s32 i;
    if (a->mUnk_bc34 != 0) {
        func_02096610(&a->mUnk_61b8, 20, 2, OFFSET_PTR(u32, a, 0x48b8));
        func_02096468(&a->mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
        func_02096608(&a->mUnk_61b8, 5, 6, 0);
        a->mUnk_61b8.mUnk_00 &= ~2;
        func_020965f8(&a->mUnk_61b8, 3, 0);
        func_02096524(&a->mUnk_61b8);
        z = 0;
        MIi_CpuClear16(z, d, 4);
        for (i = 0; i < 12; i++) {
            d[0] = b[i];
            if (i < 4) {
                a->mUnk_61b8.mUnk_0b = i * 11 + 3;
            } else if (i < 8) {
                a->mUnk_61b8.mUnk_0b = i * 11 + 12;
            } else {
                a->mUnk_61b8.mUnk_0b = i * 11 + 21;
            }
            func_020965c8(&a->mUnk_61b8, &d[0]);
        }
        DC_FlushRange(a->mUnk_61b8.mUnk_04, a->mUnk_61b8.mUnk_08);
        func_020b6618(data_020f5008, 150, (s32) GXS_LoadOBJ, (s32) a->mUnk_61b8.mUnk_04,
                      **((Unk021033d4C *) a->mUnk_bc34)->mUnk_1c->mUnk_20 + 0x900, a->mUnk_61b8.mUnk_08);
    }
}
#pragma thumb off
#pragma thumb on

void ModeCommu::func_ov013_021009ac(u16 *a) {
    u32 *q;
    func_02096610(&mUnk_61b8, 24, 8, OFFSET_PTR(u32, this, 0x1238));
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 1, 2, 3);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 2, 0);
    func_020965e8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_020965c8(&mUnk_61b8, a);
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    q = mUnk_61b8.mUnk_04;
    func_020c4b5c(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_b41c)) + 0xe0,
                  mUnk_61b8.mUnk_08);
}

#pragma thumb on
void func_ov013_02100858(ModeCommu *a, u16 *b) {
    u32 *q;
    func_02096610(&a->mUnk_61b8, 22, 10, (u32 *) a->pad_1238);
    func_02096468(&a->mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&a->mUnk_61b8, 1, 2, 3);
    a->mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&a->mUnk_61b8, 2, 4);
    func_020965e8(&a->mUnk_61b8, 0, 0);
    func_02096524(&a->mUnk_61b8);
    func_020965c8(&a->mUnk_61b8, b);
    DC_FlushRange(a->mUnk_61b8.mUnk_04, a->mUnk_61b8.mUnk_08);
    q = a->mUnk_61b8.mUnk_04;
    func_020c4b5c(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &a->mUnk_b41c)) + 0xc0,
                  a->mUnk_61b8.mUnk_08);
}

void func_ov013_02100648(ModeCommu *a, s32 b) {
    u32 *q;
    func_02096610(&a->mUnk_61b8, 28, 6, (u32 *) a->pad_1238);
    func_02096468(&a->mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&a->mUnk_61b8, 5, 6, 1);
    a->mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&a->mUnk_61b8, 8, 0);
    func_020965e8(&a->mUnk_61b8, 0, 0);
    func_02096524(&a->mUnk_61b8);
    data_020f474c->mUnk_20 = (u32) a->mUnk_bc58 + 0x18;
    data_020f474c->mUnk_24 = (u32) func_ov015_0210a354(func_ov015_02108e24(b));
    func_020965c8(&a->mUnk_61b8, func_02097f74(data_020f474c, 0x11, 0xd5003a));
    DC_FlushRange(a->mUnk_61b8.mUnk_04, a->mUnk_61b8.mUnk_08);
    q = a->mUnk_61b8.mUnk_04;
    func_020c4b5c(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &a->mUnk_b41c)) + 0x40,
                  a->mUnk_61b8.mUnk_08);
    func_02096610(&a->mUnk_61b8, 24, 2, (u32 *) a->pad_1238);
    func_020965f8(&a->mUnk_61b8, 0, 0);
    func_020965e8(&a->mUnk_61b8, 0, 0);
    func_02096608(&a->mUnk_61b8, 1, 2, 3);
    func_02096524(&a->mUnk_61b8);
    func_02096594(&a->mUnk_61b8, func_02097f74(data_020f474c, 0x11, 0xd5003d));
    DC_FlushRange(a->mUnk_61b8.mUnk_04, a->mUnk_61b8.mUnk_08);
    q = a->mUnk_61b8.mUnk_04;
    func_020c4b5c(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &a->mUnk_b41c)) + 0x15e0,
                  a->mUnk_61b8.mUnk_08);
}

void func_ov013_021004f0(ModeCommu *a, u16 *b) {
    u32 *q;
    func_02096610(&a->mUnk_61b8, 12, 2, (u32 *) a->pad_1238);
    func_02096468(&a->mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&a->mUnk_61b8, 2, 14, 10);
    a->mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&a->mUnk_61b8, 2, 0);
    func_020965e8(&a->mUnk_61b8, 0, 0);
    func_02096524(&a->mUnk_61b8);
    func_02096594(&a->mUnk_61b8, b);
    DC_FlushRange(a->mUnk_61b8.mUnk_04, a->mUnk_61b8.mUnk_08);
    q = a->mUnk_61b8.mUnk_04;
    func_020c4a8c(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &a->mUnk_b444)) + 0x600,
                  a->mUnk_61b8.mUnk_08);
}
#pragma thumb off
#pragma thumb on

void ModeCommu::func_ov013_02100398(u16 *a) {
    u32 *q;
    func_02096610(&mUnk_61b8, 25, 4, OFFSET_PTR(u32, this, 0x1238));
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 2, 3, 1);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 2, 0);
    func_020965e8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_020965c8(&mUnk_61b8, a);
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    q = mUnk_61b8.mUnk_04;
    func_020c4a8c(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_b444)) + 0x900,
                  mUnk_61b8.mUnk_08);
}

#pragma thumb on

void func_ov013_021000f4(ModeCommu *a, s32 b) {
    s32 n;
    if (b >= 0 && b < 7) {
        n = b + 0x1039;
        func_02096610(&a->mUnk_61b8, 23, 2, (u32 *) a->pad_1238);
        func_02096468(&a->mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
        func_02096608(&a->mUnk_61b8, 2, 3, 0);
        a->mUnk_61b8.mUnk_00 &= ~2;
        func_020965f8(&a->mUnk_61b8, 0, 0);
        func_020965e8(&a->mUnk_61b8, 0, 2);
        func_02096524(&a->mUnk_61b8);
        func_020965c8(&a->mUnk_61b8, func_02015408(data_020f18ac, n));
        DC_FlushRange(a->mUnk_61b8.mUnk_04, a->mUnk_61b8.mUnk_08);
        func_020c4bc4(a->mUnk_61b8.mUnk_04, 32, a->mUnk_61b8.mUnk_08);
        func_02096610(&a->mUnk_61b8, 15, 2, (u32 *) a->pad_1238);
        func_02096608(&a->mUnk_61b8, 2, 4, 0);
        func_02096524(&a->mUnk_61b8);
        func_020965c8(&a->mUnk_61b8, func_02097f74(data_020f474c, 5, func_02015348(data_020f18ac, n)));
        DC_FlushRange(a->mUnk_61b8.mUnk_04, a->mUnk_61b8.mUnk_08);
        func_020c4bc4(a->mUnk_61b8.mUnk_04, 0x5e0, a->mUnk_61b8.mUnk_08);
        func_02096610(&a->mUnk_61b8, 15, 2, (u32 *) a->pad_1238);
        func_02096608(&a->mUnk_61b8, 2, 4, 0);
        func_02096524(&a->mUnk_61b8);
        func_020965c8(&a->mUnk_61b8, func_02097f74(data_020f474c, 0x11, 0xd50003));
        a->mUnk_61b8.mUnk_0b = 40;
        func_020965c8(&a->mUnk_61b8, func_02015380(data_020f18ac, n));
        DC_FlushRange(a->mUnk_61b8.mUnk_04, a->mUnk_61b8.mUnk_08);
        func_020c4bc4(a->mUnk_61b8.mUnk_04, 0x9a0, a->mUnk_61b8.mUnk_08);
        func_02096610(&a->mUnk_61b8, 26, 10, (u32 *) a->pad_1238);
        func_02096608(&a->mUnk_61b8, 1, 5, 0);
        func_02096524(&a->mUnk_61b8);
        func_020965c8(&a->mUnk_61b8, func_020153c4(data_020f18ac, n));
        DC_FlushRange(a->mUnk_61b8.mUnk_04, a->mUnk_61b8.mUnk_08);
        func_020c4bc4(a->mUnk_61b8.mUnk_04, 0xd60, a->mUnk_61b8.mUnk_08);
    }
}

void func_ov013_020fff18(ModeCommu *a, s32 b, s32 c) {
    func_02096610(&a->mUnk_61b8, 26, 3, (u32 *) a->pad_1238);
    func_02096468(&a->mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&a->mUnk_61b8, 1, 2, 0);
    a->mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&a->mUnk_61b8, 0, 4);
    func_020965e8(&a->mUnk_61b8, 0, 0);
    func_02096524(&a->mUnk_61b8);
    func_02096594(&a->mUnk_61b8, func_02097f74(data_020f474c, 0x11, data_ov013_021075d0[b].mUnk_00));
    DC_FlushRange(a->mUnk_61b8.mUnk_04, a->mUnk_61b8.mUnk_08);
    func_020c4bc4(a->mUnk_61b8.mUnk_04, 32, a->mUnk_61b8.mUnk_08);
    data_020f474c->mUnk_18 = c;
    func_02096610(&a->mUnk_61b8, 26, 16, (u32 *) a->pad_1238);
    func_02096608(&a->mUnk_61b8, 3, 4, 0);
    func_020965f8(&a->mUnk_61b8, 0, 0);
    func_020965e8(&a->mUnk_61b8, 0, 0);
    func_02096524(&a->mUnk_61b8);
    func_020965c8(&a->mUnk_61b8, func_02097f74(data_020f474c, 0x11, data_ov013_021075d4[b].mUnk_00));
    DC_FlushRange(a->mUnk_61b8.mUnk_04, a->mUnk_61b8.mUnk_08);
    func_020c4bc4(a->mUnk_61b8.mUnk_04, 0x9e0, a->mUnk_61b8.mUnk_08);
}

void func_ov013_020ffc40(ModeCommu *a, s32 b) {
    func_02096610(&a->mUnk_61b8, 26, 3, (u32 *) a->pad_1238);
    func_02096468(&a->mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&a->mUnk_61b8, 1, 2, 0);
    a->mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&a->mUnk_61b8, 0, 4);
    func_020965e8(&a->mUnk_61b8, 0, 0);
    func_02096524(&a->mUnk_61b8);
    func_02096594(&a->mUnk_61b8, func_02097f74(data_020f474c, 0x11, 0xd5003f));
    DC_FlushRange(a->mUnk_61b8.mUnk_04, a->mUnk_61b8.mUnk_08);
    func_020c4bc4(a->mUnk_61b8.mUnk_04, 32, a->mUnk_61b8.mUnk_08);
    func_02096610(&a->mUnk_61b8, 28, 6, (u32 *) a->pad_1238);
    func_020965f8(&a->mUnk_61b8, 0, 0);
    func_020965e8(&a->mUnk_61b8, 0, 0);
    func_02096608(&a->mUnk_61b8, 3, 4, 0);
    func_02096524(&a->mUnk_61b8);
    data_020f474c->mUnk_20 = (u32) a->mUnk_bc58 + 0x18;
    data_020f474c->mUnk_24 = (u32) func_ov015_0210a354(func_ov015_02108e24(b));
    func_020965c8(&a->mUnk_61b8, func_02097f74(data_020f474c, 0x11, 0xd50040));
    a->mUnk_61b8.mUnk_0b = 100;
    func_020965c8(&a->mUnk_61b8, (u16 *) ((u8 *) a->mUnk_bc58 + 0x18));
    func_020964f8(&a->mUnk_61b8);
    func_020965c8(&a->mUnk_61b8, func_02097f74(data_020f474c, 0x11, 0xd5004c));
    a->mUnk_61b8.mUnk_0b = 100;
    func_020965c8(&a->mUnk_61b8, func_ov015_0210a354(func_ov015_02108e24(b)));
    DC_FlushRange(a->mUnk_61b8.mUnk_04, a->mUnk_61b8.mUnk_08);
    func_020c4bc4(a->mUnk_61b8.mUnk_04, 0x9e0, a->mUnk_61b8.mUnk_08);
    func_02096610(&a->mUnk_61b8, 28, 4, (u32 *) a->pad_1238);
    func_020965f8(&a->mUnk_61b8, 0, 0);
    func_020965e8(&a->mUnk_61b8, 0, 0);
    func_02096524(&a->mUnk_61b8);
    func_020965c8(&a->mUnk_61b8, func_02097f74(data_020f474c, 0x11, 0xd50041));
    a->mUnk_61b8.mUnk_0b = 100;
    func_020965c8(&a->mUnk_61b8, (u16 *) &data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]] + 1);
    DC_FlushRange(a->mUnk_61b8.mUnk_04, a->mUnk_61b8.mUnk_08);
    func_020c4bc4(a->mUnk_61b8.mUnk_04, 0x1ee0, a->mUnk_61b8.mUnk_08);
}

void func_ov013_020ffaec(ModeCommu *a) {
    func_02096610(&a->mUnk_61b8, 26, 3, (u32 *) a->pad_1238);
    func_02096468(&a->mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&a->mUnk_61b8, 1, 2, 0);
    a->mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&a->mUnk_61b8, 0, 4);
    func_020965e8(&a->mUnk_61b8, 0, 0);
    func_02096524(&a->mUnk_61b8);
    func_02096594(&a->mUnk_61b8, func_02097f74(data_020f474c, 0x11, 0xd5004e));
    DC_FlushRange(a->mUnk_61b8.mUnk_04, a->mUnk_61b8.mUnk_08);
    func_020c4bc4(a->mUnk_61b8.mUnk_04, 32, a->mUnk_61b8.mUnk_08);
}

s32 func_ov013_020ffa98(ModeCommu *a, s32 b, s32 c) {
    s32 r = -1;
    s32 i;
    if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
        for (i = 0; i < 3; i++) {
            if (a->mUnk_b5d8[i] != 0 && func_0208fd3c(a->mUnk_b5d8[i], b, c)) {
                r = i;
            }
        }
    }
    return r;
}

s32 func_ov013_020ffa38(ModeCommu *a, s32 b, s32 c) {
    s32 r = -1;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
            if (func_0208fd3c(a->mUnk_b5e4[(a->mUnk_bd7c + i) % 5], b, c)) {
                r = i;
            }
        }
    }
    return r;
}
#pragma thumb off
#pragma thumb on
