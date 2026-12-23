#include "Effect/emitter_functions.h"
#include "Effect/effect_sequence_reset.h"
#include "Effect/polygon_effect.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Effect/effect_control.h"
#include "Effect/effect_sequence.h"
#include "Map/map.h"
#include "Effect/effect_sound_queue.h"
#include "Character/character_mgr.h"

#pragma thumb off

// Effect ids pick the system: polygon effects first, then billboard effects, then sequences.
BOOL IsPolygonEffectId(u32 effectId) {
    return effectId <= EFFECT_ID_LAST_POLYGON;
}

BOOL IsSequenceEffectId(u32 effectId) {
    return effectId > EFFECT_ID_LAST_BILLBOARD;
}

BOOL IsBillboardEffectId(u32 effectId) {
    if (IsPolygonEffectId(effectId) != FALSE) {
        return FALSE;
    }
    return IsSequenceEffectId(effectId) == FALSE;
}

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

void PlayEmitterSound(EffectEmitter *emitter, EffectReqCsvRow *requestRow) {
    if (emitter->mUseSoundQueue == 0) {
        emitter->mPlayingSoundId = PlayEffectSound(gEffectSoundQueue, requestRow->mStartSoundId);
    } else {
        QueueEffectSound(gEffectSoundQueue, requestRow->mStartSoundId);
    }
}

// TRUE while a small box around the point is on screen, or without a map.
BOOL IsPointInMapView(Map *map, Vec3 *point) {
    Vec3 highCorner;
    Vec3 lowCorner;
    if (map != NULL) {
        highCorner.x = point->x + 0x2000;
        highCorner.y = point->y;
        highCorner.z = point->z + 0x2000;
        lowCorner.x = point->x - 0x2000;
        lowCorner.y = point->y;
        lowCorner.z = point->z - 0x2000;
        if (IsSpanInMapView(map, &highCorner, &lowCorner) == FALSE) {
            return FALSE;
        }
    }
    return TRUE;
}

BOOL IsPointInCurrentView(Vec3 *point) {
    if (gMapMgr == NULL) {
        return TRUE;
    }
    return IsPointInMapView(gMapMgr->mCurrentMap, point);
}

#pragma thumb on
