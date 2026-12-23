#pragma once

#include "types.h"
#include "Effect/effect_sequence_reset.h"
#include "Map/map.h"

void SetSequenceWait(EffectSequence *sequence, u8 *command);
void SetSequencePosition(EffectSequence *sequence, u8 *command);
void SetSequenceEffectId(EffectSequence *sequence, u8 *command);
void SpawnSequenceEffect(EffectSequence *sequence, EffectMgr *system);
void EndSequenceLoop(EffectSequence *sequence, u8 *command);
void EndSequence(EffectSequence *sequence);
void SetSequenceVelocity(EffectSequence *sequence, u8 *command);
void SetSequenceEffectAngle(EffectSequence *sequence, u8 *command, EffectMgr *system);
void StartSequenceShake(EffectSequence *sequence, u8 *command);
void QueueSequenceSound(EffectSequence *sequence, u8 *command);
void AdvanceEffectSequence(EffectSequence *sequence, EffectMgr *system);
