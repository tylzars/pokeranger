#include "main/code_020043d8.h"

BOOL Character::IsInView() {
    if ((mCharacterFlags & 0x2000000) == 0) {
        return TRUE;
    }
    return FALSE;
}
