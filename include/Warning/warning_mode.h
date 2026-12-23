#pragma once

#include "types.h"
#include "Mode/mode_bank.h"
#include "Mode/mode_mgr_classes.h"
#include "Warning/warning_title_anim.h"

class ModeWarning : public Mode {
public:
    class State;

    ModeWarning();
    virtual ~ModeWarning();
    virtual FactoryBase *UpdateMode();
    virtual void DrawMode();

    /* 34 */ WarningTitleAnim *mTitleAnim;
    /* 38 */ State *mCurrentState;
};

class ModeWarning::State {
public:
    virtual ~State() {}
    virtual BOOL Update() = 0;
};

class State0 : public ModeWarning::State {
public:
    State0();
    virtual BOOL Update();

    /* 04 */ u32 mShownFrames;
    /* 08 */ u32 mFadeOutFrames;
};

class State1 : public ModeWarning::State {
public:
    State1();
    virtual BOOL Update();

    /* 04 */ u32 mShownFrames;
    /* 08 */ u32 mFadeOutFrames;
};

class State2 : public ModeWarning::State {
public:
    State2();
    virtual BOOL Update();

    /* 04 */ u32 mShownFrames;
};
