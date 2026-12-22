#include "main/code_0206f064.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_02096248.h"

#pragma thumb on

Unk0206f078::Unk0206f078(s32 a) {
    Unk02064824 *p;
    mUnk_00 = (Unk02064824B *) func_020b20e8(a & ~3);
    p = (Unk02064824 *) ::operator new(12);
    if (p != 0) {
        p = func_020649a8(p, mUnk_00, a);
    }
    mUnk_04 = p;
}

Unk0206f078::~Unk0206f078() {
    ::operator delete(mUnk_04);
    func_020b20b0(mUnk_00);
}
