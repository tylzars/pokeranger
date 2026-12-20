#include "ov013/code_021009ac.h"
#include "ov013/code_02100398.h"
#include "main/code_02096524.h"
#include "main/code_02096594.h"
#include "main/code_020965c8.h"
#include "main/code_0201cf50.h"
#include "main/code_0202b680.h"
#include "main/code_02001afc.h"
#include "code_020c4954.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02103cf8.h"
#include "main/code_02096610.h"
#include "ov013/code_020fa3a0_ov013.h"

void UnkStruct_021033d4::func_ov013_021009ac(u16 *a) {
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
