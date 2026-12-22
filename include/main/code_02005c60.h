#pragma once

#include "types.h"
#include "main/code_02002708.h"
#include "main/code_02045bc0.h"

struct Unk02003260A;

extern const u16 data_020dc6d4[32];
extern u8 data_020e45c4[];
extern u8 data_020e4768[];
extern u8 data_020e4780[];
extern u8 data_020e47a8[];

const u16 *func_02005c60();
Unk02003260A *func_02005d08(Unk02003260A *a);
s32 func_02005dbc();

class CharacterHandleKey {
public:
    CharacterHandleKey();
    virtual ~CharacterHandleKey();

    /* 04 */ s32 mUnk_04;
};

class UnkStruct_02003c88 : public Control {
public:
    virtual ~UnkStruct_02003c88();
    virtual void func_v2(Unk02003260A *a);
    virtual s32 func_v3();
    virtual s32 func_v4();
};

class TPTargetCharacter : public TPTarget {
public:
    TPTargetCharacter();
    virtual ~TPTargetCharacter();
    virtual void func_v2(s32 a);
    virtual s32 func_v3();

    /* 28 */ s32 mUnk_28;
};

class ControlWait : public Control {
public:
    virtual ~ControlWait();
    virtual void func_v2(Unk02003260A *a);
    virtual s32 func_v3();
    virtual s32 func_v4();
};

class ScriptControlWait : public Control {
public:
    virtual ~ScriptControlWait();
    virtual void func_v2(Unk02003260A *a);
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual s32 func_v7();
};
