#include "main/code_02002e6c.h"

void RemoveActionControl(void *mgr, Unk02003260A *character) {
    if (character != NULL) {
        if (character->mUnk_464 != NULL) {
            character->mUnk_464->~Control();
        }
        character->mUnk_464 = NULL;
    }
}
