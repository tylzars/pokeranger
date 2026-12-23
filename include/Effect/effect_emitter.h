#pragma once

#include "types.h"
#include "Effect/emitter_release.h"
#include "Character/character_mgr.h"
#include "Effect/effect_sequence.h"

extern EffectSequencePool *gEffectSequencePool;

BOOL StartEffectSequenceById(EffectMgr *manager, u32 effectId, Character *owner, u8 hitTargets, EffectEmitter *emitter);
