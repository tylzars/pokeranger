#include "main/code_02044ab4.h"
#include "main/code_02047210.h"

#pragma thumb on

u32 MapRandomBelow(s32 bound) {
    return RandomBelow(&data_020f44bc->mUnk_04, bound);
}
