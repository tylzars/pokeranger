#include "main/code_0206445c.h"
#include "main/code_02064494.h"
#include "main/code_02064580.h"

#pragma thumb on

Unk0206450cB *func_02064478(Unk0206450cB *a, const void *b) {
    a->mUnk_00 = FindOrLoadDataFile(func_02064494(), (const char *) b);
    return a;
}

Unk0206450cB *func_0206445c(Unk0206450cB *ref, const void *size, s32 flags) {
    ref->mUnk_00 = CreateEmptyDataFile(func_02064494(), (u32) size, flags);
    return ref;
}

#pragma thumb off
