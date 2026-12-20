#include "ov013/code_02100cc0.h"
#include "ov013/code_02100398.h"
#include "main/code_02096524.h"
#include "main/code_02096594.h"
#include "main/code_020965c8.h"
#include "main/code_02097f74.h"
#include "main/code_020b6714.h"
#include "main/code_02001afc.h"
#include "main/code_0208e8bc.h"
#include "code_020c5034.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02103cf8.h"
#include "main/code_0208fc40.h"
#include "main/code_0208eac8.h"
#include "main/code_02096610.h"
#include "ov013/code_020fa3a0_ov013.h"

void UnkStruct_021033d4::func_ov013_02101260() {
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

void UnkStruct_021033d4::func_ov013_02100f94() {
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

void func_ov013_02100cc0(UnkStruct_021033d4 *a) {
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
