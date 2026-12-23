#include "main/code_02007818.h"

void SetCharacterHandle(CharacterHandle *handle, Unk02003260A *object) {
    handle->mCharacter = object;
    if (object != NULL) {
        handle->mSerial = object->mUnk_04;
    }
}

BOOL IsCharacterHandleValid(void *self) {
    CharacterHandle *handle = (CharacterHandle *) self;
    BOOL valid = FALSE;
    if (handle->mCharacter != NULL) {
        if (handle->mSerial == handle->mCharacter->mUnk_04) {
            valid = TRUE;
        }
    }
    return valid;
}
