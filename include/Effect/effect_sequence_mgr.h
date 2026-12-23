#pragma once

#include "types.h"
#include "Map/map_base_and_mgr_parts.h"
#include "Map/map.h"
#include "Effect/effect_sequence_reset.h"

void AdvanceEffectSequences(EffectSequencePool *pool, EffectMgr *system);

void SetEffectScript(s8 **slot, s8 *script);

void SetSequenceWait(EffectSequence *sequence, s8 *command);
void SetSequencePosition(EffectSequence *sequence, s8 *command);
void SetSequenceEffectId(EffectSequence *sequence, s8 *command);
void SpawnSequenceEffect(EffectSequence *sequence, EffectMgr *system);
void EndSequenceLoop(EffectSequence *sequence, s8 *command);
void EndSequence(EffectSequence *sequence);
void SetSequenceVelocity(EffectSequence *sequence, s8 *command);
void SetSequenceEffectAngle(EffectSequence *sequence, s8 *command, EffectMgr *system);
void StartSequenceShake(EffectSequence *sequence, s8 *command);
void QueueSequenceSound(EffectSequence *sequence, s8 *command);
void AdvanceEffectSequence(EffectSequence *sequence, EffectMgr *system);
