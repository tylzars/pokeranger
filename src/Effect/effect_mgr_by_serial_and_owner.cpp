#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Effect/effect_stop_family_by_owner.h"
#include "Character/character_mgr.h"
#include "Effect/effect_stop_all_by_owner.h"
#include "Effect/emitter_remove_by_id_owner.h"
#include "Effect/effect_control_dtor.h"
#include "Effect/effect_stop_by_id_owner.h"
#include "Effect/effect_stop_follow_by_owner.h"
#include "Effect/effect_finish_by_owner.h"
#include "Effect/effect_finish_find_by_id_owner.h"
#include "fixed_divide_and_square_root.h"
#include "Collision/hit_area_find.h"
#include "Collision/hit_area_effect_bonus.h"
#include "Effect/effect_csv_tables.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Effect/effect_alive_by_serial.h"
#include "Effect/effect_finishing_by_serial.h"
#include "Effect/effect_position_set_by_serial.h"
#include "Effect/effect_position_read_by_serial.h"
#include "Effect/effect_uniform_scale_by_serial.h"
#include "Effect/effect_scale_refresh.h"
#include "Effect/effect_scale_alpha_by_serial.h"
#include "Effect/effect_life_by_serial.h"
#include "Effect/effect_finish_by_serial.h"
#include "Effect/effect_stop_by_serial.h"
#include "Effect/active_effect_stop.h"
#include "Effect/emitter_release.h"
#include "Map/map.h"

#pragma thumb off

// The owner filters only the objects: emitters of these ids are freed for every owner
void StopEffectFamilyByOwner(EffectMgr *manager, u16 effectId, Character *owner) {
    EffectReqCsvRow *request = GetEffectReqCsvRow(gEffectCsvTables, effectId);
    u32 i;
    StopOwnerEffectsByIds(manager, effectId, request->mTrailEffectId, request->mEndEffectId, request->mEndHitEffectId,
                          request->mChildEffectId, owner);
    for (i = 0; i < manager->mEmitterCount; i++) {
        u16 emitterEffectId = manager->mEmitters[i].mEffectId;
        EffectEmitter *emitter = &manager->mEmitters[i];
        if (effectId == emitterEffectId || request->mTrailEffectId == emitterEffectId ||
            request->mEndEffectId == emitterEffectId || request->mEndHitEffectId == emitterEffectId ||
            request->mChildEffectId == emitterEffectId) {
            ReleaseEffectEmitter(emitter);
        }
    }
}

void RemoveEffectEmittersByOwner(EffectMgr *manager, Character *owner) {
    s32 i;
    for (i = 0; i < manager->mEmitterCount; i++) {
        CharacterHandle *ownerWord = &manager->mEmitters[i].mOwner;
        Character *ownerRef;
        ownerRef = ownerWord->GetCharacter();
        if (ownerRef == owner) {
            ReleaseEffectEmitter(&manager->mEmitters[i]);
        }
    }
}

void StopAllEffectsByOwner(EffectMgr *manager, Character *owner) {
    EffectControl *effect;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        Character *ownerRef;
        ownerRef = effect->mOwner.GetCharacter();
        if (ownerRef == owner) {
            StopActiveEffect(effect);
        }
    }
    RemoveEffectEmittersByOwner(manager, owner);
}

void RemoveEffectEmittersByIdOwner(EffectMgr *manager, u32 effectId, Character *owner) {
    u32 i;
    for (i = 0; i < manager->mEmitterCount; i++) {
        CharacterHandle *ownerWord = &manager->mEmitters[i].mOwner;
        Character *ownerRef;
        ownerRef = ownerWord->GetCharacter();
        if (ownerRef == owner && effectId == manager->mEmitters[i].mEffectId) {
            ReleaseEffectEmitter(&manager->mEmitters[i]);
        }
    }
}

void StopEffectByIdOwner(EffectMgr *manager, s16 effectId, Character *owner) {
    EffectControl *effect;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        Character *ownerRef;
        ownerRef = effect->mOwner.GetCharacter();
        if (ownerRef == owner && effect->mEffectId == effectId) {
            StopActiveEffect(effect);
        }
    }
    RemoveEffectEmittersByIdOwner(manager, effectId, owner);
}

