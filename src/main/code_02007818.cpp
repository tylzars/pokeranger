#include "main/code_02007818.h"

void func_02007830(Unk02003260G *handle, Unk02003260A *object) {
    handle->mUnk_00 = object;
    if (object != NULL) {
        handle->mUnk_04 = object->mUnk_04;
    }
}

s32 func_02007818(void *a) {
    Unk02003260G *x = (Unk02003260G *) a;
    BOOL r = FALSE;
    if (x->mUnk_00 != NULL) {
        if (x->mUnk_04 == x->mUnk_00->mUnk_04) {
            r = TRUE;
        }
    }
    return r;
}
