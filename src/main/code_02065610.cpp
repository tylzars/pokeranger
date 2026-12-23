#include "main/code_02065610.h"

#pragma thumb off

void func_02065610(Unk0206549c *area, UnkStruct_02007bc4 *target) {
    Unk02003260A *owner = IsCharacterHandleValid(&area->mUnk_2c) ? area->mUnk_2c.mUnk_00 : NULL;
    if (owner != NULL) {
        ((UnkStruct_02007bc4 *) owner)->vfunc_150(area, target);
    }
}
