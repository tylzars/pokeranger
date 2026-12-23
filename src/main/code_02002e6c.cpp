#include "main/code_02002e6c.h"

void RemoveActionControl(void *mgr, Unk02003260A *character) {
    if (character != NULL) {
        if (character->mControl != NULL) {
            character->mControl->~Control();
        }
        character->mControl = NULL;
    }
}
