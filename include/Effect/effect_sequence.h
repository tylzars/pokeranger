#pragma once

#include "types.h"
#include "Effect/effect_sequence_reset.h"
#include "File/data_file_entries.h"

class EffectMgr;

class Character;

#define EFFECT_SEQUENCE_COUNT 4
struct EffectSequencePool {
    /* 0x000 */ EffectSequence mSequences[4];
    /* 0x0e0 */ DataFile *mScriptTable;
    /* 0x0e4 */ void *mScriptFile;
};

EffectSequence *StartEffectSequence(EffectSequencePool *pool, u32 scriptId, u8 hitMask, u8 hitStrength,
                                    Character *owner);

void AdvanceEffectSequences(EffectSequencePool *pool, EffectMgr *system);

void SetEffectScript(s8 **slot, s8 *script);

void SetSequenceWait(EffectSequence *sequence, s8 *command);
void SetSequencePosition(EffectSequence *sequence, s8 *command);
void SetSequenceEffectId(EffectSequence *sequence, s8 *command);
void SpawnSequenceEffect(EffectSequence *sequence, EffectMgr *system);
void AdvanceSequenceLoop(EffectSequence *sequence, s8 *command);
void FinishSequence(EffectSequence *sequence);
void SetSequenceVelocity(EffectSequence *sequence, s8 *command);
void SetSequenceEffectAngle(EffectSequence *sequence, s8 *command, EffectMgr *system);
void StartSequenceShake(EffectSequence *sequence, s8 *command);
void QueueSequenceSound(EffectSequence *sequence, s8 *command);
void AdvanceEffectSequence(EffectSequence *sequence, EffectMgr *system);

struct EffectSequenceMgr : public EffectSequencePool {
    EffectSequenceMgr();
    ~EffectSequenceMgr();
};
