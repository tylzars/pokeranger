#pragma once

#include "types.h"
#include "main/code_020698d4.h"

void RemoveEffectEmittersByOwner(Unk020698d4 *manager, s32 owner);
void StopEffectFamilyByOwner(Unk020698d4 *manager, u16 effectId, s32 owner);
