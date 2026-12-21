#pragma once

#include "types.h"

struct Unk020f4584;
class CollCommon;

extern Unk020f4584 *data_020f4584;

typedef struct Unk020f4584 {
    Unk020f4584() {
        mUnk_00 = 0;
        data_020f4584 = this;
    }
    ~Unk020f4584();

    /* 00 */ CollCommon *mUnk_00;
} Unk020f4584;
