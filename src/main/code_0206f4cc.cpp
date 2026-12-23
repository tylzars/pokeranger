#include "main/code_0206f4cc.h"
#include "main/code_0206f9b8.h"
#include "main/code_0206f9a0.h"
#include "cpu_copy_fill_2.h"
#include "main/code_0206f618.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_0206e29c.h"
#include "main/code_0206e838.h"
#include "main/code_0206f614.h"
#include "main/code_0206a390.h"
#include "main/code_02003260.h"
#include "main/code_02066e28.h"
#include "main/code_02067a20.h"
#include "main/code_020b2bb8.h"
#include "main/code_020b2bd4.h"
#include "main/code_0206f520.h"
#include "main/code_02069c40.h"
#include "main/code_0206fd84.h"
#include "main/code_020b46d8.h"
#include "main/code_020b5148.h"
#include "main/code_020b4f84.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "file_archive_access_7.h"
#include "main/code_020b44a0.h"
#include "main/code_02007818.h"

EffectSequence::EffectSequence() {
    mScript = NULL;
    mOwner.mCharacter = NULL;
    ResetEffectSequence(this);
}

void ResetEffectSequence(EffectSequence *sequence) {
    sequence->mCommandIndex = 0;
    sequence->mWaitTimer = 0;
    sequence->mLoopsRemaining = 0;
    sequence->mLoopStartIndex = 0;
    sequence->mFlags = 0;
    MI_CpuFill8(&sequence->mPosition, 0, 0x20);
}

#define EFFECT_SEQ_CMD_WAIT 1
#define EFFECT_SEQ_CMD_POSITION 2
#define EFFECT_SEQ_CMD_EFFECT_ID 3
#define EFFECT_SEQ_CMD_SPAWN 4
#define EFFECT_SEQ_CMD_LOOP_START 5
#define EFFECT_SEQ_CMD_LOOP_END 6
#define EFFECT_SEQ_CMD_JUMP 7
#define EFFECT_SEQ_CMD_END 8
#define EFFECT_SEQ_CMD_VELOCITY 9
#define EFFECT_SEQ_CMD_CLEAR_VELOCITY 10
#define EFFECT_SEQ_CMD_AT_OWNER 11
#define EFFECT_SEQ_CMD_AT_POSITION 12
#define EFFECT_SEQ_CMD_ANGLE 13
#define EFFECT_SEQ_CMD_SHAKE 14
#define EFFECT_SEQ_CMD_SOUND 15
#define EFFECT_SEQ_PAUSED 1
#define EFFECT_SEQ_REPEAT 2
#define EFFECT_SEQ_DONE 4
#define EFFECT_SEQ_JUMPED 8
#define EFFECT_SEQ_IN_LOOP 0x10
#define EFFECT_SEQ_HAS_VELOCITY 0x20
#define EFFECT_SEQ_USE_OWNER_POSITION 0x40
void SetSequenceWait(EffectSequence *sequence, u8 *command) {
    sequence->mWaitTimer = (s8) command[1];
}

void SetSequencePosition(EffectSequence *sequence, u8 *command) {
    Vec3 origin;
    if (gMapMgr != NULL && gMapMgr->mCurrentMap != NULL) {
        origin = *gMapMgr->mCurrentMap->GetHomeLookAt();
    } else {
        origin.z = 0;
        origin.y = 0;
        origin.x = 0;
    }
    sequence->mPosition.x = origin.x + ((s8) command[1] << 11);
    sequence->mPosition.y = origin.y + ((s8) command[2] << 11);
    sequence->mPosition.z = origin.z + ((s8) command[3] << 11);
}

void SetSequenceEffectId(EffectSequence *sequence, u8 *command) {
    sequence->mEffectId = (s8) command[1] + ((s8) command[2] << 7);
}

