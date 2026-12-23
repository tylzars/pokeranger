#include "main/code_0206e77c.h"
#include "main/code_0206f9a0.h"
#include "main/code_02067a20.h"
#include "main/code_02066e28.h"
#include "main/code_02067d10.h"
#include "main/code_0206e29c.h"
#include "main/code_0206e838.h"
#include "main/code_0206f614.h"
#include "main/code_0206f9cc.h"

#pragma thumb off

void ReleaseEffectEmitter(EffectEmitter *emitter) {
    if (emitter->mEffectId > EFFECT_ID_LAST_BILLBOARD) {
        if (emitter->mSequence != NULL) {
            SetEffectScript(&emitter->mSequence->mScript, NULL);
            emitter->mSequence = NULL;
        }
    } else if (IsPolygonEffectId(emitter->mEffectId) != FALSE) {
        PolygonEffect *polygon = FindPolygonEffectById(gPolygonEffectMgr->mEffects, emitter->mPolygonEffectId);
        if (polygon != NULL) {
            RemovePolygonEffect(polygon);
            if (emitter->mPlayingSoundId != 0) {
                StopEffectSound(gEffectSoundQueue, emitter->mPlayingSoundId, 0);
            }
        }
    }
    emitter->mEffectId = 0;
}
