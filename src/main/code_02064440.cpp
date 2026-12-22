#include "main/code_02064440.h"
#include "main/code_02064494.h"

#pragma thumb on

Unk0206450cB *func_02064440(Unk0206450cB *a) {
    Unk0206450c *b = a->mUnk_00;
    if (b != NULL) {
        ReleaseCachedDataFile(func_02064494(), b);
    }
    return a;
}