void SpawnSequenceEffect(EffectSequence *sequence, EffectMgr *system) {
    Character *owner;
    EffectEmitter *emitter;
    Vec3 *position;
    owner = sequence->mOwner.GetCharacter();
    if ((sequence->mFlags & EFFECT_SEQ_USE_OWNER_POSITION) != 0 && owner != NULL) {
        Vec3 ownerPosition = *owner->GetPosition();
        position = &ownerPosition;
    } else {
        position = &sequence->mPosition;
    }
    if ((sequence->mFlags & EFFECT_SEQ_HAS_VELOCITY) != 0) {
        emitter = SpawnEffect(system, sequence->mEffectId, owner, position, &sequence->mVelocity, 0, 0xffff,
                              sequence->mHitTargetMask, sequence->mHitStrength, 6);
    } else {
        emitter = SpawnEffect(system, sequence->mEffectId, owner, position, 0, 0, 0xffff, sequence->mHitTargetMask,
                              sequence->mHitStrength, 6);
    }
    if (emitter != NULL) {
        emitter->mCullDisabled = 1;
        if (sequence->mEffectAngle != 0 && IsPolygonEffectId((u16) sequence->mEffectId) != FALSE) {
            PolygonEffect *polygon = FindPolygonEffectById(gPolygonEffectMgr->mEffects, emitter->mOffset.x);
            s16 angle = sequence->mEffectAngle;
            if (polygon->mKind == POLYGON_EFFECT_JAGGED_BEAM) {
                polygon->mParams.mHeadingPerFrame = angle;
            }
        }
    }
}

void EndSequenceLoop(EffectSequence *sequence, u8 *command) {
    if ((sequence->mFlags & EFFECT_SEQ_IN_LOOP) != 0) {
        if (sequence->mLoopsRemaining == 1) {
            sequence->mFlags &= ~EFFECT_SEQ_IN_LOOP;
            sequence->mLoopsRemaining = 0;
            return;
        }
        if (sequence->mLoopsRemaining != 0) {
            sequence->mLoopsRemaining = sequence->mLoopsRemaining - 1;
        }
        sequence->mCommandIndex = sequence->mLoopStartIndex;
    } else {
        sequence->mFlags |= EFFECT_SEQ_IN_LOOP;
        sequence->mLoopsRemaining = (s8) command[1];
        sequence->mCommandIndex = sequence->mLoopStartIndex;
    }
}

void EndSequence(EffectSequence *sequence) {
    if ((sequence->mFlags & EFFECT_SEQ_REPEAT) != 0) {
        sequence->mCommandIndex = 0;
        sequence->mFlags |= EFFECT_SEQ_JUMPED;
    } else {
        sequence->mFlags |= EFFECT_SEQ_DONE;
    }
    SetEffectScript(&sequence->mScript, NULL);
}

void SetSequenceVelocity(EffectSequence *sequence, u8 *command) {
    sequence->mFlags |= EFFECT_SEQ_HAS_VELOCITY;
    sequence->mVelocity.x = (s8) command[1] << 9;
    sequence->mVelocity.y = (s8) command[2] << 9;
    sequence->mVelocity.z = (s8) command[3] << 9;
}

void SetSequenceEffectAngle(EffectSequence *sequence, u8 *command, EffectMgr *system) {
    s32 angle = (s8) command[1] << 1;
    if ((s8) command[2] != 0) {
        angle += RandomSigned(system->mRandom, (s8) command[2]) << 1;
    }
    if (RandomBelow(system->mRandom, 2) != 0) {
        angle = -angle;
    }
    sequence->mEffectAngle = angle;
}

void StartSequenceShake(EffectSequence *sequence, u8 *command) {
    if (gMapMgr != NULL && gMapMgr->mCurrentMap != NULL) {
        StartShakePattern(&gMapMgr->mCurrentMap->mScreenShake, (s8) command[1]);
    }
}

void QueueSequenceSound(EffectSequence *sequence, u8 *command) {
    QueueEffectSound(gEffectSoundQueue, (s8) command[1] + ((s8) command[2] << 7));
}

