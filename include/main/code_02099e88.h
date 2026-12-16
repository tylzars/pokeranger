#pragma once

#include "types.h"

class UnkStruct_02099e88 {
public:
    virtual ~UnkStruct_02099e88();

    /* 0x04 */ u8 pad_04[0x48];
    /* 0x4c */ UnkStruct_02099e88 *mUnk_4c;
};

void func_02099e88(void *a, UnkStruct_02099e88 *b);
