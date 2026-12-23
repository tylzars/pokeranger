#include "Effect/effect_emitter.h"
#include "Effect/emitter_effect_spawn.h"
#include "Effect/effect_csv_tables.h"
#include "types.h"
#include "File/cached_data_file_ref_release.h"
#include "Effect/effect_file_cache.h"
#include "Sprite/billboard_set_data.h"
#include "Sprite/billboard_anim_restart.h"
#include "Sprite/billboard_position_colors.h"
#include "Sprite/billboard_get_texture.h"
#include "Sprite/anim_player_set.h"
#include "Math/hardware_divide.h"
#include "Effect/effect_scale_refresh.h"
#include "Effect/active_effect_stop.h"
#include "Effect/effect_sound_queue_and_flights.h"
#include "Effect/effect_control_dtor.h"
#include "Effect/effect_mgr.h"
#include "Effect/effect_color_anim_calls.h"
#include "Character/character_mgr.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Map/map.h"
#include "Effect/emitter_init.h"
#include "Character/character_handle_set.h"
#include "Effect/effect_spawn.h"
#include "Effect/jagged_beam_create_and_stops.h"
#include "Effect/point_in_view.h"
#include "Effect/emitter_sound.h"
#include "Effect/effect_id_kind_tests.h"
#include "Runtime/memory_clear.h"
#include "Effect/emitter_alloc.h"
#include "Effect/emitter_release.h"
#include "Effect/emitter_emit_patterns.h"
#include "Math/arc_cosine.h"
#include "Math/vector_normalize_planes.h"
#include "Math/normalize_length_and_rotate.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Effect/polygon_effect_mgr.h"
#include "Math/random.h"
#include "fixed_arctangent.h"
#include "fixed_divide_and_square_root.h"
#include "fixed_vector_operations.h"

#pragma thumb off

