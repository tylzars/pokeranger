#include "main/code_02004204.h"
#include "main/code_02003e88.h"
#include "main/code_02004238.h"
#include "main/code_02007bc4.h"

#pragma thumb on

void UnkStruct_02007bc4::func_02004204(s32 b) {
    if (b != 0) {
        mUnk_418 |= 0x2000;
    } else {
        mUnk_418 &= ~0x2000;
    }
    func_02004238((Character *) this);
}
