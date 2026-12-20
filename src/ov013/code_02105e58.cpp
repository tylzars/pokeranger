#include "ov013/code_02105e58.h"
#include "main/code_02007010.h"
#include "ov013/code_020fa3a0_ov013.h"

UnkStruct_02105e88::UnkStruct_02105e88() : mUnk_00(1), mUnk_2c8(0) {
    Vec3 v;
    v.z = 0;
    v.y = 0;
    v.x = 0;
    v.x = 0;
    v.y = 0xc00;
    v.z = 0x400;
    func_0200702c(this, &v);
    *OFFSET_PTR(u8, this, 0x2af) |= 1;
    func_0200702c(OFFSET_PTR(void, this, 0x2c8), &v);
    *OFFSET_PTR(u8, this, 0x577) |= 1;
}

void UnkStruct_02105e88::func_ov013_02105e70() {
    OFFSET_PTR(UnkStruct_0210600c, this, 0)->func_ov013_02105f6c();
    OFFSET_PTR(UnkStruct_0210600c, this, 0x2c8)->func_ov013_02105f6c();
}

void UnkStruct_02105e88::func_ov013_02105e58() {
    OFFSET_PTR(UnkStruct_0210600c, this, 0)->func_ov013_02105f34();
    OFFSET_PTR(UnkStruct_0210600c, this, 0x2c8)->func_ov013_02105f34();
}