void StopFollowEffectsByOwner(EffectMgr *manager, Character *owner) {
    EffectControl *effect;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        Character *ownerRef = effect->mOwner.GetCharacter();
        if (ownerRef == owner) {
            if ((u32) (effect->mMoveKind - EFFECT_MOVE_FOLLOW_OWNER) <= 1) {
                StopActiveEffect(effect);
            }
        }
    }
}

void RequestEffectFinishByOwner(EffectMgr *manager, Character *owner) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (effect->mState != EFFECT_STATE_FREE) {
            Character *ownerRef = effect->mOwner.GetCharacter();
            if (ownerRef == owner) {
                effect->mFinishRequested = EFFECT_FINISH_REQUESTED;
            }
        }
        effect = effect->mNextEffect;
    }
}

void RequestEffectFinishByIdOwner(EffectMgr *manager, s32 effectId, Character *owner) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (effect->mState != EFFECT_STATE_FREE && effect->mEffectId == effectId) {
            Character *ownerRef = effect->mOwner.GetCharacter();
            if (ownerRef == owner) {
                effect->mFinishRequested = EFFECT_FINISH_REQUESTED;
            }
        }
        effect = effect->mNextEffect;
    }
}

void SetEffectAlphaMaxByIdOwner(EffectMgr *manager, s32 effectId, Character *owner, s32 alpha) {
    EffectControl *effect;
    CharacterHandle *ownerWord;
    u32 i;
    Character *ownerRef;
    for (i = 0; i < manager->mEmitterCount; i++) {
        ownerWord = &manager->mEmitters[i].mOwner;
        ownerRef = ownerWord->GetCharacter();
        if (ownerRef == owner) {
            EffectEmitter *emitter = &manager->mEmitters[i];
            if (effectId == emitter->mEffectId) {
                emitter->mAlphaMax = alpha;
            }
        }
    }
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        if (effect->mState != EFFECT_STATE_FREE && effect->mEffectId == effectId) {
            ownerRef = effect->mOwner.GetCharacter();
            if (ownerRef == owner) {
                effect->mAlphaMax = (u8) alpha;
            }
        }
    }
}

EffectControl *FindFirstEffectByIdOwner(EffectMgr *manager, s32 effectId, Character *owner) {
    EffectControl *effect;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        if (effect->mState != EFFECT_STATE_FREE && effect->mEffectId == effectId) {
            Character *ownerRef = effect->mOwner.GetCharacter();
            if (ownerRef == owner) {
                manager->mFindMatchIndex = 1;
                return effect;
            }
        }
    }
    return NULL;
}

EffectControl *FindNextEffectByIdOwner(EffectMgr *manager, s32 effectId, Character *owner) {
    s32 matches = 0;
    EffectControl *effect;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        if (effect->mState != EFFECT_STATE_FREE && effect->mEffectId == effectId) {
            Character *ownerRef = effect->mOwner.GetCharacter();
            if (ownerRef == owner) {
                if (matches++ == manager->mFindMatchIndex) {
                    manager->mFindMatchIndex = manager->mFindMatchIndex + 1;
                    return effect;
                }
            }
        }
    }
    manager->mFindMatchIndex = 0;
    return NULL;
}

s32 GetEffectBaseHitExtent(EffectMgr *manager, s32 effectId) {
    EffectCsvRow *row = GetEffectCsvRow(gEffectCsvTables, effectId);
    return FX_DivS32((row->mHitExtentPercent * row->mStartSizePercent) << 12, 10000);
}

BOOL IsEffectAliveBySerial(EffectMgr *manager, EffectHandle *handle) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mSerial == effect->mSerial && effect->mState != EFFECT_STATE_FREE) {
            return TRUE;
        }
        effect = effect->mNextEffect;
    }
    return FALSE;
}

BOOL IsEffectFinishingBySerial(EffectMgr *manager, EffectHandle *handle) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mSerial == effect->mSerial && effect->mFinishRequested != 0) {
            return TRUE;
        }
        effect = effect->mNextEffect;
    }
    return FALSE;
}

void SetEffectPosBySerial(EffectMgr *manager, EffectHandle *handle, Vec3 *pos) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mSerial == effect->mSerial) {
            SetBillboardPosition(*effect, *pos);
        }
        effect = effect->mNextEffect;
    }
}

