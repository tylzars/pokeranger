#include "main/code_020027b8.h"
#include "main/code_02003260.h"
#include "main/code_02005c60.h"
#include "main/code_02006e80.h"
#include "main/code_02007818.h"
#include "main/code_02058828.h"
#include "main/code_0200298c.h"
#include "main/code_0209b2f0.h"
#include "main/code_020a5584.h"
#include "main/code_02002770.h"

#pragma thumb on

inline MapFgmHandle::~MapFgmHandle() {
    RemoveMapFgmHandleFromList(this);
}

inline MapFgmHandle::MapFgmHandle() {
    mList = NULL;
    mPrevHandle = NULL;
    mNextHandle = NULL;
    mVolume = 0x7f;
}

inline void *ScriptControlRandomWalk::operator new(unsigned long size) {
    return FindFreeControl(gCharacterMgr);
}

inline ScriptControlRandomWalk::ScriptControlRandomWalk(Vec3 *targetPosition)
    : ControlWalk(targetPosition, CONTROL_WALK_ARRIVE_DISTANCE) {
    mHomePending = 1;
    mDone = 1;
}

inline ControlWalk::ControlWalk(Vec3 *a, s32 b) : ControlMove(a, b) {}

Control *CreateScriptControl(CharacterMgr *characterMgr, s32 scriptId) {
    ScriptControlRandomWalk *walk;
    Vec3 zero;
    if (scriptId == CHARACTER_SCRIPT_WAIT) {
        return new (gCharacterMgr) ScriptControlWait;
    } else if (scriptId == CHARACTER_SCRIPT_RANDOM_DIR) {
        return new (gCharacterMgr) ScriptControlRandomDir;
    } else if (scriptId == CHARACTER_SCRIPT_LOOK_PLAYER) {
        return new (gCharacterMgr) ScriptControlLookPlayer;
    } else if (scriptId == CHARACTER_SCRIPT_RANDOM_WALK) {
        walk = new ScriptControlRandomWalk((ClearVec3Words(&zero), &zero));
        return walk;
    }
    return NULL;
}
