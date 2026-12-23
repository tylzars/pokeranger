#include "main/code_020649b8.h"
#include "main/code_0200889c.h"
#include "main/code_0200568c.h"

#pragma thumb off

void UpdateCollisions(CollisionList *list) {
    CollCommon *object;
    for (object = list->mHead; object != NULL; object = object->mNext) {
        if ((object->mFlags & COLLISION_FLAG_ENABLED) != 0) {
            RefreshCollisionShape(*object);
        }
    }
    for (object = list->mHead; object != NULL; object = object->mNext) {
        CollideWithFollowing(object);
        object->mFlags &= ~COLLISION_FLAG_REFRESHED;
    }
}

s32 GetDefaultCollisionExtent() {
    return 0x1000;
}

void NopCollCommon() {}
