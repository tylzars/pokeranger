#include "ov013/code_02105618.h"
#include "main/code_02007010.h"
#include "ov013/code_02105b1c.h"
#include "ov013/code_0210574c.h"
#include "ov013/code_020fa3a0_ov013.h"

void UnkStruct_02105784::func_ov013_02105618(s32 a) {
    Vec3 v;
    v.z = 0;
    v.y = 0;
    v.x = 0;
    if (a == 0) {
        v.x = -128;
        v.y = 0x1200;
        v.z = 0x200;
    } else {
        v.x = -128;
        v.y = 0x1200;
        v.z = 0x400;
    }
    func_0200702c(mUnk_0c[a], &v);
}
