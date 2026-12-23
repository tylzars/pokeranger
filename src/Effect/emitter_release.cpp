#include "Effect/emitter_release.h"
#include "Effect/effect_sequence_reset.h"
#include "Effect/polygon_effect_mgr.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Effect/polygon_effect_remove.h"
#include "Effect/active_effect_stop.h"
#include "Effect/effect_id_kind_tests.h"
#include "Effect/effect_script_set.h"
#include "Effect/effect_sound_queue_and_flights.h"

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
