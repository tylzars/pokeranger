#include "main/code_02002e6c.h"

void RemoveActionControl(void *mgr, Character *character) {
    if (character != NULL) {
        if (character->mControl != NULL) {
            character->mControl->~Control();
        }
        character->mControl = NULL;
    }
}
