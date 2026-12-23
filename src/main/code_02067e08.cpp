#include "main/code_02067e08.h"
#include "main/code_0206bfb4.h"
#include "main/code_020687d0.h"
#include "main/code_02067f04.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"

#pragma thumb off

void PolygonEffect::vfunc_0c() {
    switch (mKind) {
        case 0:
            break;
        case 1:
            DrawWhiteQuadEffect();
            break;
        case 2:
            DrawCurveBeamEffect(this);
            break;
        case 3:
        case 4:
            break;
        case 5:
            DrawJaggedBeamEffect((Unk02068fa4 *) this);
            break;
    }
}

void AddPolygonEffectToZSort(PolygonEffect *effect) {
    s32 depth;
    if (effect->mKind == 2 || effect->mKind == 5) {
        if (effect->mDepthLayer != 1) {
            depth = func_0206ca98(effect->mDepthLayer);
        } else {
            depth = effect->vfunc_08()->z;
        }
    } else {
        depth = 0;
    }
    SetZSortPolygonAttr((Unk020071f8 *) effect, 0, 0, 3, 0, 30, 0);
    DrawOrAddZSort(effect, depth, 3);
}

void DrawPolygonEffectIfParticles(PolygonEffect *effect) {
    if (effect->mKind == 3) {
        DrawParticleEffect(effect);
    }
}
