#include "main/code_0202a074.h"

#pragma thumb off

s32 IsObjAnimFinished(Obj *obj) {
    return IsAnimEnding(&obj->mAnim, obj->mDesc);
}
