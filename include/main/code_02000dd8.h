#pragma once

#include "types.h"
#include "main/code_020b2624.h"
#include "main/code_02000ec0.h"

namespace HSN {

class HeapExp : public HeapExpBase {
public:
    HeapExp(u32 *a, s32 b);
    virtual ~HeapExp();
    virtual s32 func_v9();
    virtual s32 func_v10();
    virtual s32 func_v11();
    virtual s32 func_v12();
    virtual u32 *func_v13(s32 a);
    virtual void func_v14(u32 *a);
    virtual void func_v15();
    virtual s32 func_v16();
    virtual s32 func_v17(u32 a);
    virtual s32 func_v18(u32 a);
    virtual s32 func_v19(u32 a);

    /* 24 */ Unk020b2624 mUnk_24;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
};

inline HeapExp::HeapExp(u32 *a, s32 b) : HeapExpBase(a, b) {
    func_020b2624(&mUnk_24, a, b);
    mUnk_2c = (s32) a;
    mUnk_30 = b;
}

} // namespace HSN
