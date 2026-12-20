#include "ov013/code_02105ef4.h"
#include "main/code_02007048.h"
#include "main/code_020070c8.h"

void UnkStruct_0210570c::func_ov013_02105f08(u8 a) {
    mUnk_2c4 = a;
    func_02007048(this);
    func_020070c8(this, mUnk_2b4[a]);
}

void UnkStruct_0210570c::func_ov013_02105ef4(Unk02007048B *a) {
    mUnk_2b4[2] = a;
    mUnk_2c5 = 1;
}
