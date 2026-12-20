#include "ov013/code_02101a54.h"
#include "main/code_0208e160.h"
#include "main/code_020b20b0.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02103cf8.h"
#include "main/code_0208fc40.h"
#include "ov013/code_020fa3a0_ov013.h"

void UnkStruct_021033d4::func_ov013_02101b18() {
    s32 i;
    Unk0208fc40 *p;
    for (i = 0; i < 3; i++) {
        p = mUnk_b5d8[i];
        if (p != 0) {
            if (p != 0) {
                func_0208e19c(p);
                func_020b20cc(p);
            }
            mUnk_b5d8[i] = 0;
        }
    }
}

void UnkStruct_021033d4::func_ov013_02101adc() {
    s32 i;
    Unk0208fc40 *p;
    for (i = 0; i < 5; i++) {
        p = mUnk_b5e4[i];
        if (p != 0) {
            if (p != 0) {
                func_0208e19c(p);
                func_020b20cc(p);
            }
            mUnk_b5e4[i] = 0;
        }
    }
}

void UnkStruct_021033d4::func_ov013_02101a98() {
    Unk0208fc40 *p = mUnk_b5f8;
    if (p != 0) {
        if (p != 0) {
            func_0208e19c(p);
            func_020b20cc(p);
        }
        mUnk_b5f8 = 0;
    }
    if (mUnk_b5c0 != 0) {
        func_020b20b0(mUnk_b5c0);
        mUnk_b5c0 = 0;
    }
}

void UnkStruct_021033d4::func_ov013_02101a54() {
    Unk0208fc40 *p = mUnk_b5fc;
    if (p != 0) {
        if (p != 0) {
            func_0208e19c(p);
            func_020b20cc(p);
        }
        mUnk_b5fc = 0;
    }
    if (mUnk_b5c4 != 0) {
        func_020b20b0(mUnk_b5c4);
        mUnk_b5c4 = 0;
    }
}
