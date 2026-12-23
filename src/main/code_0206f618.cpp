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

#pragma thumb on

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
    if (data_020f44bc != NULL && data_020f44bc->mUnk_6f2c != NULL) {
        origin = *data_020f44bc->mUnk_6f2c->vfunc_17();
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

void SpawnSequenceEffect(EffectSequence *sequence, Unk020519ccH *system) {
    Unk02003260A *owner;
    Unk0206a318B *emitter;
    Vec3 ownerPosition;
    Vec3 *position;
    if (IsCharacterHandleValid(&sequence->mOwner) != 0) {
        owner = sequence->mOwner.mUnk_00;
    } else {
        owner = NULL;
    }
    if ((sequence->mFlags & EFFECT_SEQ_USE_OWNER_POSITION) != 0 && owner != NULL) {
        *(Unk02040480A *) &ownerPosition = *(Unk02040480A *) owner->vfunc_130();
        position = &ownerPosition;
    } else {
        position = &sequence->mPosition;
    }
    if ((sequence->mFlags & EFFECT_SEQ_HAS_VELOCITY) != 0) {
        emitter = func_0206a390(system, sequence->mEffectId, (UnkStruct_020346f0 *) owner, position,
                                &sequence->mVelocity, 0, 0xffff, sequence->mHitTargetMask, sequence->mHitStrength, 6);
    } else {
        emitter = func_0206a390(system, sequence->mEffectId, (UnkStruct_020346f0 *) owner, position, 0, 0, 0xffff,
                                sequence->mHitTargetMask, sequence->mHitStrength, 6);
    }
    if (emitter != NULL) {
        emitter->mUnk_3e_7 = 1;
        if (sequence->mEffectAngle != 0 && IsPolygonEffectId((u32) (u16) sequence->mEffectId) != 0) {
            PolygonEffect *polygon = func_02066ea4(data_020f46b0->mUnk_0000, emitter->mUnk_10.x);
            s16 angle = sequence->mEffectAngle;
            if (polygon->mUnk_35 == 5) {
                polygon->mUnk_48_h[1] = angle;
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

void SetSequenceEffectAngle(EffectSequence *sequence, u8 *command, Unk020519ccH *system) {
    s32 angle = (s8) command[1] << 1;
    if ((s8) command[2] != 0) {
        angle += func_020b2bb8(system->mUnk_0020, (s8) command[2]) << 1;
    }
    if (func_020b2bd4(system->mUnk_0020, 2) != 0) {
        angle = -angle;
    }
    sequence->mEffectAngle = angle;
}

void StartSequenceShake(EffectSequence *sequence, u8 *command) {
    if (data_020f44bc != NULL && data_020f44bc->mUnk_6f2c != NULL) {
        func_02065784(&data_020f44bc->mUnk_6f2c->mUnk_1948, (s8) command[1]);
    }
}

void QueueSequenceSound(EffectSequence *sequence, u8 *command) {
    QueueEffectSound(gEffectSoundQueue, (s8) command[1] + ((s8) command[2] << 7));
}

void AdvanceEffectSequence(EffectSequence *sequence, Unk020519ccH *system) {
    u8 *command;
    u8 *flags;
    if (sequence->mScript == NULL) {
        return;
    }
    if ((sequence->mFlags & 5) != 0) {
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
        if ((sequence->mFlags & EFFECT_SEQ_JUMPED) != 0) {
            sequence->mFlags &= ~EFFECT_SEQ_JUMPED;
        } else {
            sequence->mCommandIndex = sequence->mCommandIndex + 1;
        }
    }
}
