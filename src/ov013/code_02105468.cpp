#include "ov013/code_02105468.h"
#include "ov013/code_02105420.h"
#include "main/code_02006e80.h"
#include "main/code_0208cca4.h"
#include "main/code_0208d6bc.h"
#include "main/code_0208fdcc.h"
#include "main/code_020020d4.h"
#include "main/code_020b7ac8.h"
#include "main/code_0206facc.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_02105b1c.h"
#include "ov013/code_020fa3a0_ov013.h"
#include "ov013/code_020fb840.h"

void func_ov013_021055fc(UnkStruct_02105784 *a, s32 b) {
    s32 i;
    for (i = 0; i < 2; i++) {
        a->func_ov013_02105500(b, i);
    }
}

void UnkStruct_02105784::func_ov013_02105500(s32 a, s32 b) {
    mUnk_16[b] = mUnk_14[b];
    mUnk_14[b] = a;
    switch (mUnk_14[b]) {
        case 0:
            func_ov013_02105618(b);
            mUnk_0c[b]->func_ov013_02105aac(mUnk_04[0]);
            mUnk_0c[b]->mUnk_305 = 0;
            break;
        case 1:
            func_ov013_02105618(b);
            mUnk_0c[b]->func_ov013_02105a88(0x200);
            mUnk_0c[b]->func_ov013_02105aac(mUnk_04[0]);
            mUnk_0c[b]->func_ov013_021059c8(0);
            break;
        case 2:
            mUnk_0c[b]->func_ov013_021059c8(0);
            break;
        case 3:
            mUnk_0c[b]->func_ov013_021059c8(1);
            break;
        case 4:
            mUnk_0c[b]->func_ov013_021059c8(2);
            break;
        case 5:
            mUnk_0c[b]->func_ov013_021059c8(3);
            break;
        case 6:
            mUnk_0c[b]->func_ov013_021059c8(4);
            break;
        case 7:
            if (b == 0) {
                mUnk_0c[b]->func_ov013_02105aac(mUnk_04[1]);
            }
            mUnk_0c[b]->func_ov013_021059c8(5);
            break;
        case 8:
            mUnk_0c[b]->func_ov013_02105a88(-0xe00);
            break;
        case 9:
            break;
    }
}

void UnkStruct_02105784::func_ov013_021054e4(s32 a) {
    s32 i;
    for (i = 0; i < 2; i++) {
        mUnk_0c[i]->func_ov013_021059c8(a);
    }
}

void UnkStruct_021073c4::func_v2() {
    func_0208db28((Unk0208fc40 *) this);
    if (*OFFSET_PTR(s32, this, 0x70) != 0) {
        *OFFSET_PTR(s32, this, 0x70) -= 1;
        if (*OFFSET_PTR(s32, this, 0x70) == 0) {
            func_0208fdcc((Unk0208fc40 *) this, 1);
        }
    }
}

void UnkStruct_021073c4::func_ov013_021054b0() {
    *OFFSET_PTR(s32, this, 0x70) = 10;
    func_0208fdcc((Unk0208fc40 *) this, 0);
}

UnkStruct_02105468::UnkStruct_02105468(s32 a) {
    s32 i;
    mUnk_14 = 0;
    mUnk_15 = 0;
    mUnk_16 = a;
    mUnk_17 = 0;
    mUnk_18 = 0;
    mUnk_19 = 0;
    mUnk_1a = 0;
    mUnk_1b = 0;
    *(void **) this = data_ov013_02107400;
    mUnk_1c = 0;
    for (i = 0; i < 4; i++) {
        mUnk_20[i] = 0;
    }
}
