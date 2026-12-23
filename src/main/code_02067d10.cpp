#include "main/code_02067d10.h"
#include "main/code_02068fa4.h"
#include "main/code_02065300.h"
#include "main/code_0206e858.h"
#include "main/code_020346f0.h"
#include "main/code_02047210.h"

#pragma thumb off

void RemovePolygonEffect(Unk02068fa4 *effect) {
    s32 i;

    if (effect->mUnk_35 != 2) {
        if (effect->mUnk_35 == 5) {
            if (effect->mUnk_3c.mUnk_1b != 0) {
                if (data_020f44bc->mUnk_6f2c != NULL) {
                    for (i = 0; i < 4; i++) {
                        RequestHitAreaRemovalBySerial((HitAreaList *) &data_020f44bc->mUnk_6f2c->mUnk_798,
                                                      effect->mUnk_3c.mUnk_20[i]);
                    }
                }
            }
        }
    } else {
        if (effect->mUnk_b0 != 0) {
            if (data_020f44bc->mUnk_6f2c != NULL) {
                for (i = 0; i < 4; i++) {
                    if (effect->mUnk_b4[i] != 0) {
                        RequestHitAreaRemovalBySerial((HitAreaList *) &data_020f44bc->mUnk_6f2c->mUnk_798,
                                                      effect->mUnk_b4[i]);
                    }
                }
            }
        }
    }
    StopEffect(&effect->mUnk_130);
    effect->mUnk_34 = 0;
    effect->mUnk_35 = 0;
}
