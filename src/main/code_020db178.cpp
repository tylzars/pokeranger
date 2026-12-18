#include "main/code_020db178.h"
#include "main/code_020d580c.h"

#pragma thumb off
#pragma optimize_for_size off

UnkStruct_020db2ac::~UnkStruct_020db2ac() {}

s32 func_020db270(UnkStruct_020db2ac *a, UnkStruct_020db2ac *b) {
    if (a == b || func_020d580c(a->mUnk_04, b->mUnk_04) == 0) {
        return 1;
    }
    return 0;
}

UnkStruct_020db208::~UnkStruct_020db208() {}

UnkStruct_020db1c0::~UnkStruct_020db1c0() {}

UnkStruct_020db178::~UnkStruct_020db178() {}
