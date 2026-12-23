#pragma once

#include "types.h"
#include "Character/character_script_remove.h"

class Character;

extern const u16 gToonTable[32];

const u16 *GetToonTable();

class ControlWait : public Control {
public:
    virtual void UpdateControl(Character *owner) {}
    virtual s32 GetMoveX() {
        return 0;
    }
    virtual s32 GetMoveY() {
        return 0;
    }
};

class ScriptControlWait : public Control {
public:
    virtual s32 GetScriptControlId() {
        return 0x8000;
    }
    virtual void UpdateControl(Character *owner) {}
    virtual s32 GetMoveX() {
        return 0;
    }
    virtual s32 GetMoveY() {
        return 0;
    }
};
