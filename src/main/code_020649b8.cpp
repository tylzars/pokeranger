#include "main/code_020649b8.h"
#include "main/code_0200889c.h"
#include "main/code_0200568c.h"

#pragma thumb off

void func_020649c4(Unk020649b8 *list) {
    CollCommon *object;
    for (object = list->mUnk_00; object != NULL; object = object->mUnk_3c) {
        if ((object->mUnk_07 & 1) != 0) {
            func_02064e58(object);
        }
    }
    for (object = list->mUnk_00; object != NULL; object = object->mUnk_3c) {
        CollideWithFollowing(object);
        object->mUnk_07 &= ~2;
    }
}

s32 GetDefaultCollisionExtent() {
    return 0x1000;
}

void NopCollCommon() {}
