#pragma once

#include "types.h"

#include "ov009/code_020fa3a0_ov009.h"
#include "main/code_02097f4c.h"
#include "main/code_02088c34.h"
#include "main/code_0207208c.h"
#include "main/code_0201f150.h"

s32 func_ov009_020facec();

struct Unk020fb044B {
    /* 00 */ u32 pad_00[0x983];
};

struct Unk020fb044C {
    /* 00 */ u32 pad_00[0xc35];
};

class SaveDialog0 : public SaveDialog {
public:
    SaveDialog0(s32 a);
    virtual ~SaveDialog0();
};

class SaveDialog2 : public SaveDialog {
public:
    SaveDialog2(s32 a);
    virtual ~SaveDialog2();
};

class UnkStruct_020fb8c4 : public SaveDialog {
public:
    UnkStruct_020fb8c4(s32 a);
    virtual ~UnkStruct_020fb8c4();
};

class Error : public State {
public:
    Error(s32 a);
    virtual ~Error();
    virtual s32 func_v2();

    /* 04 */ u32 mUnk_04;
    /* 08 */ Unk020fa3a0 mUnk_08;
};

class RengerNet : public State {
public:
    RengerNet();
    virtual ~RengerNet();
    virtual s32 func_v2();

    union {
        /* 04 */ u8 pad_04[0x4];
        /* 04 */ u32 mUnk_04;
    };
    /* 08 */ Unk020fa3a0B mUnk_08;
};

class ModeSaveCompleteInit : public Mode {
public:
    ModeSaveCompleteInit();
    virtual ~ModeSaveCompleteInit();
};

class ModeSaveComplete : public ModeSaveCompleteInit {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    ModeSaveComplete();
    virtual ~ModeSaveComplete();
    virtual UnkStruct_0201e8d0B *func_v118();
    virtual void func_v119();

    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ void *mUnk_3c;
    /* 40 */ u8 pad_40[0x4];
    /* 44 */ Unk020f4fd0 mUnk_44;
    /* 48 */ UnkStruct_02097f74 mUnk_48;
    /* 78 */ Unk020f4754 mUnk_78;
    union {
        /* e4 */ s32 mUnk_e4;
        /* e4 */ State *mUnk_e4B;
    };
};
