#include "main/code_0202a3f0.h"

#pragma thumb off

BOOL ListHasSameChars(Unk0202a3f0 *obj, Unk0202a3f0 *other) {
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

BOOL ListHasSamePalette(Unk0202a3f0 *obj, Unk0202a3f0 *other) {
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
