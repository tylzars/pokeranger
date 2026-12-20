#include "ov013/code_020ffa38.h"
#include "ov013/code_02100398.h"
#include "ov015/code_02108400.h"
#include "ov015/code_0210a354.h"
#include "main/code_020964f8.h"
#include "main/code_02096524.h"
#include "main/code_02096594.h"
#include "main/code_020965c8.h"
#include "main/code_02097f74.h"
#include "main/code_020147d4.h"
#include "main/code_0208fcd0.h"
#include "main/code_02001af4.h"
#include "main/code_02001afc.h"
#include "main/code_02074ad4.h"
#include "code_020c4954.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02103cf8.h"
#include "main/code_02096610.h"
#include "ov013/code_020fa3a0_ov013.h"

#pragma thumb on

void func_ov013_021000f4(UnkStruct_021033d4 *a, s32 b) {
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

void func_ov013_020fff18(UnkStruct_021033d4 *a, s32 b, s32 c) {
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

void func_ov013_020ffc40(UnkStruct_021033d4 *a, s32 b) {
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

void func_ov013_020ffaec(UnkStruct_021033d4 *a) {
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

s32 func_ov013_020ffa98(UnkStruct_021033d4 *a, s32 b, s32 c) {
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

s32 func_ov013_020ffa38(UnkStruct_021033d4 *a, s32 b, s32 c) {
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
