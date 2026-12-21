#pragma once

#include "types.h"

class Control {
public:
    virtual ~Control();
    Control() {
        mUnk_04 = 1;
    }

    /* 04 */ u8 mUnk_04;
};