Vec3 *GetEffectPosBySerial(EffectMgr *manager, EffectHandle *handle) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mSerial == effect->mSerial && effect->mState != EFFECT_STATE_FREE) {
            return effect->GetPosition();
        }
        effect = effect->mNextEffect;
    }
    return NULL;
}

void PlaceFollowEffectBySerial(EffectMgr *manager, EffectHandle *handle, Vec3 *anchor) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mSerial == effect->mSerial && effect->mMoveKind == EFFECT_MOVE_FOLLOW_OWNER) {
            Vec3 pos = effect->mOffset;
            pos.x += anchor->x;
            pos.y += anchor->y;
            pos.z += anchor->z;
            SetBillboardPosition(*effect, pos);
        }
        effect = effect->mNextEffect;
    }
}

void SetEffectOffsetBySerial(EffectMgr *manager, EffectHandle *handle, const Vec3 *offset) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mSerial == effect->mSerial) {
            effect->mOffset.x = offset->x;
            effect->mOffset.y = offset->y;
            effect->mOffset.z = offset->z;
        }
        effect = effect->mNextEffect;
    }
}

void SetEffectUniformScaleBySerial(EffectMgr *manager, EffectHandle *handle, s32 scale) {
    EffectControl *effect;
    for (effect = manager->mActiveList; effect; effect = effect->mNextEffect) {
        if (handle->mSerial == effect->mSerial) {
            effect->mEffectScaleX = scale;
            effect->mEffectScaleY = scale;
            effect->mEffectScaleZ = scale;
            RefreshEffectScale(effect);
        }
    }
}

void SetEffectScaleBySerial(EffectMgr *manager, EffectHandle *handle, Vec3 *scale) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mSerial == effect->mSerial) {
            effect->mEffectScaleX = scale->x;
            effect->mEffectScaleY = scale->y;
            effect->mEffectScaleZ = scale->z;
            RefreshEffectScale(effect);
        }
        effect = effect->mNextEffect;
    }
}

s32 GetEffectScaleXBySerial(EffectMgr *manager, EffectHandle *handle) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mSerial == effect->mSerial) {
            if (effect->mState != EFFECT_STATE_FREE) {
                return effect->mEffectScaleX;
            }
        }
        effect = effect->mNextEffect;
    }
    return 0x1000;
}

// Always 1.0: the walk reads no object
s32 GetEffectAxisScaleBySerial(EffectMgr *manager, EffectHandle *handle, s32 axis) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        effect = effect->mNextEffect;
    }
    return 0x1000;
}

s32 GetEffectScaleYBySerial(EffectMgr *manager, EffectHandle *handle) {
    return GetEffectAxisScaleBySerial(manager, handle, EFFECT_AXIS_Y);
}

s32 GetEffectScaleZBySerial(EffectMgr *manager, EffectHandle *handle) {
    return GetEffectAxisScaleBySerial(manager, handle, EFFECT_AXIS_Z);
}

void SetEffectAlphaMaxBySerial(EffectMgr *manager, EffectHandle *handle, s32 alpha) {
    u8 alphaByte = alpha;
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mSerial == effect->mSerial) {
            effect->mAlphaMax = alphaByte;
        }
        effect = effect->mNextEffect;
    }
}

void SetEffectHiddenBySerial(EffectMgr *manager, EffectHandle *handle, BOOL hidden) {
    EffectControl *effect;
    u32 i;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        if (handle->mSerial == effect->mSerial) {
            if (hidden != 0) {
                effect->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
            } else {
                effect->mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
            }
        }
    }
    for (i = 0; i < manager->mEmitterCount; i++) {
        EffectEmitter *emitter = &manager->mEmitters[i];
        if (emitter->mEffectId != 0) {
            if (handle->mSerial == emitter->mSerial) {
                emitter->mHidden = TRUE;
            }
        }
    }
}

u16 GetEffectLifeBySerial(EffectMgr *manager, EffectHandle *handle) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mSerial == effect->mSerial) {
            return effect->mLifeTimer;
        }
        effect = effect->mNextEffect;
    }
    return 0xffff;
}

void RequestEffectFinishBySerial(EffectMgr *manager, EffectHandle *handle) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mSerial == effect->mSerial) {
            effect->mFinishRequested = EFFECT_FINISH_REQUESTED;
        }
        effect = effect->mNextEffect;
    }
}