// Makes a live effect from an emitter and the effect tables; NULL if none is free or the file fails.
EffectControl *SpawnEmitterEffect(EffectMgr *manager, EffectEmitter *emitter) {
    EffectReqCsvRow *request;
    ObjDescEntry *data;
    EffectCsvRow *row;
    EffectControl *effect;
    u32 endKind;
    u32 life;

    effect = manager->mFreeList;
    if (effect != NULL) {
        request = GetEffectReqCsvRow(gEffectCsvTables, emitter->mEffectId);
        data =
            FindOrLoadEffectFile(manager->mFileCache.mCache, BuildEffectReqFilePath(gEffectCsvTables, request)->mText);
        if (data != NULL) {
            row = GetEffectCsvRow(gEffectCsvTables, emitter->mEffectId);
            StartDivide(row->mHitExtentPercent << 12, 100);
            if (emitter->mEffectId == 0x12a || emitter->mEffectId == 300) {
                GetBillboardTexture(*effect)->mFlags |= TEXTURE_VRAM_LARGE_PALETTE;
            }
            SetBillboardData(effect, data);
            ResetBillboardAnim(effect);
            effect->mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
            SetBillboardPosition(*effect, emitter->mPos);
            effect->mTintColor = 0x7fff;
            effect->mAngle = 0;
            effect->mEffectId = emitter->mEffectId;
            // A lifetime given by the emitter wins over the table's.
            life = emitter->mLifeFrameCount;
            if (life != 0xffff) {
                effect->mLifeTimer = life;
                effect->mHalfLifeFrameCount = life >> 1;
            } else {
                life = row->mLifeFrameCount;
                effect->mLifeTimer = life;
                effect->mHalfLifeFrameCount = life >> 1;
            }
            effect->mSpinAngle = 0;
            effect->mSpinSpeed = row->mSpinSpeed;
            effect->mVelocity.x = emitter->mVelocity.x;
            effect->mVelocity.y = emitter->mVelocity.y;
            effect->mVelocity.z = emitter->mVelocity.z;
            effect->mOffset.x = emitter->mOffset.x;
            effect->mOffset.y = emitter->mOffset.y;
            effect->mOffset.z = emitter->mOffset.z;
            effect->mHitExtentScale = GetDivideQuotient();
            StartDivide(row->mHitHoleExtentPercent << 12, 100);
            effect->mFadeAlpha = row->mStartAlpha;
            effect->mEndAlpha = row->mEndAlpha;
            effect->mFadeDelayTimer = row->mFadeDelayFrameCount;
            effect->mFadeTimer = row->mFadeFrameCount;
            effect->mAlphaMax = emitter->mAlphaMax;
            if (effect->mFadeAlpha > effect->mAlphaMax) {
                SetEffectBaseAlpha(effect, effect->mAlphaMax);
            } else {
                SetEffectBaseAlpha(effect, effect->mFadeAlpha);
            }
            effect->mAnimId = 0;
            SetAnim(&effect->mAnim, effect->mData, effect->mAnimId);
            effect->mHitHoleExtentScale = GetDivideQuotient();
            StartDivide(row->mStartSizePercent << 16, 100);
            effect->mColorAnimId = row->mColorAnimId;
            effect->mStopAnimAtEnd = row->mStopAnimAtEnd;
            if (effect->mColorAnimId == 0) {
                effect->mColorAnim = NULL;
            } else {
                effect->mColorAnim = StartEffectColorAnim(gEffectColorAnimPool, row->mColorAnimId - 1);
            }
            effect->mEmitCount = request->mEmitCount;
            effect->mHitKindBits = request->mHitTypeBits;
            effect->mTrailEffectId = request->mTrailEffectId;
            effect->mEndEffectId = request->mEndEffectId;
            effect->mEndHitEffectId = request->mEndHitEffectId;
            effect->mStartSize = GetDivideQuotient();
            StartDivide(row->mEndSizePercent << 16, 100);
            effect->mResizeTimer = row->mResizeFrameCount;
            effect->mEffectScaleX = emitter->mScaleX;
            effect->mEffectScaleY = emitter->mScaleY;
            effect->mEffectScaleZ = emitter->mScaleZ;
            effect->mSizeZ = effect->mStartSize;
            effect->mSizeY = effect->mSizeZ;
            effect->mSizeX = effect->mSizeY;
            RefreshEffectScale(effect);
            ClearEffectSteering(effect);
            effect->mPlayRate = emitter->mPlayRate;
            effect->mPlayRateSum = 0;
            effect->mPlayingSoundSerial = emitter->mPlayingSoundId;
            emitter->mPlayingSoundId = 0;
            effect->mEndSoundId = emitter->mEndSoundId;
            emitter->mEndSoundId = 0xffff;
            effect->mAliveFrames = 0;
            effect->mDepthLayer = row->mDepthLayer;
            effect->mUnk_337_0 = request->mUnk_00_11;
            effect->mMoveKind = request->mMoveKind;
            effect->mEmitPattern = request->mEmitPattern;
            effect->mHitOffsetX = request->mHitOffsetX << 9;
            effect->mHitOffsetZ = -(request->mHitOffsetZ << 9);
            effect->mState = EFFECT_STATE_ACTIVE;
            effect->mFinishRequested = 0;
            effect->mResizeKind = row->mResizeKind;
            effect->mEndSize = GetDivideQuotient();
            // The emitter may also override what happens when the effect ends.
            endKind = emitter->mEndKind;
            if (endKind != 6) {
                effect->mEndKind = endKind;
            } else {
                endKind = row->mEndKind;
                effect->mEndKind = endKind;
            }
            effect->mSpinKind = row->mSpinKind;
            effect->mVariant = row->mBeamWidthKind;
            if ((row->mOptionBits & EFFECT_OPTION_SHADOW) != 0) {
                effect->mUseShadow = TRUE;
            } else {
                effect->mUseShadow = FALSE;
            }
            if ((row->mOptionBits & EFFECT_OPTION_HIT_AREA_FOLLOWS_ANIM) != 0) {
                effect->mHitAreaFollowsAnim = TRUE;
            } else {
                effect->mHitAreaFollowsAnim = FALSE;
            }
            if ((row->mOptionBits & EFFECT_OPTION_ANIM_OFFSET) != 0) {
                effect->mUseAnimOffset = TRUE;
            } else {
                effect->mUseAnimOffset = FALSE;
            }
            if ((row->mOptionBits & EFFECT_OPTION_END_EFFECTS_SCALED) != 0) {
                effect->mEndEffectsScaled = TRUE;
            } else {
                effect->mEndEffectsScaled = FALSE;
            }
            effect->mHitAreaDisabled = emitter->mHitAreaDisabled;
            effect->mCullPending = FALSE;
            if (emitter->mCullDisabled != 0 || row->mCullDisabled != 0) {
                effect->mCullDisabled = TRUE;
            } else {
                effect->mCullDisabled = FALSE;
            }
            effect->mHitBonus = emitter->mHitBonus;
            effect->mUseSoundQueue = emitter->mUseSoundQueue;
            effect->mKeptOnHit = emitter->mKeptOnHit;
            RemoveEffectFromList(effect, &manager->mFreeList);
            AddEffectToList(effect, &manager->mActiveList);
            manager->mFreeCount--;
            effect->mMgr = manager;
            CharacterHandle ownerRef = emitter->mOwner;
            effect->mOwner.mCharacter = ownerRef.mCharacter;
            effect->mOwner.mSerial = ownerRef.mSerial;
            if (emitter != NULL) {
                effect->mSerial = emitter->mSerial;
            } else {
                effect->mSerial = 0;
            }
            InitEffectMotion(effect);
            AddEffectHitArea(manager, emitter, effect);
            if (emitter->mUseAngle != 0) {
                SetEffectAnimByHeading(effect, emitter->mAngle);
            } else if (IsCharacterHandleValid(&emitter->mOwner) != FALSE) {
                Character *character = emitter->mOwner.GetCharacter();
                SetEffectAnimByOwnerAnim(effect, character->mAnim.mAnimIndex, character->mFacingMode);
            }
            if (emitter->mHidden != 0) {
                effect->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
            }
            return effect;
        }
    }
    // The effect was not made, so its sound must not keep playing.
    if (emitter->mPlayingSoundId != 0) {
        StopEffectSound(gEffectSoundQueue, emitter->mPlayingSoundId, 0);
        emitter->mPlayingSoundId = 0;
    }
    return NULL;
}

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

