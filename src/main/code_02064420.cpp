#include "main/code_02064420.h"
#include "main/code_02064494.h"
#include "main/code_02064648.h"

#pragma thumb on

u8 *func_02064420(Unk02064420 *a, const char *b) {
    Unk02064694 *p = a->mUnk_00;
    func_02064494();
    if (p != NULL) {
        return FindDataEntryByName(p, b);
    }
    return NULL;
}
