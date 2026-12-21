#pragma once

#include "types.h"

struct MenuMgr;
class MenuDictionary;

class Unk020f4724C {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
};

extern u8 data_020e89d4[];
extern u8 data_020e9024[];

void func_0207107c(MenuMgr *a, s32 b);
void func_020710ec(MenuMgr *a);
void func_02071104(MenuMgr *a);

void func_020714f8(MenuDictionary *a, s32 b);
s32 func_0207152c(MenuDictionary *a, u16 b, u16 c);
