#pragma once

#include "types.h"

struct Unk020f4584;
class UnkStruct_02064f60;

extern Unk020f4584 *data_020f4584;

typedef struct Unk020f4584 {
    Unk020f4584() {
        mUnk_00 = 0;
        data_020f4584 = this;
    }
    ~Unk020f4584();

    /* 00 */ UnkStruct_02064f60 *mUnk_00;
} Unk020f4584;
