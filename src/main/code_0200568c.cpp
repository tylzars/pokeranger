#include "main/code_0200568c.h"
#include "main/code_02002398.h"
#include "main/code_02002708.h"
#include "main/code_02006e80.h"
#include "main/code_02002e6c.h"
#include "main/code_02064440.h"
#include "main/code_0206be10.h"
#include "main/code_020b6480.h"
#include "main/code_02046e18.h"
#include "main/code_02005c60.h"

#pragma thumb on

inline UnkStruct_02005d5c::~UnkStruct_02005d5c() {
    mUnk_04 = 0;
}

inline UnkStruct_02005c68::~UnkStruct_02005c68() {}

inline Unk02007048::~Unk02007048() {
    func_020b6480(&mUnk_8c);
    func_020b6480((Unk02007558 *) &mUnk_3c);
}

UnkStruct_0200568c::~UnkStruct_0200568c() {
    if (UnkStruct_020e421c::mUnk_00) {
        func_0206be10((Unk020698d4 *) ((u8 *) UnkStruct_020e421c::mUnk_00 + 0x19b0), (s32) this);
    }
    func_02002e6c(data_020f1884, (Unk02003260A *) this);
    func_02002708(data_020f1884, (Unk02002708 *) this);
    func_020039e0(data_020f1884, (Unk02003260A *) this);
    func_02003a20(data_020f1884, (Unk02003260A *) this);
    func_02064440((Unk0206450cB *) &mUnk_45c);
}
