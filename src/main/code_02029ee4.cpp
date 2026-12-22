#include "main/code_02029ee4.h"

#pragma thumb off

void func_02029f3c(Obj *obj, s32 paused) {
    if (paused != 0) {
        obj->mUnk_28 |= 8;
    } else {
        obj->mUnk_28 &= ~8;
    }
}

void func_02029f1c(Obj *obj, s32 reverse) {
    if (reverse != 0) {
        obj->mUnk_28 |= 0x400;
    } else {
        obj->mUnk_28 &= ~0x400;
    }
}

void func_02029f10(void *self, int posX, int posY) {
    Obj *obj = (Obj *) self;
    obj->mUnk_04 = posX;
    obj->mUnk_08 = posY;
}

void func_02029efc(Obj *obj, Vec3 *pos) {
    obj->mUnk_04 = pos->x;
    obj->mUnk_08 = pos->y;
}

s32 func_02029ef4(void *self) {
    return ((Obj *) self)->mUnk_04;
}

s32 func_02029eec(Obj *obj) {
    return obj->mUnk_08;
}

void func_02029ee4(Obj *obj, s32 value) {
    obj->mUnk_2c = value;
}
