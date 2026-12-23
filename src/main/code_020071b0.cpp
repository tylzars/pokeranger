#include "main/code_020071b0.h"
#include "main/code_02007354.h"

#pragma thumb off

BOOL SetupZSortCamera(s32 camera) {
    if (func_020b4c78(camera) != 0) {
        while (1) {
            if (gZSortHead == NULL) {
                break;
            }
            RemoveZSort(gZSortHead);
        }
        gZSortHead = NULL;
        return TRUE;
    }
    return FALSE;
}

void ZSort::vfunc_0c() {}
