#pragma once

#include "types.h"
#include "main/code_02003260G.h"
#include "main/code_020027b8.h"
#include "main/code_02002760.h"
#include "main/code_020065d0.h"
#include "main/code_02007818.h"

extern u8 data_020e48a8[];
class ControlTurn : public Control {
public:
    ControlTurn(s32 a, s32 b) : mUnk_08(0), mUnk_0c(0), mUnk_14(0), mUnk_18(b) {
        mUnk_1c = 1;
        mUnk_1d = 0;
        mUnk_1e = 0;
        mUnk_10 = a;
    }
    virtual ~ControlTurn() {}
    virtual void func_v2(s32 a);
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7(s32 a, s32 b);
    virtual void func_v8();
    virtual void func_v9();

    /* 05 */ u8 pad_05[0x3];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 mUnk_1d;
    /* 1e */ s16 mUnk_1e;
};

class ControlTurnChar : public ControlTurn {
public:
    ControlTurnChar(Unk02003260A *a, s32 b, u8 c) : ControlTurn(0, b) {
        mUnk_20.mUnk_00 = 0;
        mUnk_28 = c;
        func_02007830(&mUnk_20, a);
    }
    virtual ~ControlTurnChar() {}
    virtual void func_v2(s32 a);

    /* 20 */ Unk02003260G mUnk_20;
    /* 28 */ u8 mUnk_28;
};

class ControlWalk : public ControlMove {
public:
    ControlWalk();
    virtual ~ControlWalk() {}
    virtual void func_v2(s32 a);
    ControlWalk(Unk020067acB *a, s32 b);
};

class ControlWalkPoints : public ControlMove {
public:
    ControlWalkPoints(s32 a, s32 b, s32 c);
    virtual ~ControlWalkPoints() {}
    virtual void func_v2(s32 a);

    /* 5c */ s32 mUnk_5c;
    /* 60 */ s32 mUnk_60;
};

class ControlRun : public ControlMove {
public:
    ControlRun(Unk020067acB *a, s32 b, s32 c) : ControlMove(a, b), mUnk_5c(c) {}
    virtual ~ControlRun() {}
    virtual void func_v2(s32 a);

    /* 5c */ s32 mUnk_5c;
};

class ControlRunPoints : public ControlMove {
public:
    ControlRunPoints(s32 a, s32 b, s32 c, s32 d);
    virtual ~ControlRunPoints() {}
    virtual void func_v2(s32 a);

    /* 5c */ s32 mUnk_5c;
    /* 60 */ s32 mUnk_60;
    /* 64 */ s32 mUnk_64;
};

class ControlRunCurve : public ControlTurn {
public:
    ControlRunCurve(s32 a, s32 b, s32 c) : ControlTurn(a, 0x3244), mUnk_20(b), mUnk_24(c) {}
    virtual ~ControlRunCurve() {}
    virtual void func_v2(s32 a);

    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
};
