#include "main/code_0202a360.h"
#include "main/code_0202aa40.h"

#pragma thumb off

BOOL IsObjCharsShared(Obj *obj) {
    if (ListHasSameChars(obj, *GetParkedObjHead(obj)) == 0) {
        if (ListHasSameChars(obj, *GetObjHead(obj)) == 0) {
            return FALSE;
        }
    }
    return TRUE;
}

BOOL IsObjPaletteShared(Obj *obj) {
    if (ListHasSamePalette(obj, *GetParkedObjHead(obj)) == 0) {
        if (ListHasSamePalette(obj, *GetObjHead(obj)) == 0) {
            return FALSE;
        }
    }
    return TRUE;
}
