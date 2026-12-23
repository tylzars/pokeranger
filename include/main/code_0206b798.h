#pragma once

#include "types.h"
#include "main/code_020698d4.h"
#include "main/code_02007010.h"

Vec3 *GetEffectPosBySerial(Unk020698d4 *manager, Unk0206a318C *handle);
void PlaceFollowEffectBySerial(Unk020698d4 *manager, Unk0206a318C *handle, Vec3 *anchor);
void SetEffectOffsetBySerial(Unk020698d4 *manager, Unk0206a318C *handle, const Vec3 *offset);
