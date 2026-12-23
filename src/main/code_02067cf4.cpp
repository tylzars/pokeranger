#include "main/code_02067cf4.h"
#include "main/code_02066e28.h"

#pragma thumb off

void SetPolygonEffectRef(PolygonEffectRef *ref, PolygonEffect *effect) {
    ref->mEffect = effect;
    if (effect != NULL) {
        ref->mId = effect->mId;
    } else {
        ref->mId = 0;
    }
}
