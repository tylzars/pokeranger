#include "ov013/code_0210153c.h"
#include "ov013/code_02100398.h"
#include "main/code_02096524.h"
#include "main/code_020965c8.h"
#include "main/code_020b6714.h"
#include "main/code_02001afc.h"
#include "code_020c5034.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02103cf8.h"
#include "main/code_0208fc40.h"
#include "main/code_02096610.h"
#include "ov013/code_020fa3a0_ov013.h"

// non-matching: frame, pool, regs, order: the parameter at +0x6 in r6 vs str r1 to sp #8; the parameter at +0x8 at sp
// #8 vs sp #12; the pointer at +0x28 spilled to sp #16 vs held in r7; the register at +0x30: r7 vs r6
void UnkStruct_021033d4::func_ov013_0210153c(u32 a, u16 *b) {
    func_02096610(&mUnk_61b8, 19, 2, OFFSET_PTR(u32, this, 0x48b8) + a * 0x130);
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 2, 4, 1);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_020965c8(&mUnk_61b8, b);
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mUnk_04,
                  (a * 0x26 + 0x40) * 32 + mUnk_b5e4[a]->mUnk_20->mUnk_00->mUnk_00, mUnk_61b8.mUnk_08);
}
