#include "main/code_0202a074.h"

#pragma thumb off

BOOL IsObjAnimFinished(Obj *obj) {
    return IsAnimEnding(&obj->mAnim, obj->mDesc);
}
