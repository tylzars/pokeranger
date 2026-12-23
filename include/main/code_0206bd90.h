#pragma once

#include "types.h"
#include "main/code_020698d4.h"

class Character;

void RemoveEffectEmittersByIdOwner(EffectMgr *manager, u32 effectId, Character *owner);