void StopEffectBySerial(EffectMgr *manager, EffectHandle *handle) {
    EffectControl *effect;
    u32 i;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        if (handle->mSerial == effect->mSerial) {
            StopActiveEffect(effect);
        }
    }
    for (i = 0; i < manager->mEmitterCount; i++) {
        EffectEmitter *emitter = &manager->mEmitters[i];
        if (emitter->mEffectId != 0) {
            if (handle->mSerial == emitter->mSerial) {
                emitter->mEffectId = 0;
            }
        }
    }
}

void SetEffectHitCallbackBySerial(EffectMgr *manager, EffectHandle *handle, void (*callback)(HitArea *, HitArea *)) {
    EffectControl *effect;
    u32 i;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        if (handle->mSerial == effect->mSerial) {
            SetEffectHitCallback(effect, callback);
        }
    }
    for (i = 0; i < manager->mEmitterCount; i++) {
        EffectEmitter *emitter = &manager->mEmitters[i];
        if (emitter->mEffectId != 0) {
            if (handle->mSerial == emitter->mSerial) {
                emitter->mHitCallback = callback;
            }
        }
    }
}

void SetEffectViewCullBySerial(EffectMgr *manager, EffectHandle *handle, s32 cull) {
    EffectControl *effect;
    u32 i;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        if (handle->mSerial == effect->mSerial) {
            effect->mCullDisabled = cull == 0 ? 1 : 0;
        }
    }
    for (i = 0; i < manager->mEmitterCount; i++) {
        EffectEmitter *emitter = &manager->mEmitters[i];
        if (emitter->mEffectId != 0) {
            if (handle->mSerial == emitter->mSerial) {
                emitter->mCullDisabled = cull == 0 ? 1 : 0;
            }
        }
    }
}

EffectControl *FindFirstEffectBySerial(EffectMgr *manager, EffectHandle *handle) {
    EffectControl *effect;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        if (handle->mSerial == effect->mSerial) {
            manager->mFindMatchIndex = 1;
            return effect;
        }
    }
    return NULL;
}

// Gives a new effect a hit area in the name of the emitter's owner, if the emitter can hit anything.
void AddEffectHitArea(EffectMgr *manager, EffectEmitter *emitter, EffectControl *effect) {
    HitArea *area;
    effect->mTargetMask = emitter->mTargetMask;
    if (emitter->mTargetMask != 0 && manager->mHitAreas != NULL) {
        Character *character = emitter->mOwner.GetCharacter();
        s32 extent;
        s32 holeExtent;
        s32 size;
        effect->mHitAreaSerial = AddHitArea(&manager->mHitAreas->mActiveList, character, &emitter->mPos, 0, 0x1000,
                                            0x1000, emitter->mStrength);
        area = FindHitArea(&manager->mHitAreas->mActiveList, effect->mHitAreaSerial);
        if (area != NULL) {
            area->mKindBits = effect->mHitKindBits;
            area->mTargetMask = emitter->mTargetMask;
            area->mPos.x = emitter->mPos.x;
            area->mPos.y = emitter->mPos.y;
            area->mPos.z = emitter->mPos.z;
            if (effect->mHitAreaDisabled != 0) {
                area->mFlags &= ~HIT_AREA_FLAG_ENABLED;
            }
            size = effect->mStartSize >> 4;
            extent = MUL_FIXED12_ROUNDED(effect->mHitExtentScale, size);
            holeExtent = MUL_FIXED12_ROUNDED(effect->mHitHoleExtentScale, size);
            if (effect->mEffectScaleX != 0x1000) {
                extent = MUL_FIXED12_ROUNDED(extent, effect->mEffectScaleX);
                holeExtent = MUL_FIXED12_ROUNDED(holeExtent, effect->mEffectScaleX);
            }
            area->mExtent = extent;
            area->mHoleExtent = holeExtent;
            area->mScaledExtent = MUL_FIXED12_ROUNDED(area->mScale, area->mExtent);
            area->mScaledHoleExtent = MUL_FIXED12_ROUNDED(area->mScale, area->mHoleExtent);
            area->mVelocity.x = emitter->mVelocity.x;
            area->mVelocity.y = emitter->mVelocity.y;
            area->mVelocity.z = emitter->mVelocity.z;
            area->mEffect = effect;
            if (emitter->mHitCallback != NULL) {
                area->mHitCallback = emitter->mHitCallback;
            }
        }
    }
}

#pragma thumb on
