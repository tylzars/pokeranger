#pragma once

#include "types.h"
#include "ov001/code_020fa3a0_ov001.h"

struct Unk020fab80B {
    /* 00 */ u8 mUnk_00;
};

struct Unk020fab80 {
    void func_ov001_020fabd4(s32 b, Unk020fab80B c);
    void func_ov001_020fab80(s32 b);
    Unk020fab80 *func_ov001_020fab58();

    /* 00 */ void *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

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
