#pragma once

#include "types.h"
#include "ov001/code_020fa3a0_ov001.h"

class State0 : public ModeWarning::State {
public:
    State0();
    virtual ~State0();
    virtual s32 func_v2();

    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

class State1 : public ModeWarning::State {
public:
    State1();
    virtual ~State1();
    virtual s32 func_v2();

    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

class State2 : public ModeWarning::State {
public:
    State2();
    virtual ~State2();
    virtual s32 func_v2();

    /* 04 */ u32 mUnk_04;
};
