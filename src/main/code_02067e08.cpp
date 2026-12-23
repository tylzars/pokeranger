#include "main/code_02067e08.h"
#include "main/code_0206bfb4.h"
#include "main/code_020687d0.h"
#include "main/code_02067f04.h"
#include "main/code_020071b0.h"

#pragma thumb off

void PolygonEffect::Draw() {
    switch (mKind) {
        case POLYGON_EFFECT_NONE:
            break;
        case POLYGON_EFFECT_WHITE_QUAD:
            DrawWhiteQuadEffect();
            break;
        case POLYGON_EFFECT_CURVE_BEAM:
            DrawCurveBeamEffect(this);
            break;
        case POLYGON_EFFECT_PARTICLES:
        case POLYGON_EFFECT_PARTICLE_REPEATER:
            break;
        case POLYGON_EFFECT_JAGGED_BEAM:
            DrawJaggedBeamEffect((Unk02068fa4 *) this);
            break;
    }
}

void AddPolygonEffectToZSort(PolygonEffect *effect) {
    s32 depth;
    if (effect->mKind == POLYGON_EFFECT_CURVE_BEAM || effect->mKind == POLYGON_EFFECT_JAGGED_BEAM) {
        if (effect->mDepthLayer != 1) {
            depth = GetLayerSortDepth(effect->mDepthLayer);
        } else {
            depth = effect->vfunc_08()->z;
        }
    } else {
        depth = 0;
    }
    SetZSortPolygonAttr(effect, 0, 0, 3, 0, 30, 0);
    DrawOrAddZSort(effect, depth, 3);
}

void DrawPolygonEffectIfParticles(PolygonEffect *effect) {
    if (effect->mKind == POLYGON_EFFECT_PARTICLES) {
        DrawParticleEffect(effect);
    }
}
