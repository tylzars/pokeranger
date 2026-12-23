#include "main/code_0206b798.h"
#include "main/code_0206e34c.h"

#pragma thumb off

Vec3 *GetEffectPosBySerial(EffectMgr *manager, EffectHandle *handle) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mUnk_04 == effect->mSerial && effect->mState != EFFECT_STATE_FREE) {
            return effect->GetPosition();
        }
        effect = effect->mNextEffect;
    }
    return NULL;
}

void PlaceFollowEffectBySerial(EffectMgr *manager, EffectHandle *handle, Vec3 *anchor) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mUnk_04 == effect->mSerial && effect->mMoveKind == EFFECT_MOVE_FOLLOW_OWNER) {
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
        if (handle->mUnk_04 == effect->mSerial) {
            effect->mOffset.x = offset->x;
            effect->mOffset.y = offset->y;
            effect->mOffset.z = offset->z;
        }
        effect = effect->mNextEffect;
    }
}
