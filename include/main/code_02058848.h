#pragma once

#include "types.h"
#include "main/code_020027b8.h"

class MapFgmHandle;

struct Unk02058848A {
    /* 00 */ MapFgmHandle *mUnk_00;
    /* 04 */ s32 mUnk_04;
};

int func_02058848(Unk02058848A *a, MapFgmHandle *b);
