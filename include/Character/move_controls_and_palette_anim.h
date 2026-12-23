#pragma once

#include "types.h"
#include "Character/character_handle_struct.h"
#include "Character/script_control_create.h"
#include "Character/character_script_remove.h"
#include "Character/character_handle.h"
#include "Character/outline_and_character_defaults.h"

// PaletteAnimCommand::mCode
#define PALETTE_ANIM_OP_NOP 0
#define PALETTE_ANIM_OP_WAIT 1
#define PALETTE_ANIM_OP_LOOP_START 2
#define PALETTE_ANIM_OP_LOOP_END 3
#define PALETTE_ANIM_OP_JUMP 4
#define PALETTE_ANIM_OP_SET_ROW 5
#define PALETTE_ANIM_OP_END 6
// How close to its point a walking or running control has to get
#define CONTROL_WALK_ARRIVE_DISTANCE 0x100
#define CONTROL_RUN_ARRIVE_DISTANCE 0x200
class Character;
struct ScriptControlState;

struct PaletteAnimCommand {
    /* 00 */ u8 mCode;
    /* 01 */ u8 mValue;
    /* 02 */ u8 mSourceRow;
    /* 03 */ u8 mUnk_03;
};

// PaletteAnimPlayer::mFlags
#define PALETTE_ANIM_PAUSED 1
#define PALETTE_ANIM_REPEAT 2
#define PALETTE_ANIM_DONE 4
#define PALETTE_ANIM_JUMPED 8
#define PALETTE_ANIM_IN_LOOP 0x10
struct PaletteAnimPlayer {
    /* 00 */ u8 mCommandPos;
    /* 01 */ u8 mWaitTimer;
    /* 02 */ u8 mLoopRemaining;
    /* 03 */ u8 mLoopStartPos;
    /* 04 */ u8 mFlags;
};

struct PaletteAnim {
    /* 00 */ PaletteAnimCommand *mCommands;
    /* 04 */ PaletteAnimPlayer *mPlayer;
};

void AdvancePaletteAnim(Character *character);

class ControlTurn : public Control {
public:
    ControlTurn(s32 a, s32 b) : mMoveX(0), mMoveY(0), mHeading(0), mTurnPerFrame(b) {
        mStartPending = 1;
        mDone = 0;
        mAtTargetFrames = 0;
        mTargetHeading = a;
    }
    virtual ~ControlTurn() {}
    virtual void UpdateControl(Character *owner);
    virtual s32 GetMoveX();
    virtual s32 GetMoveY();
    virtual BOOL IsDone();

    /* 05 */ u8 pad_05[0x3];
    /* 08 */ s32 mMoveX;
    /* 0c */ s32 mMoveY;
    /* 10 */ s32 mTargetHeading;
    /* 14 */ s32 mHeading;
    /* 18 */ s32 mTurnPerFrame;
    /* 1c */ u8 mStartPending;
    /* 1d */ u8 mDone;
    /* 1e */ s16 mAtTargetFrames;
};

class ControlTurnChar : public ControlTurn {
public:
    ControlTurnChar(Character *a, s32 b, u8 c) : ControlTurn(0, b) {
        mTargetHandle.mCharacter = 0;
        mTurnsOnce = c;
        SetCharacterHandle(&mTargetHandle, a);
    }
    virtual ~ControlTurnChar() {}
    virtual void UpdateControl(Character *owner);

    /* 20 */ CharacterHandle mTargetHandle;
    /* 28 */ u8 mTurnsOnce;
};

class ControlMove : public Control {
public:
    ControlMove();
    virtual ~ControlMove();
    virtual void UpdateControl(Character *owner);
    virtual s32 GetMoveX();
    virtual s32 GetMoveY();
    virtual BOOL IsDone();
    void PlayMoveFgm(Character *character);
    ControlMove(s32 a, s32 b) : mMoveX(0), mMoveY(0), mArriveDistance(b), mMoveFrames(0), mFgmHandle() {
        mPrevCommandPos = 0;
        mOwnerHandle.mCharacter = 0;
        mDone = 0;
        mSavedProbeDisabled = 0;
        mProbeFrames = 0;
        mDistanceCount = 0;
    }
    ControlMove(Vec3 *a, s32 b)
        : mMoveX(0), mMoveY(0), mArriveDistance(b), mMoveFrames(0), mTargetPosition(*a), mFgmHandle() {
        mPrevCommandPos = 0;
        mOwnerHandle.mCharacter = 0;
        mDone = 0;
        mSavedProbeDisabled = 0;
        mProbeFrames = 0;
        mDistanceCount = 0;
    }

    /* 05 */ u8 pad_05[0x3];
    /* 08 */ s32 mMoveX;
    /* 0c */ s32 mMoveY;
    /* 10 */ s32 mArriveDistance;
    /* 14 */ u32 mMoveFrames;
    /* 18 */ Vec3 mTargetPosition;
    /* 24 */ MapFgmHandle mFgmHandle;
    /* 44 */ s32 mPrevCommandPos;
    /* 48 */ CharacterHandle mOwnerHandle;
    /* 50 */ u8 mDone;
    /* 51 */ u8 mSavedProbeDisabled;
    /* 52 */ u8 mProbeFrames;
    /* 53 */ u8 mDistanceCount;
    /* 54 */ s32 mPrevDistance[2];
};

class ControlWalk : public ControlMove {
public:
    ControlWalk();
    virtual ~ControlWalk() {}
    virtual void UpdateControl(Character *owner);
    ControlWalk(Vec3 *a, s32 b);
};

class ControlWalkPoints : public ControlMove {
public:
    ControlWalkPoints(s32 pointIndex, s32 endPointIndex, s32 arriveDistance);
    virtual ~ControlWalkPoints() {}
    virtual void UpdateControl(Character *owner);

    /* 5c */ s32 mPointIndex;
    /* 60 */ s32 mEndPointIndex;
};

class ControlRun : public ControlMove {
public:
    ControlRun(Vec3 *a, s32 b, s32 c) : ControlMove(a, b), mRunSpeed(c) {}
    virtual ~ControlRun() {}
    virtual void UpdateControl(Character *owner);

    /* 5c */ s32 mRunSpeed;
};

class ControlRunPoints : public ControlMove {
public:
    ControlRunPoints(s32 pointIndex, s32 endPointIndex, s32 runSpeed, s32 arriveDistance);
    virtual ~ControlRunPoints() {}
    virtual void UpdateControl(Character *owner);

    /* 5c */ s32 mRunSpeed;
    /* 60 */ s32 mPointIndex;
    /* 64 */ s32 mEndPointIndex;
};

class ControlRunCurve : public ControlTurn {
public:
    ControlRunCurve(s32 a, s32 b, s32 c) : ControlTurn(a, RADIANS_HALF_TURN), mEndHeading(b), mCurveDelayTimer(c) {}
    virtual ~ControlRunCurve() {}
    virtual void UpdateControl(Character *owner);

    /* 20 */ s32 mEndHeading;
    /* 24 */ s32 mCurveDelayTimer;
};
