#include "ov013/code_02105d88.h"
#include "ov013/code_02105ef4.h"
#include "main/code_020021e8.h"
#include "main/code_02007010.h"
#include "ov013/code_02105e58.h"
#include "ov013/code_020fa3a0_ov013.h"

void UnkStruct_02105e88::func_ov013_02105e08(s32 a) {
    if (a == 0) {
        OFFSET_PTR(UnkStruct_0210600c, this, 0)->func_ov013_02105ef4((Unk02007048B *) 0xfffffc00);
        OFFSET_PTR(UnkStruct_0210600c, this, 0x2c8)->func_ov013_02105ef4((Unk02007048B *) 0xfffffc00);
    } else {
        Vec3 v;
        v.z = 0;
        v.y = 0;
        v.x = 0;
        v.x = 0;
        v.y = 0xfffffc00;
        v.z = 0x400;
        func_0200702c(this, &v);
        func_0200702c(OFFSET_PTR(void, this, 0x2c8), &v);
    }
}

void UnkStruct_02105e88::func_ov013_02105de4(s32 a) {
    *OFFSET_PTR(u8, this, 0x577) &= ~1;
    OFFSET_PTR(UnkStruct_0210600c, this, 0x2c8)->func_ov013_02105f08(a);
}

void UnkStruct_0210600c::func_ov013_02105d88(s32 a, s32 b) {
    mUnk_2a0.mUnk_0f &= ~1;
    if (a == 1) {
        func_020021e8(&mUnk_2a0, (u32) mUnk_30, 0);
        func_ov013_02105f08(a);
        return;
    }
    if (a != mUnk_2c4) {
        func_ov013_02105f08(a);
    }
    func_020021e8(&mUnk_2a0, (u32) mUnk_30, b);
}
