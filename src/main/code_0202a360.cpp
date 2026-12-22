#include "main/code_0202a360.h"
#include "main/code_0202aa40.h"

#pragma thumb off

int func_0202a3a8(Obj *obj) {
    if (ListHasSameChars(obj, *GetParkedObjHead(obj)) == 0) {
        if (ListHasSameChars(obj, *GetObjHead(obj)) == 0) {
            return 0;
        }
    }
    return 1;
}

int func_0202a360(Obj *obj) {
    if (ListHasSamePalette(obj, *GetParkedObjHead(obj)) == 0) {
        if (ListHasSamePalette(obj, *GetObjHead(obj)) == 0) {
            return 0;
        }
    }
    return 1;
}
