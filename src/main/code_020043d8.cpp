#include "main/code_020043d8.h"

BOOL Character::IsInView() {
    if ((mCharacterFlags & CHARACTER_FLAG_OUT_OF_VIEW) == 0) {
        return TRUE;
    }
    return FALSE;
}
