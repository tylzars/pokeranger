#include "swi_runtime_support_4.h"

u8 GetCurrentCode(Unk020da588E *a) {
    return a->mUnk_00.mUnk_08 != 0 ? *a->mUnk_00.mUnk_08 & 0x1f : 0;
}
