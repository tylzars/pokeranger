#include "main/code_02002e00.h"
#include "main/code_02003260.h"
#include "main/code_02005c60.h"

void SetWaitControl(void *mgr, Unk02003260A *character) {
    ControlWait *control;
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        control = new (gCharacterMgr) ControlWait;
        character->mControl = control;
        character->mCharacterFlags &= ~2;
    }
}
