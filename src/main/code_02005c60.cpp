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

void Control::func_v9(Unk020067acC *a) {}

void Control::func_v8(Unk020067acC *a) {}

s32 UnkStruct_02003c88::func_v4() {
    return 0;
}

s32 UnkStruct_02003c88::func_v3() {
    return 0;
}

void UnkStruct_02003c88::func_v2(Unk02003260A *a) {}

s32 GetCharacterClearObjDescs() {
    return 0;
}

s32 ScriptControlWait::func_v4() {
    return 0;
}

s32 ScriptControlWait::func_v3() {
    return 0;
}

void ScriptControlWait::func_v2(Unk02003260A *a) {}

s32 ScriptControlWait::GetScriptControlId() {
    return 0x8000;
}

s32 ControlWait::func_v4() {
    return 0;
}

s32 ControlWait::func_v3() {
    return 0;
}

void ControlWait::func_v2(Unk02003260A *a) {}

CharacterHandleKey::~CharacterHandleKey() {
    mSerial = 0;
}

s32 TPTarget::TryTouch(s32 a, s32 b) {
    return 0;
}

UnkStruct_02003c88::~UnkStruct_02003c88() {}

Unk02003260A *DestructCharacterClear(Unk02003260A *character) {
    *(void **) character = data_020e45c4;
    character->mUnk_08 = (u32) data_020e4768;
    character->mCollCommon = (u32) data_020e4780;
    character->mUnk_344 = (u32) data_020e47a8;
    func_0200568c(character);
    return character;
}

ScriptControlWait::~ScriptControlWait() {}

ControlWait::~ControlWait() {}

TPTargetCharacter::~TPTargetCharacter() {}

const u16 *GetToonTable() {
    return gToonTable;
}