EffectEmitter *SpawnEffect(EffectMgr *manager, u32 effectId, Character *owner, Vec3 *pos, Vec3 *direction, Vec3 *offset,
                           u16 duration, u16 targetMask, u16 strength, s32 endKind) {
    EffectReqCsvRow *request;
    EffectEmitter *emitter;
    u8 isSequence;
    Vec3 zeroVec;
    Vec3 scaled;
    Vec3 *rawDirection;
    EffectHandle childHandle;
    EffectHandle childHandle2;
    u16 emitFrames;
    u16 lifeFrames;
    if (effectId == 0) {
        return NULL;
    }
    if (IsSequenceEffectId((u16) effectId) != FALSE) {
        request = NULL;
        isSequence = TRUE;
    } else {
        request = GetEffectReqCsvRow(gEffectCsvTables, effectId);
        manager->mSpawnRequestCount++;
        if (manager->mFreeCount < manager->mSpawnRequestCount + 2) {
            manager->mSpawnRequestCount--;
            if (request->mPriority != 0) {
                return NULL;
            }
        }
        if (manager->mFreeCount < manager->mSpawnRequestCount + 1) {
            manager->mSpawnRequestCount--;
            if (StopLowPriorityEffect(manager, request->mPriority) == FALSE) {
                return NULL;
            }
        }
        isSequence = FALSE;
    }
    emitter = AllocEffectEmitter(manager);
    if (emitter != NULL) {
        InitEffectEmitter(manager, effectId, owner, targetMask, strength, emitter, request);
        if (isSequence != 0) {
            if (StartEffectSequenceById(manager, effectId, owner, targetMask, emitter) != FALSE) {
                return emitter;
            }
            emitter->mEffectId = 0;
            return NULL;
        }
        if (duration == 0xffff) {
            endKind = 6;
            emitFrames = request->mDurationFrameCount;
            lifeFrames = 0xffff;
        } else if (request->mDurationFrameCount == 1) {
            emitFrames = 1;
            lifeFrames = duration;
        } else {
            emitFrames = duration;
            lifeFrames = 0xffff;
        }
        emitter->mDurationTimer = emitFrames;
        emitter->mLifeFrameCount = lifeFrames;
        emitter->mEndKind = endKind;
        rawDirection = direction;
        __clear(&zeroVec, 12);
        if (pos == NULL) {
            pos = &zeroVec;
        }
        if (offset == NULL) {
            offset = &zeroVec;
        }
        if (direction == NULL) {
            u8 pattern = request->mEmitPattern;
            if (pattern != EFFECT_EMIT_ALL_AROUND && pattern != EFFECT_EMIT_UPWARD && pattern != EFFECT_EMIT_JITTERED &&
                pattern != EFFECT_EMIT_FALLING) {
                direction = &zeroVec;
            } else {
                scaled.x = MUL_FIXED12_ROUNDED(0x1000, request->mSpeed);
                scaled.y = 0;
                scaled.z = 0;
                direction = &scaled;
            }
        } else {
            scaled.x = MUL_FIXED12_ROUNDED(direction->x, request->mSpeed);
            scaled.y = MUL_FIXED12_ROUNDED(direction->y, request->mSpeed);
            scaled.z = MUL_FIXED12_ROUNDED(direction->z, request->mSpeed);
            direction = &scaled;
        }
        if (IsPolygonEffectId((u32) (u16) effectId) != FALSE) {
            if (CreateJaggedBeamEffect(manager, effectId, owner, pos, direction, emitFrames, targetMask, emitter,
                                       request) != FALSE) {
                if (request->mChildEffectId != 0) {
                    SetEffectHandle(&childHandle, SpawnEffect(manager, request->mChildEffectId, owner, pos,
                                                              rawDirection, NULL, 0xffff, 0, 0, 6));
                }
                return emitter;
            }
            emitter->mEffectId = 0;
            return NULL;
        }
        emitter->mPos = *pos;
        emitter->mOffset = *offset;
        emitter->mVelocity = *direction;
        emitter->mEmitCount = request->mEmitCount;
        emitter->mInterval = request->mInterval;
        emitter->mIntervalTimer = 0;
        if (request->mChildEffectId != 0) {
            SetEffectHandle(&childHandle2, SpawnEffect(manager, request->mChildEffectId, owner, pos, rawDirection, NULL,
                                                       0xffff, 0, 0, 6));
        }
        emitter->mPlayingSoundId = 0;
        if (request->mStartSoundId != 0xffff) {
            if (IsPointInCurrentView(pos) != FALSE) {
                PlayEmitterSound(emitter, request);
            }
        }
        emitter->mPriority = request->mPriority;
        return emitter;
    }
    return NULL;
}

