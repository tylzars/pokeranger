#include "main/code_02002e4c.h"
#include "main/code_02002e6c.h"

#pragma thumb on

void RemoveAllActionControls(CharacterMgr *manager) {
    Character *character = manager->mUsedHead;
    while (character != NULL) {
        RemoveActionControl(manager, character);
        character = character->mMgrNext;
    }
}
