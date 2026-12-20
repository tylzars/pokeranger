#include "ov013/code_021004f0.h"
#include "ov013/code_02100398.h"
#include "ov015/code_02108400.h"
#include "ov015/code_0210a354.h"
#include "main/code_02096524.h"
#include "main/code_02096594.h"
#include "main/code_020965c8.h"
#include "main/code_02097f74.h"
#include "main/code_0201cf50.h"
#include "main/code_0202b680.h"
#include "main/code_02001afc.h"
#include "code_020c4954.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02103cf8.h"
#include "main/code_02096610.h"
#include "ov013/code_020fa3a0_ov013.h"

#pragma thumb on
void func_ov013_02100858(UnkStruct_021033d4 *a, u16 *b) {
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

void func_ov013_02100648(UnkStruct_021033d4 *a, s32 b) {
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

void func_ov013_021004f0(UnkStruct_021033d4 *a, u16 *b) {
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
