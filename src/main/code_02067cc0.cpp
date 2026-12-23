#include "main/code_02067cc0.h"
#include "main/code_02067a20.h"
#include "main/code_02066e28.h"
#include "main/code_02067d10.h"

#pragma thumb off

void RemovePolygonEffectByRef(PolygonEffectRef *ref) {
    PolygonEffect *effect = FindPolygonEffectById(gPolygonEffectMgr->mEffects, ref->mId);
    if (effect != NULL) {
        RemovePolygonEffect((Unk02068fa4 *) effect);
    }
}
