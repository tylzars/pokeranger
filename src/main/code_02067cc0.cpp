#include "main/code_02067cc0.h"
#include "main/code_02067a20.h"
#include "main/code_02066e28.h"
#include "main/code_02067d10.h"

#pragma thumb off

void func_02067cc0(Unk02067cf4 *ref) {
    PolygonEffect *effect = func_02066ea4((PolygonEffect *) data_020f46b0, ref->mUnk_04);
    if (effect != NULL) {
        func_02067d10((Unk02068fa4 *) effect);
    }
}
