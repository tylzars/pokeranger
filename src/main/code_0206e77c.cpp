#include "main/code_0206e77c.h"
#include "main/code_02067a20.h"
#include "main/code_02066e28.h"
#include "main/code_02067d10.h"
#include "main/code_0206e29c.h"
#include "main/code_0206e838.h"
#include "main/code_0206f614.h"
#include "main/code_0206f9cc.h"

#pragma thumb off

void ReleaseEffectEmitter(Unk0206e77c *emitter) {
    if (emitter->mEffectId > EFFECT_ID_LAST_BILLBOARD) {
        if (emitter->mSequence != NULL) {
            SetEffectScript(emitter->mSequence, NULL);
            emitter->mSequence = NULL;
        }
    } else if (IsPolygonEffectId(emitter->mEffectId) != 0) {
        PolygonEffect *polygon = FindPolygonEffectById((PolygonEffect *) gPolygonEffectMgr, emitter->mPolygonEffectId);
        if (polygon != NULL) {
            RemovePolygonEffect((Unk02068fa4 *) polygon);
            if (emitter->mPlayingSoundId != 0) {
                StopEffectSound(gEffectSoundQueue, emitter->mPlayingSoundId, 0);
            }
        }
    }
    emitter->mEffectId = 0;
}
