#pragma once

#include "types.h"
#include "main/code_02002708.h"

class Character;

extern const u16 gToonTable[32];

const u16 *GetToonTable();

class ControlWait : public Control {
public:
    virtual void func_v2(Character *owner) {}
    virtual s32 func_v3() {
        return 0;
    }
    virtual s32 func_v4() {
        return 0;
    }
};

class ScriptControlWait : public Control {
public:
    virtual s32 GetScriptControlId() {
        return 0x8000;
    }
    virtual void func_v2(Character *owner) {}
    virtual s32 func_v3() {
        return 0;
    }
    virtual s32 func_v4() {
        return 0;
    }
};
