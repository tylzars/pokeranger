#pragma once

#include "types.h"

class Character;
struct ScriptControlState;
struct CharacterMgr;

class Control {
public:
    virtual ~Control() {
        mInUse = 0;
    }
    virtual void UpdateControl(Character *a) = 0;
    virtual s32 GetMoveX() = 0;
    virtual s32 GetMoveY() = 0;
    virtual BOOL IsDone() {
        return TRUE;
    }
    virtual BOOL IsInUse() {
        return mInUse;
    }
    virtual s32 GetScriptControlId() {
        return 0;
    }
    virtual void SaveState(ScriptControlState *state) {}
    virtual void RestoreState(ScriptControlState *state) {}
    Control() {
        mInUse = 1;
    }

    /* 04 */ u8 mInUse;
};

struct ScriptMgr;

class Control;

void RemoveCharacterScript(CharacterMgr *manager, Character *character);

extern ScriptMgr *gScriptMgr;
