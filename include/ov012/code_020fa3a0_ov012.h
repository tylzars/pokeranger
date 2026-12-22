#pragma once

#include "types.h"

void func_ov012_020fa3a0();

#include "main/code_020147d4.h"
#include "main/code_0202c330.h"
#include "main/code_02088c34.h"
#include "main/code_0207208c.h"
#include "main/code_0201f150.h"
#include "main/code_0202ad04.h"
#include "main/code_02097f74.h"
#include "main/code_02098a3c.h"

struct Unk020f4754B : public Unk020f4754 {
    Unk020f4754B() {
        func_02098fac(this);
    }
    ~Unk020f4754B() {
        func_02098f18(this);
    }
};

class ModeCheckSystemInit : public Mode {
public:
    ModeCheckSystemInit();
    virtual ~ModeCheckSystemInit();
};

class ModeCheckSystem : public ModeCheckSystemInit {
public:
    ModeCheckSystem();
    void func_ov012_020fa3a4();
    virtual ~ModeCheckSystem();
    virtual UnkStruct_0201e8d0B *func_v118();
    virtual void func_v119();

    /* 0034 */ u8 mUnk_0034[0x260c];
    /* 2640 */ Unk02014c24 mUnk_2640;
    /* 5714 */ s32 mUnk_5714;
    /* 5718 */ BgMgr mUnk_5718;
    /* 5768 */ Unk020f4fd0 mUnk_5768;
    /* 576c */ UnkStruct_02097f74 mUnk_576c;
    /* 579c */ Unk020f4754B mUnk_579c;
    /* 5808 */ MessageWindow *mUnk_5808;
    /* 580c */ u8 pad_580c[0x800];
    /* 600c */ void *mUnk_600c;
    /* 6010 */ Bg mUnk_6010;
    /* 6038 */ s32 mUnk_6038;
    /* 603c */ void *mUnk_603c;
    /* 6040 */ void *mUnk_6040;
    /* 6044 */ u16 mUnk_6044;
    /* 6046 */ u8 mUnk_6046;
};

class ModeCheckSystem;

void func_ov012_020faee4();

extern ModeCheckSystem *data_ov012_020fb380;
