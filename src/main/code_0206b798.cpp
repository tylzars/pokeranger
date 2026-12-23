#include "main/code_0206b798.h"

#pragma thumb off

Vec3 *GetEffectPosBySerial(Unk020519ccH *manager, Unk0206a318C *handle) {
    Unk020655e0B *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mUnk_04 == effect->mUnk_354 && effect->mUnk_339_0 != 0) {
            return effect->mUnk_00_v->mUnk_08(effect);
        }
        effect = effect->mUnk_360;
    }
    return NULL;
}

void PlaceFollowEffectBySerial(Unk020519ccH *manager, Unk0206a318C *handle, Vec3 *anchor) {
    Unk020655e0B *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mUnk_04 == effect->mUnk_354 && effect->mUnk_337_4 == 9) {
            Vec3 pos = effect->mUnk_2d8;
            pos.x += anchor->x;
            pos.y += anchor->y;
            pos.z += anchor->z;
            SetBillboardPosition(effect, &pos);
        }
        effect = effect->mUnk_360;
    }
}

void SetEffectOffsetBySerial(Unk020519ccH *manager, Unk0206a318C *handle, const Vec3 *offset) {
    Unk020655e0B *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mUnk_04 == effect->mUnk_354) {
            effect->mUnk_2d8.x = offset->x;
            effect->mUnk_2d8.y = offset->y;
            effect->mUnk_2d8.z = offset->z;
        }
        effect = effect->mUnk_360;
    }
}
