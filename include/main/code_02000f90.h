#pragma once

#include "types.h"
#include "main/code_020b2c1c.h"
#include "main/code_02003260.h"

struct Unk02000b88B;

struct Unk020b0e6cB {
    /* 00 */ void *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

namespace HSN {
class Initialize;
}
extern HSN::Initialize *data_020f1868;

class Unk02000f90A {
public:
    Unk02000f90A() {
        data_020f1868 = (HSN::Initialize *) this;
    }
};

namespace HSN {

class Initialize : public Unk02000f90A {
public:
    Initialize();
    Initialize(Unk02000b88B *a);
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    virtual ~Initialize();
    virtual void func_02000fe0();
    void func_020b0d20();

    /* 04 */ Unk020b0e6cB mUnk_04[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ Unk020f4fd8 mUnk_24;
    /* 34 */ s32 mUnk_34;
};

} // namespace HSN
