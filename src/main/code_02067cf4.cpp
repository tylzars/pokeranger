#include "main/code_02067cf4.h"
#include "main/code_02066e28.h"

#pragma thumb off

void func_02067cf4(Unk02067cf4 *ref, PolygonEffect *effect) {
    ref->mUnk_00 = effect;
    if (effect != NULL) {
        ref->mUnk_04 = effect->mUnk_30;
    } else {
        ref->mUnk_04 = 0;
    }
}
