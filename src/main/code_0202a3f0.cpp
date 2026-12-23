#include "main/code_0202a3f0.h"

#pragma thumb off

BOOL ListHasSameChars(Obj *obj, Obj *other) {
    for (; other != NULL; other = other->mNext) {
        if (other != obj && other->mCharsVram == obj->mCharsVram) {
            break;
        }
    }
    if (other == NULL) {
        return FALSE;
    }
    return TRUE;
}

BOOL ListHasSamePalette(Obj *obj, Obj *other) {
    for (; other != NULL; other = other->mNext) {
        if (other != obj && other->mPaletteVram == obj->mPaletteVram) {
            break;
        }
    }
    if (other == NULL) {
        return FALSE;
    }
    return TRUE;
}
