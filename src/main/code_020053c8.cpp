#include "main/code_020053c8.h"
#include "main/code_020070c8.h"
#include "main/code_02002398.h"

#pragma thumb on

int func_020053c8(Character *a, int b) {
    Unk02007048B **p = a->func_020023fc();
    if (p != 0 && p[b] != 0) {
        SetBillboardDataAndRestart(OFFSET_PTR(Billboard, a, 8), p[b]);
        a->mAnimation = b;
        return 1;
    }
    return 0;
}
