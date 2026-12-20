#include "ov013/code_020ff9e4.h"
#include "main/code_02001af4.h"
#include "main/code_02074ad4.h"
#include "main/code_0208fcd0.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_020fa3a0_ov013.h"

s32 UnkStruct_021033d4::func_ov013_020ff9e4(s32 a, s32 b) {
    if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
        if (func_0208fd3c(mUnk_b600, a, b)) {
            return 1;
        }
    }
    if (func_02001af4(&data_020f1878->mUnk_1c) & 2) {
        return 1;
    }
    return 0;
}
