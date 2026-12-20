#include "ov013/code_02100b00.h"
#include "ov013/code_02100398.h"
#include "main/code_02096524.h"
#include "main/code_020965c8.h"
#include "main/code_020b6714.h"
#include "main/code_02001afc.h"
#include "code_020c833c.h"
#include "code_020c4fd4.h"
#include "code_020c4954.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02103cf8.h"
#include "main/code_02096610.h"
#include "ov013/code_020fa3a0_ov013.h"

#pragma thumb on
void func_ov013_02100b00(UnkStruct_021033d4 *a, u16 *b) {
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
