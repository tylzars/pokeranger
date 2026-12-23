#pragma once

#include "types.h"
#include "main/code_02000f90.h"
#include "main/hsn.h"

#pragma push
#pragma thumb off

namespace HSN {

class HeapBase : public ObjLinkM<HeapBase> {
public:
    HeapBase() {}
    HeapBase(u32 *a, s32 b);
    virtual s32 func_v9() {
        return 0;
    }
    virtual s32 func_v10() {
        return -16;
    }
    virtual s32 func_v11() {
        return 0;
    }
    virtual s32 func_v12() {
        return 0;
    }
    virtual u32 *func_v13(s32 size) {
        return 0;
    }
    virtual void func_v14(u32 *block) {}
    virtual void func_v15() {}

    /* 10 */ Mgr mUnk_10;
};

} // namespace HSN

#pragma pop
