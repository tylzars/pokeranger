#include "main/code_02004204.h"
#include "main/code_02004000.h"
#include "main/code_02004238.h"
#include "main/code_02007bc4.h"

#pragma thumb on

void func_02004204(UnkStruct_02007bc4 *a, s32 b) {
    if (b != 0) {
        a->mUnk_418 |= 0x2000;
    } else {
        a->mUnk_418 &= ~0x2000;
    }
    func_02004238((UnkStruct_0200568c *) a);
}
