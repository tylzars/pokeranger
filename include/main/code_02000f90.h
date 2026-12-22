#pragma once

#include "types.h"
#include "main/code_020b2c1c.h"
#include "main/code_02003260.h"
#include "main/hsn.h"
#include "code_020c6950.h"

struct Unk02000b88B;

struct Unk020b0e6cB {
    /* 00 */ void *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ OSArenaId mUnk_08;
};

namespace HSN {
class Initialize;
}
extern HSN::Initialize *data_020f1868;
extern s32 *data_020f186c;
extern Unk020b0e6cB *data_020f1870;

namespace HSN {

template <> class Singleton<Initialize> {
public:
    Singleton() {
        data_020f1868 = (Initialize *) this;
    }
};

class Initialize : public Singleton<Initialize> {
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
    /* 24 */ CardBackup mUnk_24;
    /* 34 */ s32 mUnk_34;
};

} // namespace HSN
