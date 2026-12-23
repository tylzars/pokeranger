#include "main/code_02002770.h"
#include "main/code_020027b8.h"
#include "main/code_0209b0fc.h"
#include "main/code_0209af3c.h"

#pragma thumb on

// Ids from 0x8000 pick a built-in control, lower ids start a script.
void SetCharacterScript(CharacterMgr *manager, Unk02003260A *character, s32 scriptId) {
    RemoveCharacterScript(manager, character);
    if (scriptId < CHARACTER_SCRIPT_FIRST_BUILTIN) {
        if (data_020f475c != NULL) {
            character->mUnk_474 = StartScriptThread(data_020f475c, scriptId, character, 0);
        }
    } else {
        character->mUnk_468 = CreateScriptControl(manager, scriptId);
    }
}
