#include "main/code_02007818.h"

void SetCharacterHandle(CharacterHandle *handle, Character *object) {
    handle->mCharacter = object;
    if (object != NULL) {
        handle->mSerial = object->CharacterHandleKey::mSerial;
    }
}

BOOL IsCharacterHandleValid(void *self) {
    CharacterHandle *handle = (CharacterHandle *) self;
    BOOL valid = FALSE;
    if (handle->mCharacter != NULL) {
        if (handle->mSerial == handle->mCharacter->CharacterHandleKey::mSerial) {
            valid = TRUE;
        }
    }
    return valid;
}
