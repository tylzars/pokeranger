#pragma once

#include "types.h"
#include "touch_panel_sampling.h"
#include "main/code_02001418.h"
#include "main/hsn.h"

typedef struct Unk020f1874B {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 mUnk_06;
    /* 07 */ u8 pad_07;
    /* 08 */ TPData mUnk_08[5];
} Unk020f1874B;

u16 func_020b2940(Unk020f1874B *a);
u16 func_020b2948(Unk020f1874B *a);
s32 func_020b2950(Unk020f1874B *a);
void func_020b2964(Unk020f1874B *a);
Unk020f1874B *func_020b2aec(Unk020f1874B *a, u32 b, ...);

namespace HSN {

class Controller {
public:
    Controller() : mUnk_04(0) {}
    virtual void func_v0();
    virtual u16 func_v1();
    virtual u16 func_v2(u16 b, ...);

    /* 04 */ u16 mUnk_04;
};

class ControllerStd;

template <> class Singleton<ControllerStd> {
public:
    Singleton() {
        data_020f1874 = (ControllerStd *) this;
    }
};

class ControllerStd : public Singleton<ControllerStd> {
public:
    ControllerStd();
    virtual void func_v0();
    void func_020b2800(u16 b);

    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
    /* 18 */ Unk020f1874B mUnk_18;
};

} // namespace HSN
