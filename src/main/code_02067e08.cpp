#include "main/code_02067e08.h"
#include "main/code_0206bfb4.h"
#include "main/code_020687d0.h"
#include "main/code_02067f04.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"

#pragma thumb off

void PolygonEffect::vfunc_0c() {
    switch (mUnk_35) {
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

void func_02067e28(PolygonEffect *effect) {
    s32 depth;
    if (effect->mUnk_35 == 2 || effect->mUnk_35 == 5) {
        if (effect->mUnk_36 != 1) {
            depth = func_0206ca98(effect->mUnk_36);
        } else {
            depth = effect->vfunc_08()->z;
        }
    } else {
        depth = 0;
    }
    SetZSortPolygonAttr((Unk020071f8 *) effect, 0, 0, 3, 0, 30, 0);
    DrawOrAddZSort(effect, depth, 3);
}

void func_02067e08(PolygonEffect *effect) {
    if (effect->mUnk_35 == 3) {
        DrawParticleEffect(effect);
    }
}
