#pragma once

#include "types.h"
#include "main/code_02002708.h"

struct Unk02003260A;

extern const u16 gToonTable[32];
extern u8 data_020e45c4[];
extern u8 data_020e4768[];
extern u8 data_020e4780[];
extern u8 data_020e47a8[];

const u16 *GetToonTable();
Unk02003260A *DestructCharacterClear(Unk02003260A *character);
s32 GetCharacterClearObjDescs();

class CharacterHandleKey {
public:
    CharacterHandleKey();
    virtual ~CharacterHandleKey();

    /* 04 */ s32 mSerial;
};

class UnkStruct_02003c88 : public Control {
public:
    virtual ~UnkStruct_02003c88();
    virtual void func_v2(Unk02003260A *a);
    virtual s32 func_v3();
    virtual s32 func_v4();
};

class ControlWait : public Control {
public:
    virtual ~ControlWait();
    virtual void func_v2(Unk02003260A *a);
    virtual s32 func_v3();
    virtual s32 func_v4();
};

class ScriptControlWait : public Control {
public:
    virtual ~ScriptControlWait();
    virtual void func_v2(Unk02003260A *a);
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual s32 GetScriptControlId();
};
