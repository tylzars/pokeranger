#pragma once

#include "types.h"
#include "main/code_020698d4.h"
#include "main/code_02007010.h"

Vec3 *GetEffectPosBySerial(EffectMgr *manager, EffectHandle *handle);
void PlaceFollowEffectBySerial(EffectMgr *manager, EffectHandle *handle, Vec3 *anchor);
void SetEffectOffsetBySerial(EffectMgr *manager, EffectHandle *handle, const Vec3 *offset);
