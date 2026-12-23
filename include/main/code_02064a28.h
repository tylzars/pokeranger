#pragma once

#include "types.h"

class CollCommon;

s32 PushOutOfCharacters(CollCommon &object, Vec3 *newPosition, Vec3 *pushedPosition);
void CollideWithFollowing(CollCommon *object);
void RefreshCollisionShape(CollCommon &object);
