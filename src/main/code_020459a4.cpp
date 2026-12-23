#include "main/code_020459a4.h"
#include "main/code_02047210.h"

#pragma thumb on

u32 GetRandomAnimAdvanceCount() {
    return RandomBelow(&data_020f44bc->mUnk_04, 0x200) >> 6;
}
