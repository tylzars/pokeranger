#include "main/code_0202a360.h"
#include "main/code_0202aa40.h"

#pragma thumb off

BOOL IsObjCharsShared(Obj *obj) {
    if (ListHasSameChars(obj, *GetParkedObjHead(obj)) == FALSE) {
        if (ListHasSameChars(obj, *GetObjHead(obj)) == FALSE) {
            return FALSE;
        }
    }
    return TRUE;
}

BOOL IsObjPaletteShared(Obj *obj) {
    if (ListHasSamePalette(obj, *GetParkedObjHead(obj)) == FALSE) {
        if (ListHasSamePalette(obj, *GetObjHead(obj)) == FALSE) {
            return FALSE;
        }
    }
    return TRUE;
}
