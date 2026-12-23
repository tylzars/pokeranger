#pragma once

#include "types.h"
#include "main/code_020698d4.h"

void RemoveEffectEmittersByOwner(EffectMgr *manager, s32 owner);
void StopEffectFamilyByOwner(EffectMgr *manager, u16 effectId, s32 owner);
