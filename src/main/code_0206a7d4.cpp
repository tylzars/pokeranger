#include "main/code_0206a7d4.h"
#include "main/code_02007818.h"

#pragma thumb off

// A strength of 0 takes the request's; without a request the emitter has no emit pattern.
void InitEffectEmitter(EffectMgr *manager, u32 effectId, Character *owner, u16 targetMask, u16 strength,
                       EffectEmitter *emitter, EffectReqCsvRow *request) {
    emitter->mEffectId = effectId;
    SetCharacterHandle(&emitter->mOwner, owner);
    emitter->mTargetMask = targetMask;
    emitter->mManager = manager;
    emitter->mAliveFrames = 0;
    emitter->mHidden = FALSE;
    emitter->mHitAreaDisabled = FALSE;
    emitter->mUseAngle = FALSE;
    emitter->mScaleX = 0x1000;
    emitter->mScaleY = 0x1000;
    emitter->mScaleZ = 0x1000;
    emitter->mCullDisabled = FALSE;
    emitter->mAlphaMax = 30;
    emitter->mPlayRate = 0x1000;
    emitter->mHitCallback = NULL;
    if (request != NULL) {
        if (strength == 0) {
            emitter->mStrength = request->mStrength;
        } else {
            emitter->mStrength = strength;
        }
        emitter->mEmitPattern = request->mEmitPattern;
        emitter->mEndSoundId = request->mEndSoundId;
        emitter->mHitBonus = request->mHitBonus;
        emitter->mUseSoundQueue = request->mUseSoundQueue;
        emitter->mKeptOnHit = request->mKeptOnHit;
    } else {
        emitter->mStrength = strength;
        emitter->mEmitPattern = EFFECT_EMIT_NONE;
        emitter->mEndSoundId = 0xffff;
        emitter->mHitBonus = 0;
        emitter->mUseSoundQueue = FALSE;
        emitter->mKeptOnHit = 0;
    }
}
