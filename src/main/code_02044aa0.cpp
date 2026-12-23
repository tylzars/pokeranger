#include "main/code_02044aa0.h"
#include "main/code_020b2bb8.h"
#include "main/code_02047210.h"

#pragma thumb on

s32 MapRandomSigned(s32 limit) {
    return RandomSigned(&data_020f44bc->mUnk_04, limit);
}
