#include "main/code_020028f4.h"
#include "main/code_02003260.h"
#include "main/code_020027b8.h"
#include "main/code_020a410c.h"
#include "main/code_020a5584.h"

#pragma thumb on

inline MapFgmHandle::MapFgmHandle() {
    mUnk_10 = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 0x7f;
}

ControlWalk::ControlWalk(Unk020067acB *a, s32 b) : ControlMove(a, b) {}
