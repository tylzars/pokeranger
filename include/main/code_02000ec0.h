#pragma once

#include "types.h"
#include "main/code_02000d88.h"

s32 func_02000ec0();

namespace HSN {

class HeapExpBase : public HeapBase {
public:
    HeapExpBase(u32 *a, s32 b);
    virtual ~HeapExpBase();

    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u8 mUnk_22;
    /* 23 */ u8 mUnk_23;
};

inline HeapExpBase::HeapExpBase(u32 *a, s32 b) : HeapBase(a, b) {
    mUnk_20 = 4;
    mUnk_21 = 0;
    mUnk_22 = 1;
    mUnk_23 = 0;
}

} // namespace HSN
