#pragma once

#include "types.h"
#include "main/code_0201f150.h"
#include "ov001/code_020fac00_ov001.h"

class ModeWarning : public Mode {
public:
    class State;

    ModeWarning();
    virtual ~ModeWarning();
    virtual FactoryBase *UpdateMode();
    virtual void DrawMode();

    /* 34 */ UnkStruct_020fb6cc *mUnk_34;
    /* 38 */ State *mCurrentState;
};

class ModeWarning::State {
public:
    virtual ~State() {}
    virtual s32 func_v2() = 0;
};

class State0 : public ModeWarning::State {
public:
    State0();
    virtual s32 func_v2();

    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

class State1 : public ModeWarning::State {
public:
    State1();
    virtual s32 func_v2();

    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

class State2 : public ModeWarning::State {
public:
    State2();
    virtual s32 func_v2();

    /* 04 */ u32 mUnk_04;
};
