#include "main/code_02007818.h"

void SetCharacterHandle(Unk02003260G *handle, Unk02003260A *object) {
    handle->mUnk_00 = object;
    if (object != NULL) {
        handle->mUnk_04 = object->mUnk_04;
    }
}

BOOL IsCharacterHandleValid(void *self) {
    Unk02003260G *handle = (Unk02003260G *) self;
    BOOL valid = FALSE;
    if (handle->mUnk_00 != NULL) {
        if (handle->mUnk_04 == handle->mUnk_00->mUnk_04) {
            valid = TRUE;
        }
    }
    return valid;
}
