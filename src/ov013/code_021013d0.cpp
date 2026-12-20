#include "ov013/code_021013d0.h"
#include "ov013/code_02100398.h"
#include "main/code_02096524.h"
#include "main/code_02096594.h"
#include "main/code_02097f74.h"
#include "main/code_020b6714.h"
#include "main/code_02001afc.h"
#include "code_020c5034.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02103cf8.h"
#include "main/code_0208fc40.h"
#include "main/code_02096610.h"
#include "ov013/code_020fa3a0_ov013.h"

void UnkStruct_021033d4::func_ov013_021013d0(u32 a) {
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
