#pragma once

#include "types.h"

class Character;
#include "main/code_020698d4.h"

class Character;

void RemoveEffectEmittersByOwner(EffectMgr *manager, Character *owner);
void StopEffectFamilyByOwner(EffectMgr *manager, u16 effectId, Character *owner);
