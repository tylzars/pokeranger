#pragma once

#include "types.h"

class CharacterHandleKey {
public:
    CharacterHandleKey();
    virtual ~CharacterHandleKey() {
        mSerial = 0;
    }

    /* 04 */ s32 mSerial;
};
