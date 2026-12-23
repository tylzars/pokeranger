#include "Pokemon/record_effect_stop.h"
#include "Map/map.h"
#include "Pokemon/hit_rate.h"
#include "Effect/emitter_remove_by_id_owner.h"
#include "Effect/effect_alive_test.h"

#pragma thumb on

void Pokemon::StopRecordEffect() {
    GetNoInKind();
    if (IsEffectAlive(&mRecordEffect)) {
        u16 effectId = mRecord->mAttackParams->mEffectId;
        RemoveEffectEmittersByIdOwner(&mAccessMap->mEffectMgr, effectId, this);
        if (effectId == 0x18e) {
            RemoveEffectEmittersByIdOwner(&mAccessMap->mEffectMgr, 0x18f, this);
        }
    }
    EffectEmitter *noEmitter = NULL;
    mRecordEffect.mEmitter = noEmitter;
    if (noEmitter != NULL) {
        mRecordEffect.mSerial = noEmitter->mSerial;
    } else {
        mRecordEffect.mSerial = 0;
    }
}
