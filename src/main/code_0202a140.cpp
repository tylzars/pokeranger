#include "main/code_0202a140.h"
#include "main/code_020021e8.h"
#include "main/code_0206fd84.h"

#pragma thumb off

void SetObjAnim(Obj *obj, int anim) {
    SetAnim(&obj->mAnim, (ObjDescEntry *) obj->mDesc, anim);
}

u8 GetObjAnim(Obj *obj) {
    return obj->mAnim.mAnimIndex;
}
