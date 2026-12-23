#include "main/code_02002e00.h"
#include "main/code_02003260.h"
#include "main/code_02005c60.h"

void SetWaitControl(void *mgr, Character *character) {
    ControlWait *control;
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        control = new (gCharacterMgr) ControlWait;
        character->mControl = control;
        character->mCharacterFlags &= ~CHARACTER_FLAG_ALWAYS_UPDATE;
    }
}