static s32 gNextEffectSerial = 1;

EffectEmitter *AllocEffectEmitter(EffectMgr *manager) {
    u32 i;
    u32 count = manager->mEmitterCount;
    for (i = 0; i < count; i++) {
        if (manager->mEmitters[i].mEffectId == 0) {
            s32 serial = gNextEffectSerial++;
            if (gNextEffectSerial == 0) {
                gNextEffectSerial++;
            }
            manager->mEmitters[i].mSerial = serial;
            return &manager->mEmitters[i];
        }
    }
    return NULL;
}

// Runs every live effect emitter for a frame and frees those that are done.
void AdvanceEffectEmitters(EffectMgr *mgr) {
    s32 i;
    s32 noScript = 0;
    s32 zeroMissing = 0;
    s32 zeroNoHandle = 0;
    s32 zeroOneShot = 0;
    s32 zeroExpired = 0;
    s32 zeroFinished = 0;
    s32 hasScript;
    EffectEmitter *emitter;
    PolygonEffect *polygon;

    for (i = 0; i < mgr->mEmitterCount; i++) {
        emitter = &mgr->mEmitters[i];
        if (emitter->mEffectId == 0) {
            continue;
        }
        emitter->mAliveFrames++;
        if (IsSequenceEffectId(emitter->mEffectId)) {
            // A sequence emitter keeps a pointer to its sequence in X and ends with its script.
            if (emitter->mSequence != NULL) {
                hasScript = emitter->mSequence->mScript != NULL ? 1 : noScript;
                if (hasScript == 0) {
                    emitter->mSequence = NULL;
                    emitter->mEffectId = zeroFinished;
                }
            } else {
                emitter->mEffectId = zeroNoHandle;
            }
        } else if (IsPolygonEffectId(emitter->mEffectId)) {
            polygon = FindPolygonEffectById(gPolygonEffectMgr->mEffects, emitter->mPolygonEffectId);
            if (polygon == NULL) {
                emitter->mEffectId = zeroMissing;
                if (emitter->mPlayingSoundId != 0) {
                    StopEffectSound(gEffectSoundQueue, emitter->mPlayingSoundId, zeroMissing);
                }
            } else if (polygon->mKind == POLYGON_EFFECT_JAGGED_BEAM) {
                polygon->mParams.mStart.x = emitter->mPos.x;
                polygon->mParams.mStart.y = emitter->mPos.y;
                polygon->mParams.mStart.z = emitter->mPos.z;
            }
        } else {
            // Other emitters emit at their interval, or only once when it is zero.
            if (emitter->mIntervalTimer != 0) {
                emitter->mIntervalTimer--;
            } else {
                EmitEffects(mgr, emitter);
                emitter->mIntervalTimer = emitter->mInterval;
                if (emitter->mIntervalTimer == 0) {
                    emitter->mEffectId = zeroOneShot;
                }
            }
            if (emitter->mDurationTimer != 0) {
                emitter->mDurationTimer--;
                if (emitter->mDurationTimer == 0) {
                    emitter->mEffectId = zeroExpired;
                }
            }
        }
    }
}

