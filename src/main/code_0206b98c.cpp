#include "main/code_0206b98c.h"
#include "fixed_vector_math.h"
#include "main/code_0206549c.h"
#include "main/code_020655e0.h"
#include "main/code_020697bc.h"
#include "main/code_020346f0.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void RequestEffectFinishByIdOwner(Unk020519ccH *manager, s32 effectId, s32 owner) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (effect->mUnk_339_0 != EFFECT_STATE_FREE && effect->mUnk_2b6 == effectId) {
            s32 ownerRef = IsCharacterHandleValid(&effect->mUnk_34c) != 0 ? effect->mUnk_34c : 0;
            if (ownerRef == owner) {
                effect->mUnk_339_3 = EFFECT_FINISH_REQUESTED;
            }
        }
        effect = effect->mUnk_360;
    }
}

void SetEffectAlphaMaxByIdOwner(Unk020519ccH *manager, s32 effectId, Pokemon *owner, s32 alpha) {
    EffectControl *effect;
    s32 *ownerWord;
    u32 i;
    s32 ownerRef;
    s32 zero = 0;
    for (i = 0; i < manager->mEmitterCount; i++) {
        u32 byteOffset = i * 96;
        ownerWord = &((Unk0206e77c *) ((u8 *) manager->mEmitters + byteOffset))->mUnk_50;
        ownerRef = IsCharacterHandleValid(ownerWord) != 0 ? *ownerWord : zero;
        if (ownerRef == (s32) owner) {
            Unk0206e77c *emitter = (Unk0206e77c *) ((u8 *) manager->mEmitters + byteOffset);
            if (effectId == emitter->mEffectId) {
                emitter->mUnk_3e_0 = (u8) alpha;
            }
        }
    }
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mUnk_360) {
        if (effect->mUnk_339_0 != EFFECT_STATE_FREE && effect->mUnk_2b6 == effectId) {
            ownerRef = IsCharacterHandleValid(&effect->mUnk_34c) != 0 ? effect->mUnk_34c : 0;
            if (ownerRef == (s32) owner) {
                effect->mUnk_2f4_0 = (u8) alpha;
            }
        }
    }
}

EffectControl *FindFirstEffectByIdOwner(Unk020519ccH *manager, s32 effectId, s32 owner) {
    EffectControl *effect;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mUnk_360) {
        if (effect->mUnk_339_0 != EFFECT_STATE_FREE && effect->mUnk_2b6 == effectId) {
            s32 ownerRef = IsCharacterHandleValid(&effect->mUnk_34c) != 0 ? effect->mUnk_34c : 0;
            if (ownerRef == owner) {
                manager->mFindMatchIndex = 1;
                return effect;
            }
        }
    }
    return NULL;
}

EffectControl *FindNextEffectByIdOwner(Unk020519ccH *manager, s32 effectId, s32 owner) {
    s32 matches = 0;
    EffectControl *effect;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mUnk_360) {
        if (effect->mUnk_339_0 != EFFECT_STATE_FREE && effect->mUnk_2b6 == effectId) {
            s32 ownerRef = IsCharacterHandleValid(&effect->mUnk_34c) != 0 ? effect->mUnk_34c : 0;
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

s32 GetEffectBaseHitExtent(Unk020519ccH *manager, s32 effectId) {
    EffectCsvRow *row = GetEffectCsvRow(gEffectCsvTables, effectId);
    return FX_DivS32((row->mHitExtentPercent * row->mStartSizePercent) << 12, 10000);
}
