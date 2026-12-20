#include "ov013/code_021016b4.h"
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

void UnkStruct_021033d4::func_ov013_021016b4(u32 a, u16 *b, s32 c) {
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