// Three objects: one straight ahead and one turned to each side
void EmitEffectFan(EffectMgr *manager, EffectEmitter *emitter, s32 angle) {
    Vec3 velocity;
    EffectControl *effect;

    SpawnEmitterEffect(manager, emitter);
    velocity.x = emitter->mVelocity.x;
    velocity.y = emitter->mVelocity.y;
    velocity.z = emitter->mVelocity.z;
    RotateVecY(&velocity, angle);
    effect = SpawnEmitterEffect(manager, emitter);
    if (effect != NULL) {
        effect->mVelocity.x = velocity.x;
        effect->mVelocity.y = velocity.y;
        effect->mVelocity.z = velocity.z;
    }
    velocity.x = emitter->mVelocity.x;
    velocity.y = emitter->mVelocity.y;
    velocity.z = emitter->mVelocity.z;
    RotateVecY(&velocity, -angle);
    effect = SpawnEmitterEffect(manager, emitter);
    if (effect != NULL) {
        effect->mVelocity.x = velocity.x;
        effect->mVelocity.y = velocity.y;
        effect->mVelocity.z = velocity.z;
    }
}

void EmitEffectRing(EffectMgr *manager, EffectEmitter *emitter) {
    s32 angleStep = FX_DivS32(RADIANS_FULL_TURN, emitter->mEmitCount);
    s32 angle = 0;
    s32 i = angle;
    Vec3 velocity;
    EffectControl *effect;

    for (; i < emitter->mEmitCount; i++) {
        velocity.x = emitter->mVelocity.x;
        velocity.y = emitter->mVelocity.y;
        velocity.z = emitter->mVelocity.z;
        RotateVecY(&velocity, angle);
        angle += angleStep;
        effect = SpawnEmitterEffect(manager, emitter);
        if (effect != NULL) {
            if (velocity.x != 0 || velocity.z != 0) {
                SetEffectAnimByHeading(effect, FX_Atan2(-velocity.x, -velocity.z));
            }
            effect->mVelocity.x = velocity.x;
            effect->mVelocity.y = velocity.y;
            effect->mVelocity.z = velocity.z;
        }
    }
}

void EmitEffectsAllAround(EffectMgr *manager, EffectEmitter *emitter) {
    s32 i;
    Vec3 velocity;
    EffectControl *effect;

    for (i = 0; i < emitter->mEmitCount; i++) {
        velocity.x = emitter->mVelocity.x;
        velocity.y = emitter->mVelocity.y;
        velocity.z = emitter->mVelocity.z;
        RotateVecY(&velocity, RandomSigned(manager->mRandom, RADIANS_FULL_TURN));
        effect = SpawnEmitterEffect(manager, emitter);
        if (effect != NULL) {
            effect->mVelocity.x = velocity.x;
            effect->mVelocity.y = velocity.y;
            effect->mVelocity.z = velocity.z;
        }
    }
}

