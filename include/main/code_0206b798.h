#pragma once

#include "types.h"
#include "main/code_020698d4.h"
#include "main/code_02007010.h"

Vec3 *GetEffectPosBySerial(EffectMgr *manager, Unk0206a318C *handle);
void PlaceFollowEffectBySerial(EffectMgr *manager, Unk0206a318C *handle, Vec3 *anchor);
void SetEffectOffsetBySerial(EffectMgr *manager, Unk0206a318C *handle, const Vec3 *offset);
