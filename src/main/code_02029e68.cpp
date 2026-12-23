#include "main/code_02029e68.h"

#pragma thumb off

void SetObjAttrBits(Obj *obj, s32 bits) {
    obj->mAttrBits = bits;
}

BOOL IsObjParked(Obj *obj) {
    if (obj->mFlags & OBJ_FLAG_PARKED) {
        return TRUE;
    }
    return FALSE;
}
