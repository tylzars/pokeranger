#include "main/code_020029a8.h"
#include "main/code_02005fe8.h"
#include "main/code_02002e00.h"
#include "main/code_02002e6c.h"
#include "main/code_02006e80.h"
#include "main/code_02007818.h"
#include "main/code_0209b2f0.h"
#include "main/code_020a5584.h"

#pragma thumb on

inline MapFgmHandle::MapFgmHandle() {
    mList = NULL;
    mPrevHandle = NULL;
    mNextHandle = NULL;
    mVolume = 0x7f;
}

void SetAllWaitControls(CharacterMgr *mgr, u32 flags) {
    Unk02003260A *characters = mgr->mCharacters;
    u32 i = 0;
    s32 skipKind4 = flags & WAIT_CONTROLS_SKIP_KIND4;
    s32 skipControlled = flags & WAIT_CONTROLS_SKIP_CONTROLLED;
    Unk02003260A *character;
    for (; i < mgr->mCharacterCount; i++) {
        character = &characters[i];
        if (character->mUnk_04 != 0) {
            if (skipKind4 != 0) {
                if (character->GetCharacterKind() == 4) {
                    continue;
                }
            }
            if (skipControlled != 0) {
                if (character->mControl != NULL) {
                    continue;
                }
            }
            SetWaitControl(mgr, character);
        }
    }
}

void SetTurnControl(CharacterMgr *mgr, Unk02003260A *character, s32 heading, s32 turnPerFrame) {
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        character->mControl = new (gCharacterMgr) ControlTurn(heading, turnPerFrame);
    }
}

void SetKeepTurnedControl(CharacterMgr *mgr, Unk02003260A *character, Unk02003260A *target, s32 turnPerFrame) {
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        character->mControl = new (gCharacterMgr) ControlTurnChar(target, turnPerFrame, 0);
    }
}

void SetTurnToCharacterControl(CharacterMgr *mgr, Unk02003260A *character, Unk02003260A *target, s32 turnPerFrame) {
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        character->mControl = new (gCharacterMgr) ControlTurnChar(target, turnPerFrame, 1);
    }
}

inline ControlWalk::ControlWalk(Unk020067acB *a, s32 b) : ControlMove(a, b) {}

void SetWalkControl(CharacterMgr *mgr, Unk02003260A *character, Vec3 *goal) {
    ControlMove *control;
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        control = new (gCharacterMgr) ControlWalk(goal, CONTROL_WALK_ARRIVE_DISTANCE);
        character->mControl = control;
    }
}

void SetWalkPointsControl(CharacterMgr *mgr, Unk02003260A *character, s32 firstPoint, s32 endPoint) {
    Control *control;
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        control = new (gCharacterMgr) ControlWalkPoints(firstPoint, endPoint, CONTROL_WALK_ARRIVE_DISTANCE);
        character->mControl = control;
    }
}

void SetRunControl(CharacterMgr *mgr, Unk02003260A *character, Vec3 *goal) {
    ControlRun *control;
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        control = new (gCharacterMgr) ControlRun(goal, CONTROL_RUN_ARRIVE_DISTANCE, 0);
        character->mControl = control;
    }
}

void SetRunSpeedControl(CharacterMgr *mgr, Unk02003260A *character, Vec3 *goal, s32 runSpeed) {
    ControlRun *control;
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        control = new (gCharacterMgr) ControlRun(goal, CONTROL_RUN_ARRIVE_DISTANCE, runSpeed);
        character->mControl = control;
    }
}

void SetRunPointsControl(CharacterMgr *mgr, Unk02003260A *character, s32 firstPoint, s32 endPoint) {
    Control *control;
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        control = new (gCharacterMgr) ControlRunPoints(firstPoint, endPoint, 0x1000, CONTROL_RUN_ARRIVE_DISTANCE);
        character->mControl = control;
    }
}

void SetRunCurveControl(CharacterMgr *mgr, Unk02003260A *character, s32 heading, s32 endHeading, s32 curveDelay) {
    if (character != NULL) {
        RemoveActionControl(mgr, character);
        character->mControl = new (gCharacterMgr) ControlRunCurve(heading, endHeading, curveDelay);
    }
}
