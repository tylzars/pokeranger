#pragma once

#include "types.h"
#include "main/code_0206f9a0.h"
#include "main/code_02047210.h"

void SetSequenceWait(EffectSequence *sequence, u8 *command);
void SetSequencePosition(EffectSequence *sequence, u8 *command);
void SetSequenceEffectId(EffectSequence *sequence, u8 *command);
void SpawnSequenceEffect(EffectSequence *sequence, Unk020519ccH *system);
void EndSequenceLoop(EffectSequence *sequence, u8 *command);
void EndSequence(EffectSequence *sequence);
void SetSequenceVelocity(EffectSequence *sequence, u8 *command);
void SetSequenceEffectAngle(EffectSequence *sequence, u8 *command, Unk020519ccH *system);
void StartSequenceShake(EffectSequence *sequence, u8 *command);
void QueueSequenceSound(EffectSequence *sequence, u8 *command);
void AdvanceEffectSequence(EffectSequence *sequence, Unk020519ccH *system);
