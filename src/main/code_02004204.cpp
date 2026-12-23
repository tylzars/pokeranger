#include "main/code_02004204.h"
#include "main/code_02003e88.h"
#include "main/code_02004238.h"
#include "main/code_02007bc4.h"

#pragma thumb on

void UnkStruct_02007bc4::func_02004204(s32 hidden) {
    if (hidden != 0) {
        mCharacterFlags |= 0x2000;
    } else {
        mCharacterFlags &= ~0x2000;
    }
    RefreshCharacterTouchable((Character *) this);
}
