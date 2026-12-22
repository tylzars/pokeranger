#pragma once

#include "types.h"
#include "main/code_0201f150.h"
#include "ov001/code_020fac00_ov001.h"

class ModeWarning : public Mode {
public:
    class State;

    ModeWarning();
    virtual ~ModeWarning();
    virtual UnkStruct_0201e8d0B *func_v118();
    virtual void func_v119();

    /* 34 */ UnkStruct_020fb6cc *mUnk_34;
    /* 38 */ State *mUnk_38;
};

class ModeWarning::State {
public:
    virtual ~State() {}
    virtual s32 func_v2() = 0;
};
