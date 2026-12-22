#include "main/code_0202aa40.h"
#include "main/code_020295fc.h"
#include "main/code_0201dba4.h"

#pragma thumb off

Obj **GetParkedObjHead(Obj *obj) {
    return &func_0202ac08(obj)->mUnk_40c;
}

Obj **GetObjHead(Obj *obj) {
    return &func_0202ac08(obj)->mUnk_408;
}

Obj **GetParkedObjTail(Obj *obj) {
    return &func_0202ac08(obj)->mUnk_414;
}

Obj **GetObjTail(Obj *obj) {
    return &func_0202ac08(obj)->mUnk_410;
}
