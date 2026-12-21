#pragma once

#include "types.h"
#include "main/code_0208c1e0.h"

struct Obj;

extern u8 data_020eb6a4[];
extern u8 data_020eb218[];

s32 func_0208b610(MenuMiniMapBase *a, s32 b, s32 c);
void func_0208b708(MenuMiniMapBase *a);
void func_0208b800(MenuMiniMapBase *a);
void func_0208b920(MenuMiniMapBase *a);

class MenuMiniMapNormal : public MenuMiniMapBase {
public:
    MenuMiniMapNormal(s32 *a);
    virtual ~MenuMiniMapNormal();
    virtual void func_v26();
    virtual void func_v27();
    virtual void func_v28();
    virtual s32 func_v29(s32 a);
    void func_0208ab90();
    void func_0208abc8(s32 a);

    /* 59b2 */ u8 pad_59b2[0x2];
    /* 59b4 */ void *mUnk_59b4;
    /* 59b8 */ Obj *mUnk_59b8;
    /* 59bc */ u8 mUnk_59bc;
};
