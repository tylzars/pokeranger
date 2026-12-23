#include "main/code_02005c60.h"
#include "main/code_02003260.h"
#include "main/code_02045bc0.h"
#include "main/code_0200568c.h"

#pragma thumb on

const u16 gToonTable[32] = {
    0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff,
    0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff,
    0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff,
};

inline Control::~Control() {
    mInUse = 0;
}

void Control::RestoreState(ScriptControlState *state) {}

void Control::SaveState(ScriptControlState *state) {}

s32 ControlClear::func_v4() {
    return 0;
}

s32 ControlClear::func_v3() {
    return 0;
}

void ControlClear::func_v2(Character *owner) {}

s32 GetCharacterClearObjDescs() {
    return 0;
}

s32 ScriptControlWait::func_v4() {
    return 0;
}

s32 ScriptControlWait::func_v3() {
    return 0;
}

void ScriptControlWait::func_v2(Character *owner) {}

s32 ScriptControlWait::GetScriptControlId() {
    return 0x8000;
}

s32 ControlWait::func_v4() {
    return 0;
}

s32 ControlWait::func_v3() {
    return 0;
}

void ControlWait::func_v2(Character *owner) {}

CharacterHandleKey::~CharacterHandleKey() {
    mSerial = 0;
}

BOOL TPTarget::TryTouch(s32 playerIndex, s32 mode) {
    return FALSE;
}

ControlClear::~ControlClear() {}

Character *DestructCharacterClear(Character *character) {
    *(void **) character = gCharacterClearVtable;
    *(const void **) &(Billboard &) *character = gCharacterClearBillboardVtable;
    *(const void **) &(CollCommon &) *character = gCharacterClearCollCommonVtable;
    *(const void **) &(TPTarget &) *character = gCharacterClearTPTargetVtable;
    DestructCharacter(character);
    return character;
}

ScriptControlWait::~ScriptControlWait() {}

ControlWait::~ControlWait() {}

TPTargetCharacter::~TPTargetCharacter() {}

const u16 *GetToonTable() {
    return gToonTable;
}
