#pragma once

#include "types.h"

class CollCommon;

struct CollisionList {
    /* 00 */ CollCommon *mHead;
};

void NopCollCommon();
s32 GetDefaultCollisionExtent();
void UpdateCollisions(CollisionList *list);