// Emits each effect upward at the velocity's length, tilted at random about z.
void EmitEffectsUpward(EffectMgr *manager, EffectEmitter *emitter) {
    s32 speed = VEC_Mag(&emitter->mVelocity);
    s32 i = 0;
    s32 zero = i;
    Vec3 velocity;
    EffectControl *effect;

    for (; i < emitter->mEmitCount; i++) {
        velocity.x = zero;
        velocity.y = speed;
        velocity.z = zero;
        RotateVecZ(&velocity, RandomSigned(manager->mRandom, 0x2ca));
        effect = SpawnEmitterEffect(manager, emitter);
        if (effect != NULL) {
            effect->mVelocity.x = velocity.x;
            effect->mVelocity.y = velocity.y;
            effect->mVelocity.z = velocity.z;
        }
    }
}

void EmitEffectsJittered(EffectMgr *manager, EffectEmitter *emitter) {
    s32 i;
    Vec3 velocity;
    EffectControl *effect;

    for (i = 0; i < emitter->mEmitCount; i++) {
        velocity.x = emitter->mVelocity.x;
        velocity.y = emitter->mVelocity.y;
        velocity.z = emitter->mVelocity.z;
        RotateVecY(&velocity, RandomSigned(manager->mRandom, 0x2ca));
        effect = SpawnEmitterEffect(manager, emitter);
        if (effect != NULL) {
            effect->mVelocity.x = velocity.x;
            effect->mVelocity.y = velocity.y;
            effect->mVelocity.z = velocity.z;
        }
    }
}

void EmitFallingEffects(EffectMgr *manager, EffectEmitter *emitter) {
    u32 i;
    s32 zero = 0;
    s32 velocityY = emitter->mVelocity.x;
    s32 negated;
    Vec3 *source = &emitter->mPos;
    if (velocityY < 0) {
        velocityY = -velocityY;
    }
    negated = -velocityY;
    velocityY = negated;
    velocityY = velocityY;
    for (i = 0; i < 4; i++) {
        EffectControl *effect;
        Vec3 center = emitter->mPos;
        Vec3 position = center;
        effect = SpawnEmitterEffect(manager, emitter);
        position.x += RandomSigned(manager->mRandom, 0x1000) << 4;
        position.y += RandomSigned(manager->mRandom, 0x1000) << 2;
        position.z += RandomSigned(manager->mRandom, 0x1000) << 4;
        position.y += 0x18000;
        if (effect != NULL) {
            SetBillboardPosition(*effect, position);
            effect->mVelocity.x = zero;
            effect->mVelocity.y = velocityY;
            effect->mVelocity.z = zero;
        }
    }
}

void EmitEffects(EffectMgr *manager, EffectEmitter *emitter) {
    switch (emitter->mEmitPattern) {
        case EFFECT_EMIT_NONE:
            break;
        case EFFECT_EMIT_SINGLE:
            SpawnEmitterEffect(manager, emitter);
            break;
        case EFFECT_EMIT_RING:
            EmitEffectRing(manager, emitter);
            break;
        case EFFECT_EMIT_ALL_AROUND:
            EmitEffectsAllAround(manager, emitter);
            break;
        case EFFECT_EMIT_SINGLE_4:
            SpawnEmitterEffect(manager, emitter);
            break;
        case EFFECT_EMIT_UPWARD:
            EmitEffectsUpward(manager, emitter);
            break;
        case EFFECT_EMIT_JITTERED:
            EmitEffectsJittered(manager, emitter);
            break;
        case EFFECT_EMIT_FAN_NARROW:
            EmitEffectFan(manager, emitter, 0x648);
            break;
        case EFFECT_EMIT_FAN_MEDIUM:
            EmitEffectFan(manager, emitter, 0xa0d);
            break;
        case EFFECT_EMIT_FAN_WIDE:
            EmitEffectFan(manager, emitter, RADIANS_EIGHTH_TURN);
            break;
        case EFFECT_EMIT_SINGLE_10:
            SpawnEmitterEffect(manager, emitter);
            break;
        case EFFECT_EMIT_FALLING:
            EmitFallingEffects(manager, emitter);
            break;
    }
}

BOOL StartEffectSequenceById(EffectMgr *manager, u32 effectId, Character *owner, u8 hitTargets,
                             EffectEmitter *emitter) {
    EffectSequence *sequence =
        StartEffectSequence(gEffectSequencePool, effectId - 0x18d, hitTargets, emitter->mStrength, owner);
    if (sequence != NULL) {
        emitter->mCullDisabled = 1;
        emitter->mSequence = sequence;
        return TRUE;
    }
    return FALSE;
}

#pragma thumb on
