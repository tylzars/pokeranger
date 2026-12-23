#pragma once

#include "types.h"
#include "code_020bc990.h"

namespace HSN {

class FgmHandle {
public:
    FgmHandle();
    virtual ~FgmHandle();
    virtual s32 func_v2(s32 a, ...);
    virtual s32 func_v3(s32 a, ...);
    virtual void func_v4(s32 a, ...);
    virtual s32 func_v5(s32 a, ...);
    virtual s32 func_v6(...);
    virtual s32 func_v7(s32 a);
    virtual void func_v8(s32 a, ...);
    virtual void func_v9(s32 a, ...);
    virtual void func_v10(s32 a, ...);

    /* 04 */ u32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ NNSSndSeqPlayer *mUnk_0c;
};

} // namespace HSN
