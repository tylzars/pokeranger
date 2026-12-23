#pragma once

#include "types.h"
#include "main/code_02002708.h"

class Character;

extern const u16 gToonTable[32];
extern u8 gCharacterClearVtable[];
extern u8 gCharacterClearBillboardVtable[];
extern u8 gCharacterClearCollCommonVtable[];
extern u8 gCharacterClearTPTargetVtable[];

const u16 *GetToonTable();
Character *DestructCharacterClear(Character *character);
s32 GetCharacterClearObjDescs();

class CharacterHandleKey {
public:
    CharacterHandleKey();
    virtual ~CharacterHandleKey();

    /* 04 */ s32 mSerial;
};

class ControlClear : public Control {
public:
    virtual ~ControlClear();
    virtual void func_v2(Character *owner);
    virtual s32 func_v3();
    virtual s32 func_v4();
};

class ControlWait : public Control {
public:
    virtual ~ControlWait();
    virtual void func_v2(Character *owner);
    virtual s32 func_v3();
    virtual s32 func_v4();
};

class ScriptControlWait : public Control {
public:
    virtual ~ScriptControlWait();
    virtual void func_v2(Character *owner);
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual s32 GetScriptControlId();
};
