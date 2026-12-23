#include "main/code_02002770.h"
#include "main/code_020027b8.h"
#include "main/code_0209b0fc.h"
#include "main/code_0209af3c.h"

#pragma thumb on

// Ids from 0x8000 pick a built-in control, lower ids start a script.
void SetCharacterScript(CharacterMgr *manager, Character *character, s32 scriptId) {
    RemoveCharacterScript(manager, character);
    if (scriptId < CHARACTER_SCRIPT_FIRST_BUILTIN) {
        if (gScriptMgr != NULL) {
            character->mScriptThread = StartScriptThread(gScriptMgr, scriptId, character, 0);
        }
    } else {
        character->mScriptControl = CreateScriptControl(manager, scriptId);
    }
}
