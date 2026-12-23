#pragma once

#include "types.h"
#include "main/code_02003260G.h"
#include "main/code_020027b8.h"
#include "main/code_02002708.h"
#include "main/code_02007818.h"

// How close to its point a walking or running control has to get
#define CONTROL_WALK_ARRIVE_DISTANCE 0x100
#define CONTROL_RUN_ARRIVE_DISTANCE 0x200
struct Unk02003260A;
struct Unk020067acC;
class Character;

struct Unk020065d0C {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 mUnk_03;
};

struct Unk020065d0B {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 mUnk_03;
    /* 04 */ u8 mUnk_04;
};

struct Unk020065d0A {
    /* 00 */ Unk020065d0C *mUnk_00;
    /* 04 */ Unk020065d0B *mUnk_04;
};

void func_02006c08(Character *a);

class ControlMove : public Control {
public:
    ControlMove();
    virtual ~ControlMove();
    virtual void func_v2(Unk02003260A *a);
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual s32 func_v5();
    void func_0200673c(Unk02003260A *a);
    ControlMove(s32 a, s32 b) : mUnk_08(0), mUnk_0c(0), mUnk_10(b), mUnk_14(0), mUnk_24() {
        mUnk_44 = 0;
        mUnk_48.mCharacter = 0;
        mUnk_50 = 0;
        mUnk_51 = 0;
        mUnk_52 = 0;
        mUnk_53 = 0;
    }
    ControlMove(Unk020067acB *a, s32 b) : mUnk_08(0), mUnk_0c(0), mUnk_10(b), mUnk_14(0), mUnk_18(*a), mUnk_24() {
        mUnk_44 = 0;
        mUnk_48.mCharacter = 0;
        mUnk_50 = 0;
        mUnk_51 = 0;
        mUnk_52 = 0;
        mUnk_53 = 0;
    }

    /* 05 */ u8 pad_05[0x3];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ Unk020067acB mUnk_18;
    /* 24 */ MapFgmHandle mUnk_24;
    /* 44 */ s32 mUnk_44;
    /* 48 */ CharacterHandle mUnk_48;
    /* 50 */ u8 mUnk_50;
    /* 51 */ u8 mUnk_51;
    /* 52 */ u8 mUnk_52;
    /* 53 */ u8 mUnk_53;
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
};

class ControlTurn : public Control {
public:
    ControlTurn(s32 a, s32 b) : mUnk_08(0), mUnk_0c(0), mUnk_14(0), mUnk_18(b) {
        mUnk_1c = 1;
        mUnk_1d = 0;
        mUnk_1e = 0;
        mUnk_10 = a;
    }
    virtual ~ControlTurn() {}
    virtual void func_v2(Unk02003260A *a);
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual s32 func_v5();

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
        mUnk_20.mCharacter = 0;
        mUnk_28 = c;
        SetCharacterHandle(&mUnk_20, a);
    }
    virtual ~ControlTurnChar() {}
    virtual void func_v2(Unk02003260A *a);

    /* 20 */ CharacterHandle mUnk_20;
    /* 28 */ u8 mUnk_28;
};

class ControlWalk : public ControlMove {
public:
    ControlWalk();
    virtual ~ControlWalk() {}
    virtual void func_v2(Unk02003260A *a);
    ControlWalk(Unk020067acB *a, s32 b);
};

class ControlWalkPoints : public ControlMove {
public:
    ControlWalkPoints(s32 a, s32 b, s32 c);
    virtual ~ControlWalkPoints() {}
    virtual void func_v2(Unk02003260A *a);

    /* 5c */ s32 mUnk_5c;
    /* 60 */ s32 mUnk_60;
};

class ControlRun : public ControlMove {
public:
    ControlRun(Unk020067acB *a, s32 b, s32 c) : ControlMove(a, b), mUnk_5c(c) {}
    virtual ~ControlRun() {}
    virtual void func_v2(Unk02003260A *a);

    /* 5c */ s32 mUnk_5c;
};

class ControlRunPoints : public ControlMove {
public:
    ControlRunPoints(s32 a, s32 b, s32 c, s32 d);
    virtual ~ControlRunPoints() {}
    virtual void func_v2(Unk02003260A *a);

    /* 5c */ s32 mUnk_5c;
    /* 60 */ s32 mUnk_60;
    /* 64 */ s32 mUnk_64;
};

class ControlRunCurve : public ControlTurn {
public:
    ControlRunCurve(s32 a, s32 b, s32 c) : ControlTurn(a, 0x3244), mUnk_20(b), mUnk_24(c) {}
    virtual ~ControlRunCurve() {}
    virtual void func_v2(Unk02003260A *a);

    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
};
