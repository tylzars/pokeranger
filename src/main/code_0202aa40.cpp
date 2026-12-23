#include "main/code_0202aa40.h"
#include "main/code_020295fc.h"
#include "main/code_0201dba4.h"

#pragma thumb off

Obj **GetParkedObjHead(Obj *obj) {
    return &GetObjMgr(obj)->mParkedObjHead;
}

Obj **GetObjHead(Obj *obj) {
    return &GetObjMgr(obj)->mObjHead;
}

Obj **GetParkedObjTail(Obj *obj) {
    return &GetObjMgr(obj)->mParkedObjTail;
}

Obj **GetObjTail(Obj *obj) {
    return &GetObjMgr(obj)->mObjTail;
}
