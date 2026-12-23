#pragma once

#include "types.h"
#include "File/data_file_entries.h"
#include "Character/character_handle_struct.h"

// A running effect sequence script, which spawns effects over time.
struct EffectSequence {
    EffectSequence();

    /* 00 */ s8 *mScript;
    /* 04 */ u16 mCommandIndex;
    /* 06 */ u16 mWaitTimer;
    /* 08 */ u16 mLoopsRemaining;
    /* 0a */ u16 mLoopStartIndex;
    /* 0c */ u8 mFlags;
    /* 0d */ u8 mHitTargetMask;
    /* 0e */ u8 mHitStrength;
    /* 0f */ u8 pad_0f;
    /* 10 */ Vec3 mPosition;
    /* 1c */ Vec3 mVelocity;
    /* 28 */ s32 mEffectId;
    /* 2c */ s32 mEffectAngle;
    /* 30 */ CharacterHandle mOwner;
};

void ResetEffectSequence(EffectSequence *sequence);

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
