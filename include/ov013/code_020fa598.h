#pragma once

#include "types.h"

class ModeCommu;

s32 func_ov013_020fa61c(ModeCommu *a);
void func_ov013_020fa788(ModeCommu *a, s32 b);
void func_ov013_020fa848(ModeCommu *a, s32 b, s32 c, u16 **d);
void func_ov013_020fa848(ModeCommu *a, s32 b, s32 c, u16 **d);
void func_ov013_020fabac(ModeCommu *a, s32 b, u16 **c);
void func_ov013_020fabac(ModeCommu *a, s32 b, u16 **c);

class Unk021033d4B {
public:
    virtual void func_v0();
    virtual void func_v1(s32 a);
    virtual void func_v2(s32 a);
    virtual void func_v3();
    virtual void func_v4(s32 a);
};

extern char data_ov013_0210711c[];