// Runs a sequence's script until it has to wait or the sequence ends.
void AdvanceEffectSequence(EffectSequence *sequence, EffectMgr *system) {
    u8 *command;
    u8 *flags;
    if (sequence->mScript == NULL) {
        return;
    }
    if ((sequence->mFlags & (EFFECT_SEQ_PAUSED | EFFECT_SEQ_DONE)) != 0) {
        return;
    }
    flags = &sequence->mFlags;
    for (;;) {
        if (sequence->mWaitTimer != 0) {
            sequence->mWaitTimer = sequence->mWaitTimer - 1;
            return;
        }
        command = sequence->mScript + sequence->mCommandIndex * 4;
        switch (command[0]) {
            case EFFECT_SEQ_CMD_WAIT:
                SetSequenceWait(sequence, command);
                break;
            case EFFECT_SEQ_CMD_POSITION:
                SetSequencePosition(sequence, command);
                break;
            case EFFECT_SEQ_CMD_EFFECT_ID:
                SetSequenceEffectId(sequence, command);
                break;
            case EFFECT_SEQ_CMD_SPAWN:
                SpawnSequenceEffect(sequence, system);
                break;
            case EFFECT_SEQ_CMD_LOOP_START:
                sequence->mLoopStartIndex = sequence->mCommandIndex;
                break;
            case EFFECT_SEQ_CMD_LOOP_END:
                EndSequenceLoop(sequence, command);
                break;
            case EFFECT_SEQ_CMD_JUMP:
                sequence->mCommandIndex = (s8) command[1];
                sequence->mFlags |= EFFECT_SEQ_JUMPED;
                break;
            case EFFECT_SEQ_CMD_END:
                EndSequence(sequence);
                return;
            case EFFECT_SEQ_CMD_VELOCITY:
                SetSequenceVelocity(sequence, command);
                break;
            case EFFECT_SEQ_CMD_CLEAR_VELOCITY:
                sequence->mFlags &= ~EFFECT_SEQ_HAS_VELOCITY;
                break;
            case EFFECT_SEQ_CMD_AT_OWNER:
                sequence->mFlags |= EFFECT_SEQ_USE_OWNER_POSITION;
                break;
            case EFFECT_SEQ_CMD_AT_POSITION:
                *flags &= ~EFFECT_SEQ_USE_OWNER_POSITION;
                break;
            case EFFECT_SEQ_CMD_ANGLE:
                SetSequenceEffectAngle(sequence, command, system);
                break;
            case EFFECT_SEQ_CMD_SHAKE:
                StartSequenceShake(sequence, command);
                break;
            case EFFECT_SEQ_CMD_SOUND:
                QueueSequenceSound(sequence, command);
                break;
        }
        if ((sequence->mFlags & EFFECT_SEQ_DONE) != 0) {
            return;
        }
        // A jump has set the command index itself, so it is not stepped.
        if ((sequence->mFlags & EFFECT_SEQ_JUMPED) != 0) {
            sequence->mFlags &= ~EFFECT_SEQ_JUMPED;
        } else {
            sequence->mCommandIndex = sequence->mCommandIndex + 1;
        }
    }
}

void SetEffectScript(u8 **slot, u8 *script) {
    *slot = script;
}

EffectSequencePool *gEffectSequencePool;

EffectSequenceMgr::EffectSequenceMgr() {
    CompressibleFile file;
    DataFile *table;
    mScriptFile = NULL;
    gEffectSequencePool = this;
    InitAndOpenFile(&file, "ef/effect_sequence_csv.dat");
    mScriptFile = AllocBlock(GetFileTotalSize(&file, 1));
    ReadFileData(&file, mScriptFile, 0);
    table = (DataFile *) ::operator new(60);
    if (table != NULL) {
        u32 fileSize = GetFileDataSize(&file);
        void *data = mScriptFile;
        ClearDataFile(table);
        LoadDataFileData(table, data, fileSize);
    }
    mScriptTable = table;
    if (IsFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

EffectSequenceMgr::~EffectSequenceMgr() {
    if (mScriptTable != NULL) {
        ::operator delete(mScriptTable);
    }
    FreeBlock(mScriptFile);
    gEffectSequencePool = NULL;
}

void AdvanceEffectSequences(EffectSequencePool *pool, EffectMgr *system) {
    u32 i;
    for (i = 0; i < EFFECT_SEQUENCE_COUNT; i++) {
        AdvanceEffectSequence(&pool->mSequences[i], system);
    }
}

// Takes the first sequence without a script; NULL when all are running.
EffectSequence *StartEffectSequence(EffectSequencePool *pool, u32 scriptId, u8 hitMask, u8 hitStrength,
                                    Character *owner) {
    u32 i;
    u8 *script;
    EffectSequence *sequence;
    EffectSequence *sequences;
    sequences = pool->mSequences;
    i = 0;
    while (i < EFFECT_SEQUENCE_COUNT) {
        if (sequences[i].mScript == NULL) {
            script = GetDataFileEntry(pool->mScriptTable, scriptId);
            sequence = &sequences[i];
            sequence->mHitTargetMask = hitMask;
            sequence->mHitStrength = hitStrength;
            SetCharacterHandle(&sequence->mOwner, owner);
            SetEffectScript(&sequence->mScript, script);
            ResetEffectSequence(sequence);
            return sequence;
        }
        i++;
    }

    return NULL;
}
