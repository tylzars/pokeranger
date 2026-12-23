#include "main/code_020077c8.h"

Vec3 *GetCharacterHandlePosition(CharacterHandle *handle) {
    return handle->mCharacter->GetPosition();
}
