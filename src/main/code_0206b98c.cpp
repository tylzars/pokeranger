#include "main/code_0206b98c.h"
#include "fixed_vector_math.h"
#include "main/code_0206549c.h"
#include "main/code_020655e0.h"
#include "main/code_020697bc.h"
#include "main/code_020346f0.h"
#include "main/code_0206e34c.h"

#pragma thumb off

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
