#include "main/code_020071b0.h"
#include "main/code_02007354.h"

#pragma thumb off

BOOL SetupZSortCamera(s32 camera) {
    if (func_020b4c78(camera) != 0) {
        while (1) {
            if (data_020f1894 == NULL) {
                break;
            }
            RemoveZSort(data_020f1894);
        }
        data_020f1894 = NULL;
        return TRUE;
    }
    return FALSE;
}

void ZSort::vfunc_0c() {}
